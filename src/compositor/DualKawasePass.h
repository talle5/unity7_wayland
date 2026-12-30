#pragma once

#include <GLES2/gl2.h>

#include <array>
#include <string>

namespace unity::compositor {

struct BlurRegion {
    std::string tag;
    // Matches renderable.screen_position() in output coordinates
    int match_x = 0;
    int match_y = 0;
    int match_w = 0;
    int match_h = 0;
    // Sub-region of the output to composite with Dual Kawase backdrop blur
    int blur_x = 0;
    int blur_y = 0;
    int blur_w = 0;
    int blur_h = 0;
    float overlay_alpha = 0.72f;
    float round_bottom_right = 0.0f;
    bool active = true;
};

/**
 * Dual Kawase mip-pyramid GPU backdrop blur pass (1/2 -> 1/4 -> 1/8 -> 1/16
 * and back up) plus offscreen shell/backdrop textures and region compositing.
 */
class DualKawasePass {
public:
    static constexpr int kPyramidLevels = 4;

    bool EnsureInitialized() const;
    bool EnsureRenderTargets(int out_w, int out_h) const;
    void RunPyramid(int out_w, int out_h) const;
    void RestoreBackdrop(int out_w, int out_h, GLint real_fbo) const;
    void CompositeRegion(BlurRegion const& region, int out_w, int out_h, GLint real_fbo) const;
    void ReleaseGLResources() const;

    [[nodiscard]] bool IsReady() const noexcept {
        return gl_ready_;
    }
    [[nodiscard]] GLuint QuadVbo() const noexcept {
        return quad_vbo_;
    }
    [[nodiscard]] GLuint BackdropTex() const noexcept {
        return backdrop_tex_;
    }
    [[nodiscard]] GLuint ShellFbo() const noexcept {
        return shell_fbo_;
    }

private:
    struct MipLevel {
        GLuint fbo = 0;
        GLuint tex = 0;
        int width = 0;
        int height = 0;
    };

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
