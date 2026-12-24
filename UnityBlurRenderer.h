#pragma once

#include <mir/geometry/rectangle.h>
#include <mir/renderer/gl/gl_surface.h>
#include <mir/renderer/renderer.h>
#include <mir/renderers/gl/renderer.h>

#include <GLES2/gl2.h>

#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace unity::compositor
{

struct BlurRegion
{
    std::string tag;
    // Matches renderable.screen_position() in output coordinates
    int match_x = 0;
    int match_y = 0;
    int match_w = 0;
    int match_h = 0;
    // Actual backdrop region to blur (e.g. Panel is 44px tall with shadow, but only blurs 24px)
    int blur_x = 0;
    int blur_y = 0;
    int blur_w = 0;
    int blur_h = 0;
    float overlay_alpha = 0.72f;
    float round_bottom_right = 0.0f;
    bool active = true;
};

class UnityBlurBridge
{
public:
    void SetRegion(BlurRegion region);
    void ClearRegion(std::string const &tag);
    [[nodiscard]] std::vector<BlurRegion> Snapshot() const;

private:
    mutable std::mutex mutex_;
    std::vector<BlurRegion> regions_;
};

class BlurProxyOutputSurface;

class UnityBlurRenderer : public mir::renderer::Renderer
{
public:
    UnityBlurRenderer(std::shared_ptr<mir::graphics::GLRenderingProvider> gl_provider,
                      std::unique_ptr<mir::graphics::gl::OutputSurface> output,
                      std::shared_ptr<UnityBlurBridge> blur_bridge);
    ~UnityBlurRenderer() override;

    void set_viewport(mir::geometry::Rectangle const &rect) override;
    void set_output_transform(glm::mat2 const &transform) override;
    void set_output_filter(MirOutputFilter filter) override;
    auto render(mir::graphics::RenderableList const &renderables) const
        -> std::unique_ptr<mir::graphics::Framebuffer> override;
    void suspend() override;

private:
    bool EnsureGLInitialized() const;
    bool EnsureBuffers(int cap_w, int cap_h, int half_w, int half_h) const;
    bool EnsureShellFbo(int out_w, int out_h) const;
    bool EnsureBackdropTex(int out_w, int out_h) const;
    bool BlurRegionIntoPing(BlurRegion const &region, int out_w, int out_h,
                            float &u0, float &v0, float &u1, float &v1) const;
    void RestoreBackdropToOutput(int out_w, int out_h) const;
    void CompositeBlurredRegion(BlurRegion const &region, int out_w, int out_h,
                                float u0, float v0, float u1, float v1) const;

    std::shared_ptr<UnityBlurBridge> blur_bridge_;
    mir::graphics::gl::OutputSurface *real_output_ = nullptr; // owned by proxy_
    BlurProxyOutputSurface *proxy_ = nullptr;                 // owned by inner_
    mir::renderer::gl::Renderer inner_;

    mir::geometry::Rectangle viewport_{};

    mutable bool gl_init_attempted_ = false;
    mutable bool gl_ready_ = false;
    mutable bool first_blur_logged_ = false;

    mutable GLuint copy_prog_ = 0;
    mutable GLint copy_u_uv_rect_ = -1;
    mutable GLint copy_u_tex_ = -1;

    mutable GLuint blur_prog_ = 0;
    mutable GLint blur_u_dir_ = -1;
    mutable GLint blur_u_tex_ = -1;

    mutable GLuint comp_prog_ = 0;
    mutable GLint comp_u_blur_uv_ = -1;
    mutable GLint comp_u_shell_uv_ = -1;
    mutable GLint comp_u_blur_tex_ = -1;
    mutable GLint comp_u_shell_tex_ = -1;
    mutable GLint comp_u_alpha_ = -1;
    mutable GLint comp_u_rect_size_ = -1;
    mutable GLint comp_u_round_br_ = -1;

    mutable GLuint quad_vbo_ = 0;
    mutable GLuint capture_tex_ = 0;
    mutable int capture_w_ = 0;
    mutable int capture_h_ = 0;

    mutable GLuint ping_fbo_ = 0;
    mutable GLuint ping_tex_ = 0;
    mutable GLuint pong_fbo_ = 0;
    mutable GLuint pong_tex_ = 0;
    mutable int half_w_ = 0;
    mutable int half_h_ = 0;

    mutable GLuint shell_fbo_ = 0;
    mutable GLuint shell_tex_ = 0;
    mutable int shell_w_ = 0;
    mutable int shell_h_ = 0;

    mutable GLuint backdrop_tex_ = 0;
    mutable int backdrop_w_ = 0;
    mutable int backdrop_h_ = 0;
};

} // namespace unity::compositor
