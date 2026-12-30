#include "BlurRenderer.h"

#include <mir/geometry/size.h>
#include <mir/graphics/renderable.h>

#include <cmath>
#include <cstdlib>
#include <vector>

#include "MirGraphicsCompat.h"

namespace unity::compositor {

// Proxy OutputSurface that lets us redirect Mir's overlay render pass into shell_fbo_
class BlurProxyOutputSurface : public mir::graphics::gl::OutputSurface {
public:
    explicit BlurProxyOutputSurface(std::unique_ptr<mir::graphics::gl::OutputSurface> real)
        : real_(std::move(real)) {}

    auto real() const -> mir::graphics::gl::OutputSurface* {
        return real_.get();
    }
    void set_target_fbo(GLuint fbo) {
        target_fbo_ = fbo;
    }

    void bind() override {
        if (target_fbo_ != 0) {
            glBindFramebuffer(GL_FRAMEBUFFER, target_fbo_);
        } else {
            real_->bind();
        }
    }

    void make_current() override {
        real_->make_current();
    }
    void release_current() override {
        real_->release_current();
    }

    auto commit() -> std::unique_ptr<mir::graphics::Framebuffer> override {
        // Defer swap until UnityBlurRenderer::render() finishes compositing
        return {};
    }

    auto size() const -> mir::geometry::Size override {
        return real_->size();
    }
    auto layout() const -> Layout override {
        return real_->layout();
    }

private:
    std::unique_ptr<mir::graphics::gl::OutputSurface> real_;
    GLuint target_fbo_ = 0;
};

namespace {

bool ApproxMatch(mir::geometry::Rectangle const& r, BlurRegion const& b) {
    constexpr int kTol = 2;
    return std::abs(r.top_left.x.as_int() - b.match_x) <= kTol &&
           std::abs(r.top_left.y.as_int() - b.match_y) <= kTol &&
           std::abs(r.size.width.as_int() - b.match_w) <= kTol &&
           std::abs(r.size.height.as_int() - b.match_h) <= kTol;
}

std::unique_ptr<BlurProxyOutputSurface> MakeProxy(
    std::unique_ptr<mir::graphics::gl::OutputSurface> output, BlurProxyOutputSurface** out_raw,
    mir::graphics::gl::OutputSurface** out_real) {
    auto proxy = std::make_unique<BlurProxyOutputSurface>(std::move(output));
    *out_raw = proxy.get();
    *out_real = proxy->real();
    return proxy;
}

}  // namespace

void UnityBlurBridge::SetRegion(BlurRegion region) {
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto& existing : regions_) {
        if (existing.tag == region.tag) {
            existing = std::move(region);
            return;
        }
    }
    regions_.push_back(std::move(region));
}

void UnityBlurBridge::ClearRegion(std::string const& tag) {
    std::lock_guard<std::mutex> lock(mutex_);
    std::erase_if(regions_, [&tag](BlurRegion const& r) { return r.tag == tag; });
}

std::vector<BlurRegion> UnityBlurBridge::Snapshot() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return regions_;
}

void UnityBlurBridge::SetDecorations(std::vector<WindowDecoration> decorations) {
    std::lock_guard<std::mutex> lock(mutex_);
    decorations_ = std::move(decorations);
}

std::vector<WindowDecoration> UnityBlurBridge::SnapshotDecorations() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return decorations_;
}

UnityBlurRenderer::UnityBlurRenderer(
    std::shared_ptr<mir::graphics::GLRenderingProvider> gl_provider,
    std::unique_ptr<mir::graphics::gl::OutputSurface> output,
    std::shared_ptr<UnityBlurBridge> blur_bridge)
    : blur_bridge_(std::move(blur_bridge)),
      inner_(gl_provider, MakeProxy(std::move(output), &proxy_, &real_output_)),
      surface_renderer_(std::move(gl_provider)) {}

UnityBlurRenderer::~UnityBlurRenderer() {
    if (real_output_ && blur_pass_.IsReady()) {
        surface_renderer_.ReleaseGLResources();
        ssd_renderer_.ReleaseGLResources();
        blur_pass_.ReleaseGLResources();
    }
}

void UnityBlurRenderer::set_viewport(mir::geometry::Rectangle const& rect) {
    viewport_ = rect;
    inner_.set_viewport(rect);
}

void UnityBlurRenderer::set_output_transform(glm::mat2 const& transform) {
    inner_.set_output_transform(transform);
}

void UnityBlurRenderer::set_output_filter(MirOutputFilter filter) {
    // Call through volatile base pointer so -O3 doesn't devirtualize to hidden symbols
    mir::renderer::Renderer* const base = &inner_;
    mir::renderer::Renderer* volatile vbase = base;
    vbase->set_output_filter(filter);
}

void UnityBlurRenderer::suspend() {
    mir::renderer::Renderer* const base = &inner_;
    mir::renderer::Renderer* volatile vbase = base;
    vbase->suspend();
}

void UnityBlurRenderer::RenderBackdropWithDecorations(
    mir::graphics::RenderableList const& backdrop_list,
    std::vector<WindowDecoration> const& decorations, int out_w, int out_h) const {
    if (decorations.empty()) {
        inner_.render(backdrop_list);
        return;
    }

    // Single back-to-front painter's-algorithm pass using Mir's exported
    // GLRenderingProvider::as_texture() + ProgramFactory APIs so windows above
    // an SSD window naturally cover both its surface and its Ambiance frame.
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    real_output_->bind();
    if (out_w > 0 && out_h > 0) {
        glViewport(0, 0, out_w, out_h);
    }
    glDisable(GL_SCISSOR_TEST);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    std::vector<bool> matched(decorations.size(), false);
    for (auto const& r : backdrop_list) {
        auto const pos = r->screen_position();
        int const rx = pos.top_left.x.as_int();
        int const ry = pos.top_left.y.as_int();
        int const rw = pos.size.width.as_int();
        int const rh = pos.size.height.as_int();

        int match_idx = -1;
        for (std::size_t i = 0; i < decorations.size(); ++i) {
            if (matched[i]) {
                continue;
            }
            auto const& d = decorations[i];
            if (std::abs(rx - d.win_x) <= 2 && std::abs(ry - d.win_y) <= 2 &&
                std::abs(rw - d.win_w) <= 2 && std::abs(rh - d.win_h) <= 2) {
                match_idx = static_cast<int>(i);
                break;
            }
        }
        // Fallback during active drag: match exact size if position drifted slightly
        if (match_idx < 0) {
            for (std::size_t i = 0; i < decorations.size(); ++i) {
                if (matched[i]) {
                    continue;
                }
                auto const& d = decorations[i];
                if (std::abs(rw - d.win_w) <= 1 && std::abs(rh - d.win_h) <= 1 &&
                    std::abs(rx - d.win_x) <= 120 && std::abs(ry - d.win_y) <= 120) {
                    match_idx = static_cast<int>(i);
                    break;
                }
            }
        }

        if (match_idx >= 0) {
            matched[static_cast<std::size_t>(match_idx)] = true;
            ssd_renderer_.Draw(decorations[static_cast<std::size_t>(match_idx)], rx, ry, rw, rh,
                               out_w, out_h, blur_pass_.QuadVbo());
        }

        surface_renderer_.Draw(*r, out_w, out_h, blur_pass_.QuadVbo());
    }

    glDisable(GL_SCISSOR_TEST);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glUseProgram(0);
}

auto UnityBlurRenderer::render(mir::graphics::RenderableList const& renderables) const
    -> mir::graphics::FramebufferPtr {
    static bool const blur_disabled = []() {
        char const* env = std::getenv("UNITY_DISABLE_BLUR");
        return env && env[0] == '1';
    }();

    if (blur_disabled) {
        proxy_->set_target_fbo(0);
        inner_.render(renderables);
        return real_output_->commit();
    }

    auto const regions = blur_bridge_ ? blur_bridge_->Snapshot() : std::vector<BlurRegion>{};
    auto const decorations =
        blur_bridge_ ? blur_bridge_->SnapshotDecorations() : std::vector<WindowDecoration>{};
    int const out_w = viewport_.size.width.as_int();
    int const out_h = viewport_.size.height.as_int();

    auto restore_mir_state = [this, out_w, out_h]() {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        real_output_->bind();
        if (out_w > 0 && out_h > 0) {
            glViewport(0, 0, out_w, out_h);
        }
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, 0);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, 0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glUseProgram(0);
        glDisable(GL_SCISSOR_TEST);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        glEnable(GL_BLEND);
    };

    if (regions.empty() || out_w <= 0 || out_h <= 0) {
        proxy_->set_target_fbo(0);
        restore_mir_state();
        if (!decorations.empty() && out_w > 0 && out_h > 0) {
            real_output_->make_current();
            if (blur_pass_.EnsureInitialized()) {
                RenderBackdropWithDecorations(renderables, decorations, out_w, out_h);
                restore_mir_state();
                return real_output_->commit();
            }
        }
        inner_.render(renderables);
        return real_output_->commit();
    }

    mir::graphics::RenderableList backdrop_list;
    mir::graphics::RenderableList overlay_list;
    std::vector<BlurRegion> matched_regions;

    backdrop_list.reserve(renderables.size());
    for (std::size_t idx = 0; idx < renderables.size(); ++idx) {
        auto const& r = renderables[idx];
        auto const pos = r->screen_position();
        bool is_blur = false;
        for (auto const& region : regions) {
            if (!region.active || !ApproxMatch(pos, region)) {
                continue;
            }
            // Fullscreen overlays (Switcher / Quicklist) share (0,0,out_w,out_h) with the
            // Wallpaper on LAYER_BACKGROUND (index 0). Never steal the Wallpaper!
            bool const is_fullscreen_region =
                (region.match_x == 0 && region.match_y == 0 &&
                 std::abs(region.match_w - out_w) <= 2 && std::abs(region.match_h - out_h) <= 2);
            if (is_fullscreen_region && idx == 0 && renderables.size() > 1) {
                continue;
            }
            matched_regions.push_back(region);
            overlay_list.push_back(r);
            is_blur = true;
            break;
        }
        if (!is_blur) {
            backdrop_list.push_back(r);
        }
    }

    if (overlay_list.empty()) {
        proxy_->set_target_fbo(0);
        restore_mir_state();
        if (!decorations.empty()) {
            real_output_->make_current();
            if (blur_pass_.EnsureInitialized()) {
                RenderBackdropWithDecorations(renderables, decorations, out_w, out_h);
                restore_mir_state();
                return real_output_->commit();
            }
        }
        inner_.render(renderables);
        return real_output_->commit();
    }

    real_output_->make_current();
    if (!blur_pass_.EnsureInitialized() || !blur_pass_.EnsureRenderTargets(out_w, out_h)) {
        proxy_->set_target_fbo(0);
        restore_mir_state();
        inner_.render(renderables);
        return real_output_->commit();
    }

    // 1. Render crisp backdrop (wallpaper + app windows + Ambiance SSD titlebars)
    proxy_->set_target_fbo(0);
    restore_mir_state();
    RenderBackdropWithDecorations(backdrop_list, decorations, out_w, out_h);

    GLint real_fbo = 0;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &real_fbo);

    // 2. Snapshot crisp backdrop into backdrop_tex_
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, blur_pass_.BackdropTex());
    glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, out_w, out_h);

    // 3. Render shell overlays into offscreen shell_fbo_
    proxy_->set_target_fbo(blur_pass_.ShellFbo());
    glBindFramebuffer(GL_FRAMEBUFFER, blur_pass_.ShellFbo());
    glViewport(0, 0, out_w, out_h);
    inner_.render(overlay_list);

    // 4. Build single O(1) Dual Kawase blur pyramid for the entire frame
    blur_pass_.RunPyramid(out_w, out_h);

    // 5. Restore crisp full-screen backdrop onto real_fbo
    blur_pass_.RestoreBackdrop(out_w, out_h, real_fbo);

    // 6. Composite every active blurred region from the shared mips_[0].tex
    for (auto const& region : matched_regions) {
        blur_pass_.CompositeRegion(region, out_w, out_h, real_fbo);
    }

    // 7. Restore clean GL state for Mir's renderer and commit frame
    proxy_->set_target_fbo(0);
    glBindFramebuffer(GL_FRAMEBUFFER, static_cast<GLuint>(real_fbo));
    glViewport(0, 0, out_w, out_h);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glUseProgram(0);
    glEnable(GL_BLEND);

    return real_output_->commit();
}

}  // namespace unity::compositor
