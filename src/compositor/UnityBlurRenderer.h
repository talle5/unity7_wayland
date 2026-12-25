#pragma once

#include <GLES2/gl2.h>
#include <mir/geometry/rectangle.h>
#include <mir/renderer/gl/gl_surface.h>
#include <mir/renderer/renderer.h>
#include <mir/renderers/gl/renderer.h>

#include <array>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace unity::compositor {

struct BlurRegion {
    std::string tag;
    // Matches renderable.screen_position() in
    // output coordinates
    int match_x = 0;
    int match_y = 0;
    int match_w = 0;
    int match_h = 0;
    // Sub-region of the output to composite with
    // Dual Kawase backdrop blur
    int blur_x = 0;
    int blur_y = 0;
    int blur_w = 0;
    int blur_h = 0;
    float overlay_alpha = 0.72f;
    float round_bottom_right = 0.0f;
    bool active = true;
};

class UnityBlurBridge {
public:
    void SetRegion(BlurRegion region);
    void ClearRegion(std::string const& tag);
    [[nodiscard]] std::vector<BlurRegion> Snapshot() const;

private:
    mutable std::mutex mutex_;
    std::vector<BlurRegion> regions_;
};

class BlurProxyOutputSurface;

/**
 * Modern Wayland/Mir Dual Kawase backdrop blur
 * renderer (KWin / Hyprland style).
 *
 * Renders the crisp backdrop once, builds a single
 * O(1) mip pyramid (1/2 -> 1/4 -> 1/8 -> 1/16 and
 * back up using hardware bilinear Dual Kawase
 * downsample/upsample shaders), and composites every
 * active shell region from the shared blurred texture
 * with anti-aliased corner masking.
 */
class UnityBlurRenderer : public mir::renderer::Renderer {
public:
    static constexpr int kPyramidLevels = 4;

    UnityBlurRenderer(std::shared_ptr<mir::graphics::GLRenderingProvider> gl_provider,
                      std::unique_ptr<mir::graphics::gl::OutputSurface> output,
                      std::shared_ptr<UnityBlurBridge> blur_bridge);
    ~UnityBlurRenderer() override;

    void set_viewport(mir::geometry::Rectangle const& rect) override;
    void set_output_transform(glm::mat2 const& transform) override;
    void set_output_filter(MirOutputFilter filter) override;
    auto render(mir::graphics::RenderableList const& renderables) const
        -> std::unique_ptr<mir::graphics::Framebuffer> override;
    void suspend() override;

private:
    struct MipLevel {
        GLuint fbo = 0;
        GLuint tex = 0;
        int width = 0;
        int height = 0;
    };

    bool EnsureGLInitialized() const;
    bool EnsureRenderTargets(int out_w, int out_h) const;
    void RunDualKawasePyramid(int out_w, int out_h) const;
    void CompositeRegion(BlurRegion const& region, int out_w, int out_h, GLint real_fbo) const;
    void ReleaseGLResources() const;

    std::shared_ptr<UnityBlurBridge> blur_bridge_;
    mir::graphics::gl::OutputSurface* real_output_ = nullptr;  // owned by proxy_
    BlurProxyOutputSurface* proxy_ = nullptr;                  // owned by inner_
    mir::renderer::gl::Renderer inner_;

    mir::geometry::Rectangle viewport_{};

    mutable bool gl_init_attempted_ = false;
    mutable bool gl_ready_ = false;
    mutable bool first_blur_logged_ = false;

    mutable GLuint copy_prog_ = 0;
    mutable GLint copy_u_tex_ = -1;

    mutable GLuint down_prog_ = 0;
    mutable GLint down_u_tex_ = -1;
    mutable GLint down_u_halfpixel_ = -1;
    mutable GLint down_u_offset_ = -1;

    mutable GLuint up_prog_ = 0;
    mutable GLint up_u_tex_ = -1;
    mutable GLint up_u_halfpixel_ = -1;
    mutable GLint up_u_offset_ = -1;

    mutable GLuint comp_prog_ = 0;
    mutable GLint comp_u_uv_rect_ = -1;
    mutable GLint comp_u_blur_tex_ = -1;
    mutable GLint comp_u_shell_tex_ = -1;
    mutable GLint comp_u_alpha_ = -1;
    mutable GLint comp_u_rect_size_ = -1;
    mutable GLint comp_u_round_br_ = -1;

    mutable GLuint quad_vbo_ = 0;

    mutable GLuint backdrop_tex_ = 0;
    mutable GLuint shell_fbo_ = 0;
    mutable GLuint shell_tex_ = 0;
    mutable int target_w_ = 0;
    mutable int target_h_ = 0;

    mutable std::array<MipLevel, kPyramidLevels> mips_{};
};

}  // namespace unity::compositor
