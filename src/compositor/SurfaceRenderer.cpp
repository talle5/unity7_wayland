#include "SurfaceRenderer.h"

#include <mir/graphics/buffer.h>
#include <mir/graphics/program.h>
#include <mir/graphics/program_factory.h>
#include <mir/graphics/renderable.h>
// clang-format off
#ifndef __gl_h_
#define __gl_h_  // <GLES2/gl2.h> already provides GLuint; prevent Mir's <GL/gl.h> conflict
#endif
#include <mir/graphics/texture.h>
// clang-format on

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <unordered_map>

#include "CompositorGL.h"
#include "MirGraphicsCompat.h"
#include "ShaderLoader.h"

namespace unity::compositor {

namespace {

class ScopedSurfaceGLState {
public:
    ScopedSurfaceGLState() {
        glGetIntegerv(GL_CURRENT_PROGRAM, &program_);
        glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &array_buffer_);
        glGetIntegerv(GL_ACTIVE_TEXTURE, &active_texture_);
        glGetIntegerv(GL_BLEND_SRC_RGB, &blend_src_rgb_);
        glGetIntegerv(GL_BLEND_DST_RGB, &blend_dst_rgb_);
        glGetIntegerv(GL_BLEND_SRC_ALPHA, &blend_src_alpha_);
        glGetIntegerv(GL_BLEND_DST_ALPHA, &blend_dst_alpha_);
        glGetIntegerv(GL_SCISSOR_BOX, scissor_box_.data());
        CaptureEnabled(GL_BLEND, blend_enabled_);
        CaptureEnabled(GL_DEPTH_TEST, depth_enabled_);
        CaptureEnabled(GL_CULL_FACE, cull_enabled_);
        CaptureEnabled(GL_SCISSOR_TEST, scissor_enabled_);

        glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_ENABLED, &attrib_enabled_);
        glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_BUFFER_BINDING, &attrib_buffer_);
        glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_SIZE, &attrib_size_);
        glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_TYPE, &attrib_type_);
        glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_NORMALIZED, &attrib_normalized_);
        glGetVertexAttribiv(0, GL_VERTEX_ATTRIB_ARRAY_STRIDE, &attrib_stride_);
        glGetVertexAttribPointerv(0, GL_VERTEX_ATTRIB_ARRAY_POINTER, &attrib_pointer_);

        for (std::size_t i = 0; i < texture_bindings_.size(); ++i) {
            glActiveTexture(static_cast<GLenum>(GL_TEXTURE0 + i));
            glGetIntegerv(GL_TEXTURE_BINDING_2D, &texture_bindings_[i]);
        }
        glActiveTexture(static_cast<GLenum>(active_texture_));
    }

    ~ScopedSurfaceGLState() {
        glUseProgram(static_cast<GLuint>(program_));
        glBindBuffer(GL_ARRAY_BUFFER, static_cast<GLuint>(attrib_buffer_));
        glVertexAttribPointer(0, attrib_size_, static_cast<GLenum>(attrib_type_),
                              static_cast<GLboolean>(attrib_normalized_), attrib_stride_,
                              attrib_pointer_);
        glBindBuffer(GL_ARRAY_BUFFER, static_cast<GLuint>(array_buffer_));
        if (attrib_enabled_) {
            glEnableVertexAttribArray(0);
        } else {
            glDisableVertexAttribArray(0);
        }
        glBlendFuncSeparate(
            static_cast<GLenum>(blend_src_rgb_), static_cast<GLenum>(blend_dst_rgb_),
            static_cast<GLenum>(blend_src_alpha_), static_cast<GLenum>(blend_dst_alpha_));
        RestoreEnabled(GL_BLEND, blend_enabled_);
        RestoreEnabled(GL_DEPTH_TEST, depth_enabled_);
        RestoreEnabled(GL_CULL_FACE, cull_enabled_);
        glScissor(scissor_box_[0], scissor_box_[1], scissor_box_[2], scissor_box_[3]);
        RestoreEnabled(GL_SCISSOR_TEST, scissor_enabled_);
        for (std::size_t i = 0; i < texture_bindings_.size(); ++i) {
            glActiveTexture(static_cast<GLenum>(GL_TEXTURE0 + i));
            glBindTexture(GL_TEXTURE_2D, static_cast<GLuint>(texture_bindings_[i]));
        }
        glActiveTexture(static_cast<GLenum>(active_texture_));
    }

    ScopedSurfaceGLState(ScopedSurfaceGLState const&) = delete;
    ScopedSurfaceGLState& operator=(ScopedSurfaceGLState const&) = delete;

private:
    static void CaptureEnabled(GLenum capability, GLboolean& value) {
        value = glIsEnabled(capability);
    }

    static void RestoreEnabled(GLenum capability, GLboolean value) {
        if (value) {
            glEnable(capability);
        } else {
            glDisable(capability);
        }
    }

    GLint program_ = 0;
    GLint array_buffer_ = 0;
    GLint active_texture_ = GL_TEXTURE0;
    GLint blend_src_rgb_ = GL_ONE;
    GLint blend_dst_rgb_ = GL_ZERO;
    GLint blend_src_alpha_ = GL_ONE;
    GLint blend_dst_alpha_ = GL_ZERO;
    GLint attrib_enabled_ = GL_FALSE;
    GLint attrib_buffer_ = 0;
    GLint attrib_size_ = 4;
    GLint attrib_type_ = GL_FLOAT;
    GLint attrib_normalized_ = GL_FALSE;
    GLint attrib_stride_ = 0;
    void* attrib_pointer_ = nullptr;
    std::array<GLint, 4> scissor_box_{};
    std::array<GLint, 8> texture_bindings_{};
    GLboolean blend_enabled_ = GL_FALSE;
    GLboolean depth_enabled_ = GL_FALSE;
    GLboolean cull_enabled_ = GL_FALSE;
    GLboolean scissor_enabled_ = GL_FALSE;
};

class SurfaceProgram : public mir::graphics::gl::Program {
public:
    GLuint id = 0;
    GLint u_viewport = -1;
    GLint u_rect = -1;
    GLint u_uv_rect = -1;
    GLint u_alpha = -1;
};

}  // namespace

class SurfaceRenderer::ProgramFactoryImpl : public mir::graphics::gl::ProgramFactory {
public:
    mir::graphics::gl::Program& compile_fragment_shader(void const* id,
                                                        char const* extension_fragment,
                                                        char const* fragment_fragment) override {
        if (auto it = cache_.find(id); it != cache_.end()) {
            return *it->second;
        }

        std::string const surface_vs = nux::LoadShaderSource("compositor/surface.vert");
        std::string const fs = nux::LoadShaderTemplate(
            "compositor/surface.frag", extension_fragment ? extension_fragment : "",
            fragment_fragment ? fragment_fragment : "");

        auto prog = std::make_unique<SurfaceProgram>();
        if (!surface_vs.empty() && !fs.empty()) {
            prog->id = gl_util::LinkProgram(surface_vs.c_str(), fs.c_str(), "mir_surface");
        }
        if (prog->id) {
            prog->u_viewport = glGetUniformLocation(prog->id, "u_viewport");
            prog->u_rect = glGetUniformLocation(prog->id, "u_rect");
            prog->u_uv_rect = glGetUniformLocation(prog->id, "u_uv_rect");
            prog->u_alpha = glGetUniformLocation(prog->id, "u_alpha");

            glUseProgram(prog->id);
            for (int i = 0; i < 8; ++i) {
                std::string const name = "tex[" + std::to_string(i) + "]";
                GLint const loc = glGetUniformLocation(prog->id, name.c_str());
                if (loc >= 0) {
                    glUniform1i(loc, i);
                }
            }
            glUseProgram(0);
        }

        auto& ref = *prog;
        cache_.emplace(id, std::move(prog));
        return ref;
    }

    void ReleaseGLResources() {
        for (auto& [_, prog] : cache_) {
            if (prog && prog->id) {
                glDeleteProgram(prog->id);
                prog->id = 0;
            }
        }
        cache_.clear();
    }

private:
    std::unordered_map<void const*, std::unique_ptr<SurfaceProgram>> cache_;
};

SurfaceRenderer::SurfaceRenderer(std::shared_ptr<mir::graphics::GLRenderingProvider> gl_provider)
    : gl_provider_(std::move(gl_provider)), factory_(std::make_unique<ProgramFactoryImpl>()) {}

SurfaceRenderer::~SurfaceRenderer() = default;

void SurfaceRenderer::ReleaseGLResources() const {
    if (factory_) {
        factory_->ReleaseGLResources();
    }
}

void SurfaceRenderer::Draw(mir::graphics::Renderable const& renderable, int out_w, int out_h,
                           GLuint quad_vbo) const {
    if (!gl_provider_ || !factory_ || out_w <= 0 || out_h <= 0) {
        return;
    }

    auto buf = renderable.buffer();
    if (!buf) {
        return;
    }

    [[maybe_unused]] ScopedSurfaceGLState const gl_state;

    auto const clip = renderable.clip_area();
    if (clip) {
        int const cw = clip->size.width.as_int();
        int const ch = clip->size.height.as_int();
        if (cw <= 0 || ch <= 0) {
            return;
        }
        int const cx = clip->top_left.x.as_int();
        int const cy = clip->top_left.y.as_int();
        glEnable(GL_SCISSOR_TEST);
        glScissor(cx, out_h - (cy + ch), cw, ch);
    } else {
        glDisable(GL_SCISSOR_TEST);
    }

    auto tex = gl_provider_->as_texture(buf);
    if (!tex) {
        return;
    }

    auto const& prog = static_cast<SurfaceProgram const&>(tex->shader(*factory_));
    if (!prog.id) {
        return;
    }

    auto const buf_size = buf->size();
    float const bw = std::max(1.0f, static_cast<float>(buf_size.width.as_int()));
    float const bh = std::max(1.0f, static_cast<float>(buf_size.height.as_int()));

    auto const src = renderable.src_bounds();
    float const sx = static_cast<float>(src.top_left.x.as_value());
    float const sy = static_cast<float>(src.top_left.y.as_value());
    float const sw = static_cast<float>(src.size.width.as_value());
    float const sh = static_cast<float>(src.size.height.as_value());

    float const u0 = sx / bw;
    float const u1 = (sx + sw) / bw;
    float v0 = 0.0f;
    float v1 = 1.0f;
    if (tex->layout() == mir::graphics::gl::Texture::Layout::TopRowFirst) {
        v0 = 1.0f - sy / bh;
        v1 = 1.0f - (sy + sh) / bh;
    } else {
        v0 = sy / bh;
        v1 = (sy + sh) / bh;
    }

    auto const pos = renderable.screen_position();
    float const alpha = renderable.alpha();
    if (renderable.shaped() || alpha < 1.0f) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    } else {
        glDisable(GL_BLEND);
    }

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(GLfloat), nullptr);

    glUseProgram(prog.id);
    glUniform2f(prog.u_viewport, static_cast<float>(out_w), static_cast<float>(out_h));
    glUniform4f(prog.u_rect, static_cast<float>(pos.top_left.x.as_int()),
                static_cast<float>(pos.top_left.y.as_int()),
                static_cast<float>(pos.size.width.as_int()),
                static_cast<float>(pos.size.height.as_int()));
    glUniform4f(prog.u_uv_rect, u0, v0, u1, v1);
    glUniform1f(prog.u_alpha, alpha);

    tex->bind();
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    tex->add_syncpoint();
}

}  // namespace unity::compositor
