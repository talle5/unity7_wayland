#include "DualKawasePass.h"

#include <algorithm>
#include <iostream>

#include "CompositorGL.h"
#include "ShaderLoader.h"

namespace unity::compositor {
namespace {

// Dual Kawase tuning (Hyprland / KWin sweet spot for crisp frosted acrylic glass)
constexpr float kKawaseOffset = 1.65f;

}  // namespace

void DualKawasePass::ReleaseGLResources() const {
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

bool DualKawasePass::EnsureInitialized() const {
    if (gl_ready_) {
        return true;
    }
    if (gl_init_attempted_) {
        return false;
    }
    gl_init_attempted_ = true;

    std::string const fullscreen_vs = nux::LoadShaderSource("compositor/fullscreen.vert");
    std::string const copy_fs = nux::LoadShaderSource("compositor/copy.frag");
    std::string const kawase_down_fs = nux::LoadShaderSource("compositor/kawase_down.frag");
    std::string const kawase_up_fs = nux::LoadShaderSource("compositor/kawase_up.frag");
    std::string const comp_vs = nux::LoadShaderSource("compositor/composite.vert");
    std::string const comp_fs = nux::LoadShaderSource("compositor/composite.frag");
    if (fullscreen_vs.empty() || copy_fs.empty() || kawase_down_fs.empty() ||
        kawase_up_fs.empty() || comp_vs.empty() || comp_fs.empty()) {
        return false;
    }

    copy_prog_ = gl_util::LinkProgram(fullscreen_vs.c_str(), copy_fs.c_str(), "copy");
    down_prog_ = gl_util::LinkProgram(fullscreen_vs.c_str(), kawase_down_fs.c_str(), "kawase_down");
    up_prog_ = gl_util::LinkProgram(fullscreen_vs.c_str(), kawase_up_fs.c_str(), "kawase_up");
    comp_prog_ = gl_util::LinkProgram(comp_vs.c_str(), comp_fs.c_str(), "comp");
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
    std::cout << "[Unity-Blur] Dual Kawase mip-pyramid renderer initialized (" << kPyramidLevels
              << " levels, offset=" << kKawaseOffset << ")" << std::endl;
    return true;
}

bool DualKawasePass::EnsureRenderTargets(int out_w, int out_h) const {
    if (target_w_ == out_w && target_h_ == out_h && backdrop_tex_ && shell_fbo_ && mips_[0].fbo) {
        return true;
    }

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

    backdrop_tex_ = gl_util::CreateLinearTexture(out_w, out_h);

    shell_tex_ = gl_util::CreateLinearTexture(out_w, out_h);
    glGenFramebuffers(1, &shell_fbo_);
    glBindFramebuffer(GL_FRAMEBUFFER, shell_fbo_);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, shell_tex_, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
        std::cerr << "[Unity-Blur] shell_fbo incomplete!" << std::endl;
        return false;
    }

    // Allocate Dual Kawase pyramid: 1/2 -> 1/4 -> 1/8 -> 1/16
    int mw = out_w;
    int mh = out_h;
    for (int i = 0; i < kPyramidLevels; ++i) {
        mw = std::max(1, mw / 2);
        mh = std::max(1, mh / 2);

        auto& mip = mips_[static_cast<std::size_t>(i)];
        mip.width = mw;
        mip.height = mh;
        mip.tex = gl_util::CreateLinearTexture(mw, mh);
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

void DualKawasePass::RunPyramid(int out_w, int out_h) const {
    glDisable(GL_BLEND);
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo_);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), nullptr);
    glActiveTexture(GL_TEXTURE0);

    // 1. Downsample chain: backdrop -> mip[0] -> mip[1] -> mip[2] -> mip[3]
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

    // 2. Upsample chain: mip[3] -> mip[2] -> mip[1] -> mip[0] (shared blurred backdrop)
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

void DualKawasePass::RestoreBackdrop(int out_w, int out_h, GLint real_fbo) const {
    glBindFramebuffer(GL_FRAMEBUFFER, static_cast<GLuint>(real_fbo));
    glViewport(0, 0, out_w, out_h);
    glUseProgram(copy_prog_);
    glUniform1i(copy_u_tex_, 0);
    glBindTexture(GL_TEXTURE_2D, backdrop_tex_);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

void DualKawasePass::CompositeRegion(BlurRegion const& region, int out_w, int out_h,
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
        std::cout << "[Unity-Blur] First Dual Kawase pass: " << region.tag << " (" << bw << "x"
                  << bh << " at " << bx0 << "," << by0 << ", glError=0x" << std::hex << err
                  << std::dec << ")" << std::endl;
    }
}

}  // namespace unity::compositor
