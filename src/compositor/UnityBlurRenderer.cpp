#include "UnityBlurRenderer.h"

#include <mir/geometry/size.h>
#include <mir/graphics/renderable.h>

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

// Mirror exact abstract interface from
// mir/graphics/platform.h to avoid pulling Boost headers
namespace mir::graphics {
class Framebuffer {
public:
    virtual ~Framebuffer() = default;
    virtual auto size() const -> geometry::Size = 0;
    Framebuffer() = default;
    Framebuffer(Framebuffer const&) = delete;
    auto operator=(Framebuffer const&) -> Framebuffer& = delete;
};
}  // namespace mir::graphics

namespace unity::compositor {

// Proxy OutputSurface that lets us redirect Mir's
// overlay render pass into shell_fbo_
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
        // Defer swap until
        // UnityBlurRenderer::render() finishes
        // compositing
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

// Dual Kawase tuning (Hyprland / KWin sweet
// spot for crisp frosted acrylic glass)
constexpr float kKawaseOffset = 1.65f;

GLuint CompileShader(GLenum type, char const* src, char const* label) {
    GLuint const shader = glCreateShader(type);
    if (!shader) {
        return 0;
    }

    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLint log_len = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_len);
        std::string log(static_cast<std::size_t>(log_len > 0 ? log_len : 1), '\0');
        glGetShaderInfoLog(shader, log_len, nullptr, log.data());
        std::cerr << "[Unity-Blur] Shader "
                     "compile error ("
                  << label << "): " << log << std::endl;
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint LinkProgram(char const* vs_src, char const* fs_src, char const* label) {
    GLuint const vs = CompileShader(GL_VERTEX_SHADER, vs_src, label);
    GLuint const fs = CompileShader(GL_FRAGMENT_SHADER, fs_src, label);
    if (!vs || !fs) {
        if (vs)
            glDeleteShader(vs);
        if (fs)
            glDeleteShader(fs);
        return 0;
    }

    GLuint const prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glBindAttribLocation(prog, 0, "a_pos");
    glLinkProgram(prog);

    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint linked = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &linked);
    if (!linked) {
        GLint log_len = 0;
        glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &log_len);
        std::string log(static_cast<std::size_t>(log_len > 0 ? log_len : 1), '\0');
        glGetProgramInfoLog(prog, log_len, nullptr, log.data());
        std::cerr << "[Unity-Blur] Program "
                     "link error ("
                  << label << "): " << log << std::endl;
        glDeleteProgram(prog);
        return 0;
    }

    return prog;
}

GLuint CreateLinearTexture(int w, int h) {
    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    return tex;
}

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

UnityBlurRenderer::UnityBlurRenderer(
    std::shared_ptr<mir::graphics::GLRenderingProvider> gl_provider,
    std::unique_ptr<mir::graphics::gl::OutputSurface> output,
    std::shared_ptr<UnityBlurBridge> blur_bridge)
    : blur_bridge_(std::move(blur_bridge)),
      inner_(std::move(gl_provider), MakeProxy(std::move(output), &proxy_, &real_output_)) {}

UnityBlurRenderer::~UnityBlurRenderer() {
    if (real_output_ && gl_ready_) {
        ReleaseGLResources();
    }
}

void UnityBlurRenderer::ReleaseGLResources() const {
    for (auto& mip : mips_) {
        if (mip.fbo)
            glDeleteFramebuffers(1, &mip.fbo);
        if (mip.tex)
            glDeleteTextures(1, &mip.tex);
        mip = {};
    }
    if (shell_fbo_) {
        glDeleteFramebuffers(1, &shell_fbo_);
        shell_fbo_ = 0;
    }
    if (shell_tex_) {
        glDeleteTextures(1, &shell_tex_);
        shell_tex_ = 0;
    }
    if (backdrop_tex_) {
        glDeleteTextures(1, &backdrop_tex_);
        backdrop_tex_ = 0;
    }
    if (quad_vbo_) {
        glDeleteBuffers(1, &quad_vbo_);
        quad_vbo_ = 0;
    }
    if (copy_prog_) {
        glDeleteProgram(copy_prog_);
        copy_prog_ = 0;
    }
    if (down_prog_) {
        glDeleteProgram(down_prog_);
        down_prog_ = 0;
    }
    if (up_prog_) {
        glDeleteProgram(up_prog_);
        up_prog_ = 0;
    }
    if (comp_prog_) {
        glDeleteProgram(comp_prog_);
        comp_prog_ = 0;
    }
    gl_ready_ = false;
}

void UnityBlurRenderer::set_viewport(mir::geometry::Rectangle const& rect) {
    viewport_ = rect;
    inner_.set_viewport(rect);
}

void UnityBlurRenderer::set_output_transform(glm::mat2 const& transform) {
    inner_.set_output_transform(transform);
}

void UnityBlurRenderer::set_output_filter(MirOutputFilter filter) {
    static_cast<mir::renderer::Renderer&>(inner_).set_output_filter(filter);
}

void UnityBlurRenderer::suspend() {
    static_cast<mir::renderer::Renderer&>(inner_).suspend();
}

bool UnityBlurRenderer::EnsureGLInitialized() const {
    if (gl_ready_) {
        return true;
    }
    if (gl_init_attempted_) {
        return false;
    }
    gl_init_attempted_ = true;

    static constexpr char const* kFullscreenVS = R"(
attribute vec2 a_pos;
varying vec2 v_uv;
void main()
{
    v_uv = a_pos;
    gl_Position = vec4(a_pos * 2.0 - 1.0, 0.0, 1.0);
}
)";

    static constexpr char const* kCopyFS = R"(
precision mediump float;
uniform sampler2D u_tex;
varying vec2 v_uv;
void main()
{
    gl_FragColor = texture2D(u_tex, v_uv);
}
)";

    // ARM Dual Kawase Downsample (5
    // hardware-bilinear taps)
    static constexpr char const* kKawaseDownFS = R"(
precision mediump float;
uniform sampler2D u_tex;
uniform vec2 u_halfpixel;
uniform float u_offset;
varying vec2 v_uv;
void main()
{
    vec2 o = u_halfpixel * u_offset;
    vec4 sum = texture2D(u_tex, v_uv) * 4.0;
    sum += texture2D(u_tex, v_uv - o);
    sum += texture2D(u_tex, v_uv + o);
    sum += texture2D(u_tex, v_uv + vec2( o.x, -o.y));
    sum += texture2D(u_tex, v_uv + vec2(-o.x,  o.y));
    gl_FragColor = sum * 0.125;
}
)";

    // ARM Dual Kawase Upsample (8 hardware-bilinear
    // tent-filter taps)
    static constexpr char const* kKawaseUpFS = R"(
precision mediump float;
uniform sampler2D u_tex;
uniform vec2 u_halfpixel;
uniform float u_offset;
varying vec2 v_uv;
void main()
{
    vec2 o = u_halfpixel * u_offset;
    vec4 sum = texture2D(u_tex, v_uv + vec2(-o.x * 2.0, 0.0));
    sum += texture2D(u_tex, v_uv + vec2(-o.x,  o.y)) * 2.0;
    sum += texture2D(u_tex, v_uv + vec2(0.0,   o.y * 2.0));
    sum += texture2D(u_tex, v_uv + vec2( o.x,  o.y)) * 2.0;
    sum += texture2D(u_tex, v_uv + vec2( o.x * 2.0, 0.0));
    sum += texture2D(u_tex, v_uv + vec2( o.x, -o.y)) * 2.0;
    sum += texture2D(u_tex, v_uv + vec2(0.0,  -o.y * 2.0));
    sum += texture2D(u_tex, v_uv + vec2(-o.x, -o.y)) * 2.0;
    gl_FragColor = sum / 12.0;
}
)";

    static constexpr char const* kCompVS = R"(
attribute vec2 a_pos;
uniform vec4 u_uv_rect;
varying vec2 v_uv;
varying vec2 v_local;
void main()
{
    v_uv = mix(u_uv_rect.xy, u_uv_rect.zw, a_pos);
    v_local = a_pos;
    gl_Position = vec4(a_pos * 2.0 - 1.0, 0.0, 1.0);
}
)";

    static constexpr char const* kCompFS = R"(
precision mediump float;
uniform sampler2D u_blur_tex;
uniform sampler2D u_shell_tex;
uniform float u_alpha;
uniform vec2 u_rect_size;
uniform float u_round_br;
varying vec2 v_uv;
varying vec2 v_local;
void main()
{
    float corner_alpha = 1.0;
    if (u_round_br > 0.0) {
        vec2 px = v_local * u_rect_size;
        vec2 c = vec2(u_rect_size.x - u_round_br, u_round_br);
        if (px.x > c.x && px.y < c.y) {
            float d = length(px - c);
            corner_alpha = clamp(u_round_br + 0.5 - d, 0.0, 1.0);
            if (corner_alpha <= 0.001) {
                discard;
            }
        }
    }

    vec3 blurred  = texture2D(u_blur_tex, v_uv).rgb;
    vec3 shell_pm = texture2D(u_shell_tex, v_uv).rgb;
    float lum     = dot(shell_pm, vec3(0.299, 0.587, 0.114));
    float eff_a   = clamp(u_alpha + lum * 0.85, 0.0, 1.0);
    gl_FragColor  = vec4(blurred * (1.0 - eff_a) + shell_pm, corner_alpha);
}
)";

    copy_prog_ = LinkProgram(kFullscreenVS, kCopyFS, "copy");
    down_prog_ = LinkProgram(kFullscreenVS, kKawaseDownFS, "kawase_down");
    up_prog_ = LinkProgram(kFullscreenVS, kKawaseUpFS, "kawase_up");
    comp_prog_ = LinkProgram(kCompVS, kCompFS, "comp");
    if (!copy_prog_ || !down_prog_ || !up_prog_ || !comp_prog_) {
        ReleaseGLResources();
        return false;
    }

    copy_u_tex_ = glGetUniformLocation(copy_prog_, "u_tex");
    down_u_tex_ = glGetUniformLocation(down_prog_, "u_tex");
    down_u_halfpixel_ = glGetUniformLocation(down_prog_, "u_halfpixel");
    down_u_offset_ = glGetUniformLocation(down_prog_, "u_offset");
    up_u_tex_ = glGetUniformLocation(up_prog_, "u_tex");
    up_u_halfpixel_ = glGetUniformLocation(up_prog_, "u_halfpixel");
    up_u_offset_ = glGetUniformLocation(up_prog_, "u_offset");
    comp_u_uv_rect_ = glGetUniformLocation(comp_prog_, "u_uv_rect");
    comp_u_blur_tex_ = glGetUniformLocation(comp_prog_, "u_blur_tex");
    comp_u_shell_tex_ = glGetUniformLocation(comp_prog_, "u_shell_tex");
    comp_u_alpha_ = glGetUniformLocation(comp_prog_, "u_alpha");
    comp_u_rect_size_ = glGetUniformLocation(comp_prog_, "u_rect_size");
    comp_u_round_br_ = glGetUniformLocation(comp_prog_, "u_round_br");

    static constexpr GLfloat kQuad[] = {
        0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f,
    };
    glGenBuffers(1, &quad_vbo_);
    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kQuad), kQuad, GL_STATIC_DRAW);

    gl_ready_ = true;
    std::cout << "[Unity-Blur] Dual Kawase "
                 "mip-pyramid renderer initialized "
                 "("
              << kPyramidLevels << " levels, offset=" << kKawaseOffset << ")" << std::endl;
    return true;
}

bool UnityBlurRenderer::EnsureRenderTargets(int out_w, int out_h) const {
    if (target_w_ == out_w && target_h_ == out_h && backdrop_tex_ && shell_fbo_ && mips_[0].fbo) {
        return true;
    }

    // Free old sized targets
    for (auto& mip : mips_) {
        if (mip.fbo)
            glDeleteFramebuffers(1, &mip.fbo);
        if (mip.tex)
            glDeleteTextures(1, &mip.tex);
        mip = {};
    }
    if (shell_fbo_) {
        glDeleteFramebuffers(1, &shell_fbo_);
        shell_fbo_ = 0;
    }
    if (shell_tex_) {
        glDeleteTextures(1, &shell_tex_);
        shell_tex_ = 0;
    }
    if (backdrop_tex_) {
        glDeleteTextures(1, &backdrop_tex_);
        backdrop_tex_ = 0;
    }

    backdrop_tex_ = CreateLinearTexture(out_w, out_h);

    shell_tex_ = CreateLinearTexture(out_w, out_h);
    glGenFramebuffers(1, &shell_fbo_);
    glBindFramebuffer(GL_FRAMEBUFFER, shell_fbo_);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, shell_tex_, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cerr << "[Unity-Blur] shell_fbo "
                     "incomplete!"
                  << std::endl;
        return false;
    }

    // Allocate Dual Kawase pyramid: 1/2 -> 1/4 ->
    // 1/8 -> 1/16
    int mw = out_w;
    int mh = out_h;
    for (int i = 0; i < kPyramidLevels; ++i) {
        mw = std::max(1, mw / 2);
        mh = std::max(1, mh / 2);

        auto& mip = mips_[static_cast<std::size_t>(i)];
        mip.width = mw;
        mip.height = mh;
        mip.tex = CreateLinearTexture(mw, mh);
        glGenFramebuffers(1, &mip.fbo);
        glBindFramebuffer(GL_FRAMEBUFFER, mip.fbo);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mip.tex, 0);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            std::cerr << "[Unity-Blur] mip[" << i << "] FBO incomplete!" << std::endl;
            return false;
        }
    }

    target_w_ = out_w;
    target_h_ = out_h;
    return true;
}

void UnityBlurRenderer::RunDualKawasePyramid(int out_w, int out_h) const {
    glDisable(GL_BLEND);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo_);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), nullptr);
    glActiveTexture(GL_TEXTURE0);

    // 1. Downsample chain: backdrop -> mip[0] ->
    // mip[1] -> mip[2] -> mip[3]
    glUseProgram(down_prog_);
    glUniform1i(down_u_tex_, 0);
    glUniform1f(down_u_offset_, kKawaseOffset);

    GLuint src_tex = backdrop_tex_;
    int src_w = out_w;
    int src_h = out_h;
    for (int i = 0; i < kPyramidLevels; ++i) {
        auto const& dst = mips_[static_cast<std::size_t>(i)];
        glBindFramebuffer(GL_FRAMEBUFFER, dst.fbo);
        glViewport(0, 0, dst.width, dst.height);
        glUniform2f(down_u_halfpixel_, 0.5f / static_cast<float>(src_w),
                    0.5f / static_cast<float>(src_h));
        glBindTexture(GL_TEXTURE_2D, src_tex);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        src_tex = dst.tex;
        src_w = dst.width;
        src_h = dst.height;
    }

    // 2. Upsample chain: mip[3] -> mip[2] -> mip[1]
    // -> mip[0] (final shared blurred backdrop)
    glUseProgram(up_prog_);
    glUniform1i(up_u_tex_, 0);
    glUniform1f(up_u_offset_, kKawaseOffset);

    for (int i = kPyramidLevels - 1; i > 0; --i) {
        auto const& src = mips_[static_cast<std::size_t>(i)];
        auto const& dst = mips_[static_cast<std::size_t>(i - 1)];
        glBindFramebuffer(GL_FRAMEBUFFER, dst.fbo);
        glViewport(0, 0, dst.width, dst.height);
        glUniform2f(up_u_halfpixel_, 0.5f / static_cast<float>(src.width),
                    0.5f / static_cast<float>(src.height));
        glBindTexture(GL_TEXTURE_2D, src.tex);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }
}

void UnityBlurRenderer::CompositeRegion(BlurRegion const& region, int out_w, int out_h,
                                        GLint real_fbo) const {
    int const bx0 = std::clamp(region.blur_x, 0, out_w);
    int const by0 = std::clamp(region.blur_y, 0, out_h);
    int const bx1 = std::clamp(region.blur_x + region.blur_w, 0, out_w);
    int const by1 = std::clamp(region.blur_y + region.blur_h, 0, out_h);
    int const bw = bx1 - bx0;
    int const bh = by1 - by0;
    if (bw <= 0 || bh <= 0) {
        return;
    }

    int const blur_gl_y = out_h - by1;
    float const u0 = static_cast<float>(bx0) / static_cast<float>(out_w);
    float const u1 = static_cast<float>(bx1) / static_cast<float>(out_w);
    float const v0 = static_cast<float>(blur_gl_y) / static_cast<float>(out_h);
    float const v1 = static_cast<float>(blur_gl_y + bh) / static_cast<float>(out_h);

    glBindFramebuffer(GL_FRAMEBUFFER, static_cast<GLuint>(real_fbo));
    glViewport(bx0, blur_gl_y, bw, bh);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    bool const need_blend = (region.round_bottom_right > 0.0f);
    if (need_blend) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    } else {
        glDisable(GL_BLEND);
    }

    glUseProgram(comp_prog_);
    glUniform4f(comp_u_uv_rect_, u0, v0, u1, v1);
    glUniform1f(comp_u_alpha_, region.overlay_alpha);
    glUniform2f(comp_u_rect_size_, static_cast<float>(bw), static_cast<float>(bh));
    glUniform1f(comp_u_round_br_, region.round_bottom_right);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, mips_[0].tex);
    glUniform1i(comp_u_blur_tex_, 0);

    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, shell_tex_);
    glUniform1i(comp_u_shell_tex_, 1);

    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    if (need_blend) {
        glDisable(GL_BLEND);
    }

    if (!first_blur_logged_) {
        first_blur_logged_ = true;
        GLenum const err = glGetError();
        std::cout << "[Unity-Blur] First Dual "
                     "Kawase pass: "
                  << region.tag << " (" << bw << "x" << bh << " at " << bx0 << "," << by0
                  << ", glError=0x" << std::hex << err << std::dec << ")" << std::endl;
    }
}

auto UnityBlurRenderer::render(mir::graphics::RenderableList const& renderables) const
    -> std::unique_ptr<mir::graphics::Framebuffer> {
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
            // Fullscreen overlays (Switcher /
            // Quicklist) share
            // (0,0,out_w,out_h) with the
            // Wallpaper on LAYER_BACKGROUND
            // (index 0). Never steal the
            // Wallpaper!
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
        inner_.render(renderables);
        return real_output_->commit();
    }

    real_output_->make_current();
    if (!EnsureGLInitialized() || !EnsureRenderTargets(out_w, out_h)) {
        proxy_->set_target_fbo(0);
        restore_mir_state();
        inner_.render(renderables);
        return real_output_->commit();
    }

    // 1. Render crisp backdrop (wallpaper + app
    // windows) directly to real output
    proxy_->set_target_fbo(0);
    restore_mir_state();
    inner_.render(backdrop_list);

    GLint real_fbo = 0;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &real_fbo);

    // 2. Snapshot crisp backdrop into backdrop_tex_
    glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, backdrop_tex_);
    glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, out_w, out_h);

    // 3. Render shell overlays into offscreen
    // shell_fbo_
    proxy_->set_target_fbo(shell_fbo_);
    glBindFramebuffer(GL_FRAMEBUFFER, shell_fbo_);
    glViewport(0, 0, out_w, out_h);
    inner_.render(overlay_list);

    // 4. Build single O(1) Dual Kawase blur pyramid
    // for the entire frame
    RunDualKawasePyramid(out_w, out_h);

    // 5. Restore crisp full-screen backdrop onto
    // real_fbo
    glBindFramebuffer(GL_FRAMEBUFFER, static_cast<GLuint>(real_fbo));
    glViewport(0, 0, out_w, out_h);
    glUseProgram(copy_prog_);
    glUniform1i(copy_u_tex_, 0);
    glBindTexture(GL_TEXTURE_2D, backdrop_tex_);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

    // 6. Composite every active blurred region from
    // the shared mips_[0].tex
    for (auto const& region : matched_regions) {
        CompositeRegion(region, out_w, out_h, real_fbo);
    }

    // 7. Restore clean GL state for Mir's renderer
    // and commit frame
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
