#include "GraphicsEngine.h"
#include "ShaderLoader.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace nux {
namespace {

GLuint CompileShader(GLenum type, char const* source, char const* label) {
    GLuint shader = glCreateShader(type);
    if (!shader) {
        std::cerr << "[Unity-Nux] Falha ao "
                     "criar shader: "
                  << label << std::endl;
        return 0;
    }

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLint log_len = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_len);
        std::string log(static_cast<std::size_t>(log_len > 0 ? log_len : 1), '\0');
        glGetShaderInfoLog(shader, log_len, nullptr, log.data());
        std::cerr << "[Unity-Nux] Erro ao "
                     "compilar shader "
                  << label << ":\n"
                  << log << std::endl;
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint LinkProgram(char const* vert_src, char const* frag_src, char const* label) {
    GLuint vs = CompileShader(GL_VERTEX_SHADER, vert_src, label);
    GLuint fs = CompileShader(GL_FRAGMENT_SHADER, frag_src, label);
    if (!vs || !fs) {
        if (vs)
            glDeleteShader(vs);
        if (fs)
            glDeleteShader(fs);
        return 0;
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint linked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (!linked) {
        GLint log_len = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &log_len);
        std::string log(static_cast<std::size_t>(log_len > 0 ? log_len : 1), '\0');
        glGetProgramInfoLog(program, log_len, nullptr, log.data());
        std::cerr << "[Unity-Nux] Erro ao "
                     "linkar programa GL ("
                  << label << "):\n"
                  << log << std::endl;
        glDeleteProgram(program);
        return 0;
    }

    return program;
}

}  // namespace

GraphicsEngine::GraphicsEngine() = default;

GraphicsEngine::~GraphicsEngine() = default;

bool GraphicsEngine::InitializeGL() {
    if (gl_initialized_) {
        return true;
    }

    is_gles_ = true;

    std::string header = "#version 300 es\nprecision mediump float;\n";

    std::string const rect_vs_body = LoadShaderSource("gfx/rect.vert");
    std::string const rect_fs_body = LoadShaderSource("gfx/rect.frag");
    std::string const tex_vs_body = LoadShaderSource("gfx/tex.vert");
    std::string const tex_fs_body = LoadShaderSource("gfx/tex.frag");
    if (rect_vs_body.empty() || rect_fs_body.empty() || tex_vs_body.empty() ||
        tex_fs_body.empty()) {
        return false;
    }

    std::string const rect_vert_src = header + rect_vs_body;
    std::string const rect_frag_src = header + rect_fs_body;
    std::string const tex_vert_src = header + tex_vs_body;
    std::string const tex_frag_src = header + tex_fs_body;

    shader_program_ = LinkProgram(rect_vert_src.c_str(), rect_frag_src.c_str(), "rect");
    tex_program_ = LinkProgram(tex_vert_src.c_str(), tex_frag_src.c_str(), "tex");
    if (!shader_program_ || !tex_program_) {
        ShutdownGL();
        return false;
    }

    u_viewport_ = glGetUniformLocation(shader_program_, "u_viewport");
    u_rect_ = glGetUniformLocation(shader_program_, "u_rect");
    u_radius_ = glGetUniformLocation(shader_program_, "u_radius");
    u_border_width_ = glGetUniformLocation(shader_program_, "u_border_width");
    u_fill_color_ = glGetUniformLocation(shader_program_, "u_fill_color");
    u_fill_color_bottom_ = glGetUniformLocation(shader_program_, "u_fill_color_bottom");
    u_border_color_ = glGetUniformLocation(shader_program_, "u_border_color");

    u_tex_viewport_ = glGetUniformLocation(tex_program_, "u_viewport");
    u_tex_rect_ = glGetUniformLocation(tex_program_, "u_rect");
    u_tex_uv_rect_ = glGetUniformLocation(tex_program_, "u_uv_rect");
    u_tex_color_ = glGetUniformLocation(tex_program_, "u_color");
    u_tex_alpha_only_ = glGetUniformLocation(tex_program_, "u_alpha_only");
    u_tex_sampler_ = glGetUniformLocation(tex_program_, "u_tex");

    static constexpr float kQuadVertices[] = {
        0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
    };

    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);

    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(kQuadVertices), kQuadVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    GLenum err = glGetError();
    if (err != GL_NO_ERROR) {
        std::cerr << "[Unity-Nux] Erro OpenGL em "
                     "InitializeGL: 0x"
                  << std::hex << err << std::dec << std::endl;
    }

    gl_initialized_ = true;
    return true;
}

void GraphicsEngine::ShutdownGL() {
    if (font_texture_) {
        glDeleteTextures(1, &font_texture_);
        font_texture_ = 0;
    }
    clip_stack_.clear();

    if (vbo_) {
        glDeleteBuffers(1, &vbo_);
        vbo_ = 0;
    }
    if (vao_) {
        glDeleteVertexArrays(1, &vao_);
        vao_ = 0;
    }
    if (shader_program_) {
        glDeleteProgram(shader_program_);
        shader_program_ = 0;
    }
    if (tex_program_) {
        glDeleteProgram(tex_program_);
        tex_program_ = 0;
    }
    active_program_ = 0;
    gl_initialized_ = false;
}

void GraphicsEngine::UseProgram(GLuint program) {
    if (active_program_ == program) {
        return;
    }
    glUseProgram(program);
    active_program_ = program;

    if (program == shader_program_) {
        glUniform2f(u_viewport_, static_cast<float>(viewport_width_),
                    static_cast<float>(viewport_height_));
    } else if (program == tex_program_) {
        glUniform2f(u_tex_viewport_, static_cast<float>(viewport_width_),
                    static_cast<float>(viewport_height_));
        glUniform1i(u_tex_sampler_, 0);
    }
}

void GraphicsEngine::SetLogicalViewport(int logical_w, int logical_h, int scale_factor) {
    viewport_width_ = logical_w > 0 ? logical_w : 1;
    viewport_height_ = logical_h > 0 ? logical_h : 1;
    scale_factor_ = scale_factor > 0 ? scale_factor : 1;
    glViewport(0, 0, viewport_width_ * scale_factor_, viewport_height_ * scale_factor_);
}

void GraphicsEngine::ApplyCurrentClip() {
    if (clip_stack_.empty()) {
        glDisable(GL_SCISSOR_TEST);
        return;
    }

    Geometry const& c = clip_stack_.back();
    int const sx = c.x * scale_factor_;
    int const sw = std::max(0, c.width * scale_factor_);
    int const sh = std::max(0, c.height * scale_factor_);
    int const sy = (viewport_height_ - (c.y + c.height)) * scale_factor_;

    glEnable(GL_SCISSOR_TEST);
    glScissor(sx, sy, sw, sh);
}

void GraphicsEngine::PushClippingRectangle(Geometry const& rect) {
    Geometry clipped = rect;
    if (!clip_stack_.empty()) {
        Geometry const& prev = clip_stack_.back();
        int const x0 = std::max(prev.x, rect.x);
        int const y0 = std::max(prev.y, rect.y);
        int const x1 = std::min(prev.x + prev.width, rect.x + rect.width);
        int const y1 = std::min(prev.y + prev.height, rect.y + rect.height);
        clipped = Geometry(x0, y0, std::max(0, x1 - x0), std::max(0, y1 - y0));
    }
    clip_stack_.push_back(clipped);
    ApplyCurrentClip();
}

void GraphicsEngine::PopClippingRectangle() {
    if (!clip_stack_.empty()) {
        clip_stack_.pop_back();
    }
    ApplyCurrentClip();
}

void GraphicsEngine::Clear(float r, float g, float b, float a) {
    glClearColor(r, g, b, a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void GraphicsEngine::BeginFrame() {
    clip_stack_.clear();
    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

    active_program_ = 0;
    if (gl_initialized_) {
        glBindVertexArray(vao_);
        UseProgram(shader_program_);
    }
}

void GraphicsEngine::EndFrame() {
    clip_stack_.clear();
    glDisable(GL_SCISSOR_TEST);
    glBindVertexArray(0);
    glUseProgram(0);
    active_program_ = 0;
}

void GraphicsEngine::QRP_Color(int x, int y, int w, int h, Color const& color) {
    QRP_BorderRect(x, y, w, h, 0.0f, 0.0f, color, color);
}

void GraphicsEngine::QRP_ColorGradientV(int x, int y, int w, int h, Color const& top_color,
                                        Color const& bottom_color) {
    if (!gl_initialized_ || w <= 0 || h <= 0) {
        return;
    }

    UseProgram(shader_program_);
    glUniform4f(u_rect_, static_cast<float>(x), static_cast<float>(y), static_cast<float>(w),
                static_cast<float>(h));
    glUniform1f(u_radius_, 0.0f);
    glUniform1f(u_border_width_, 0.0f);
    glUniform4f(u_fill_color_, top_color.r, top_color.g, top_color.b, top_color.a);
    glUniform4f(u_fill_color_bottom_, bottom_color.r, bottom_color.g, bottom_color.b,
                bottom_color.a);
    glUniform4f(u_border_color_, top_color.r, top_color.g, top_color.b, top_color.a);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void GraphicsEngine::QRP_RoundedRect(int x, int y, int w, int h, float radius, Color const& color) {
    QRP_BorderRect(x, y, w, h, radius, 0.0f, color, color);
}

void GraphicsEngine::QRP_BorderRect(int x, int y, int w, int h, float radius, float border_width,
                                    Color const& fill, Color const& border) {
    if (!gl_initialized_ || w <= 0 || h <= 0) {
        return;
    }

    UseProgram(shader_program_);
    glUniform4f(u_rect_, static_cast<float>(x), static_cast<float>(y), static_cast<float>(w),
                static_cast<float>(h));
    glUniform1f(u_radius_, radius);
    glUniform1f(u_border_width_, border_width);
    glUniform4f(u_fill_color_, fill.r, fill.g, fill.b, fill.a);
    glUniform4f(u_fill_color_bottom_, fill.r, fill.g, fill.b, fill.a);
    glUniform4f(u_border_color_, border.r, border.g, border.b, border.a);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void GraphicsEngine::QRP_1Tex(int x, int y, int w, int h, TextureId tex_id, Color const& tint) {
    auto const* entry = TextureManager::Instance().Get(tex_id);
    if (!entry || !entry->gl_id || w <= 0 || h <= 0) {
        return;
    }
    QRP_1TexUV(static_cast<float>(x), static_cast<float>(y), static_cast<float>(w),
               static_cast<float>(h), entry->gl_id, entry->u0, entry->v0, entry->u1, entry->v1,
               tint, false);
}

void GraphicsEngine::QRP_1TexTiled(int x, int y, int w, int h, TextureId tex_id,
                                   Color const& tint) {
    auto const* entry = TextureManager::Instance().Get(tex_id);
    if (!entry || !entry->gl_id || w <= 0 || h <= 0 || entry->width == 0 || entry->height == 0) {
        return;
    }
    float const u1 = static_cast<float>(w) / static_cast<float>(entry->width);
    float const v1 = static_cast<float>(h) / static_cast<float>(entry->height);
    QRP_1TexUV(static_cast<float>(x), static_cast<float>(y), static_cast<float>(w),
               static_cast<float>(h), entry->gl_id, 0.0f, 0.0f, u1, v1, tint, false);
}

void GraphicsEngine::QRP_1TexUV(float x, float y, float w, float h, GLuint tex_id, float u0,
                                float v0, float u1, float v1, Color const& tint, bool alpha_only) {
    if (!gl_initialized_ || !tex_id || w <= 0.0f || h <= 0.0f) {
        return;
    }

    UseProgram(tex_program_);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex_id);
    glUniform4f(u_tex_rect_, x, y, w, h);
    glUniform4f(u_tex_uv_rect_, u0, v0, u1, v1);
    glUniform4f(u_tex_color_, tint.r, tint.g, tint.b, tint.a);
    glUniform1i(u_tex_alpha_only_, alpha_only ? 1 : 0);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

bool GraphicsEngine::LoadFont(std::string const& ttf_path, float pixel_height) {
    std::vector<unsigned char> bitmap;
    if (!font_atlas_.Load(ttf_path, pixel_height, false, bitmap)) {
        return false;
    }

    if (font_texture_) {
        glDeleteTextures(1, &font_texture_);
        font_texture_ = 0;
    }

    glGenTextures(1, &font_texture_);
    glBindTexture(GL_TEXTURE_2D, font_texture_);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, FontAtlas::kAtlasSize, FontAtlas::kAtlasSize, 0, GL_RED,
                 GL_UNSIGNED_BYTE, bitmap.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    return true;
}

void GraphicsEngine::DrawText(std::string const& text, float x, float y, Color const& color) {
    if (!gl_initialized_ || !font_atlas_.IsLoaded() || !font_texture_) {
        return;
    }

    float pen_x = x;
    float const baseline = y + font_atlas_.Ascent();
    std::size_t i = 0;
    while (i < text.size()) {
        char32_t const cp = FontAtlas::NextUtf8(text, i);
        auto const* g = font_atlas_.GetGlyph(cp);
        if (!g) {
            continue;
        }
        float const w = g->x1 - g->x0;
        float const h = g->y1 - g->y0;
        if (w > 0.0f && h > 0.0f) {
            QRP_1TexUV(pen_x + g->x0, baseline + g->y0, w, h, font_texture_, g->u0, g->v0, g->u1,
                       g->v1, color, true);
        }
        pen_x += g->advance;
    }
}

float GraphicsEngine::MeasureTextWidth(std::string const& text) const {
    return font_atlas_.MeasureWidth(text);
}

}  // namespace nux
