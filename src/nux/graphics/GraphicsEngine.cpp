#include "GraphicsEngine.h"

#include <lunasvg.h>

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "stb_image.h"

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

bool HasSvgExtension(std::string const& path) {
    if (path.size() < 4) {
        return false;
    }
    std::string ext = path.substr(path.size() - 4);
    for (char& ch : ext) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return ext == ".svg";
}

}  // namespace

std::shared_ptr<IOpenGLTexture2D> IOpenGLTexture2D::LoadFromFile(std::string const& path,
                                                                 int target_width,
                                                                 int target_height) {
    if (HasSvgExtension(path)) {
        auto doc = lunasvg::Document::loadFromFile(path);
        if (!doc) {
            std::cerr << "[Unity-Nux] Falha ao "
                         "carregar SVG via "
                         "lunasvg: "
                      << path << std::endl;
            return nullptr;
        }

        auto bitmap = doc->renderToBitmap(target_width, target_height, 0x00000000);
        if (bitmap.isNull() || bitmap.width() <= 0 || bitmap.height() <= 0) {
            std::cerr << "[Unity-Nux] Falha ao "
                         "rasterizar SVG via "
                         "lunasvg: "
                      << path << std::endl;
            return nullptr;
        }

        bitmap.convertToRGBA();
        return CreateFromRGBA(bitmap.width(), bitmap.height(), bitmap.data());
    }

    int w = 0;
    int h = 0;
    int channels = 0;
    unsigned char* pixels = stbi_load(path.c_str(), &w, &h, &channels, 4);
    if (!pixels) {
        std::cerr << "[Unity-Nux] Falha ao "
                     "carregar imagem via "
                     "stb_image: "
                  << path << std::endl;
        return nullptr;
    }

    auto tex = CreateFromRGBA(w, h, pixels);
    stbi_image_free(pixels);
    return tex;
}

GraphicsEngine::GraphicsEngine() = default;

GraphicsEngine::~GraphicsEngine() = default;

bool GraphicsEngine::InitializeGL() {
    if (gl_initialized_) {
        return true;
    }

    is_gles_ = !epoxy_is_desktop_gl();

    std::string header = is_gles_ ? "#version 300 "
                                    "es\nprecision mediump "
                                    "float;\n"
                                  : "#version 330 core\n";

    std::string rect_vert_src = header + R"(
layout(location = 0) in vec2 a_pos;
uniform vec2 u_viewport;
uniform vec4 u_rect;
out vec2 v_local_pos;
out float v_uv_y;

void main()
{
    vec2 pixel_pos = u_rect.xy + a_pos * u_rect.zw;
    v_local_pos = a_pos * u_rect.zw;
    v_uv_y = a_pos.y;
    vec2 ndc = (pixel_pos / max(u_viewport, vec2(1.0))) * 2.0 - 1.0;
    gl_Position = vec4(ndc.x, -ndc.y, 0.0, 1.0);
}
)";

    std::string rect_frag_src = header + R"(
in vec2 v_local_pos;
in float v_uv_y;
out vec4 frag_color;

uniform vec4 u_rect;
uniform float u_radius;
uniform float u_border_width;
uniform vec4 u_fill_color;
uniform vec4 u_fill_color_bottom;
uniform vec4 u_border_color;

float rounded_box_sdf(vec2 p, vec2 half_size, float r)
{
    vec2 q = abs(p) - half_size + vec2(r);
    return length(max(q, 0.0)) + min(max(q.x, q.y), 0.0) - r;
}

void main()
{
    vec2 size = max(u_rect.zw, vec2(1.0));
    vec2 half_size = size * 0.5;
    float r = clamp(u_radius, 0.0, min(half_size.x, half_size.y));

    float dist = rounded_box_sdf(v_local_pos - half_size, half_size, r);
    float aa = max(fwidth(dist), 0.75);
    float outer_alpha = 1.0 - smoothstep(-aa * 0.5, aa * 0.5, dist);

    vec4 color = mix(u_fill_color, u_fill_color_bottom, v_uv_y);
    if (u_border_width > 0.0) {
        float inner_alpha = 1.0 - smoothstep(-aa * 0.5, aa * 0.5, dist + u_border_width);
        color = mix(u_border_color, color, inner_alpha);
    }

    float final_alpha = color.a * outer_alpha;
    if (final_alpha <= 0.001) {
        discard;
    }

    frag_color = vec4(color.rgb, final_alpha);
}
)";

    std::string tex_vert_src = header + R"(
layout(location = 0) in vec2 a_pos;
uniform vec2 u_viewport;
uniform vec4 u_rect;
uniform vec4 u_uv_rect;
out vec2 v_uv;

void main()
{
    vec2 pixel_pos = u_rect.xy + a_pos * u_rect.zw;
    v_uv = mix(u_uv_rect.xy, u_uv_rect.zw, a_pos);
    vec2 ndc = (pixel_pos / max(u_viewport, vec2(1.0))) * 2.0 - 1.0;
    gl_Position = vec4(ndc.x, -ndc.y, 0.0, 1.0);
}
)";

    std::string tex_frag_src = header + R"(
in vec2 v_uv;
out vec4 frag_color;

uniform sampler2D u_tex;
uniform vec4 u_color;
uniform int u_alpha_only;

void main()
{
    vec4 sample_col = texture(u_tex, v_uv);
    vec4 out_col = (u_alpha_only != 0)
        ? vec4(u_color.rgb, u_color.a * sample_col.r)
        : (sample_col * u_color);

    if (out_col.a <= 0.001) {
        discard;
    }
    frag_color = out_col;
}
)";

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
    font_loaded_ = false;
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

void GraphicsEngine::QRP_Color(int x, int y, int w, int h, RGBA const& color) {
    QRP_BorderRect(x, y, w, h, 0.0f, 0.0f, color, color);
}

void GraphicsEngine::QRP_ColorGradientV(int x, int y, int w, int h, RGBA const& top_color,
                                        RGBA const& bottom_color) {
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

void GraphicsEngine::QRP_RoundedRect(int x, int y, int w, int h, float radius, RGBA const& color) {
    QRP_BorderRect(x, y, w, h, radius, 0.0f, color, color);
}

void GraphicsEngine::QRP_BorderRect(int x, int y, int w, int h, float radius, float border_width,
                                    RGBA const& fill, RGBA const& border) {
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

void GraphicsEngine::QRP_1Tex(int x, int y, int w, int h, IOpenGLBaseTexture* tex,
                              RGBA const& tint) {
    if (!tex) {
        return;
    }
    QRP_1TexUV(static_cast<float>(x), static_cast<float>(y), static_cast<float>(w),
               static_cast<float>(h), tex->GetID(), 0.0f, 0.0f, 1.0f, 1.0f, tint, false);
}

void GraphicsEngine::QRP_1TexTiled(int x, int y, int w, int h, IOpenGLBaseTexture* tex,
                                   RGBA const& tint) {
    if (!tex || tex->GetWidth() <= 0 || tex->GetHeight() <= 0) {
        return;
    }
    tex->SetWrap(GL_REPEAT, GL_REPEAT);
    float const u1 = static_cast<float>(w) / static_cast<float>(tex->GetWidth());
    float const v1 = static_cast<float>(h) / static_cast<float>(tex->GetHeight());
    QRP_1TexUV(static_cast<float>(x), static_cast<float>(y), static_cast<float>(w),
               static_cast<float>(h), tex->GetID(), 0.0f, 0.0f, u1, v1, tint, false);
}

void GraphicsEngine::QRP_1Tex(int x, int y, int w, int h, TextureId tex_id, RGBA const& tint) {
    auto const* entry = TextureManager::Instance().Get(tex_id);
    if (!entry || !entry->gl_id || w <= 0 || h <= 0) {
        return;
    }
    QRP_1TexUV(static_cast<float>(x), static_cast<float>(y), static_cast<float>(w),
               static_cast<float>(h), entry->gl_id, entry->u0, entry->v0, entry->u1, entry->v1,
               tint, false);
}

void GraphicsEngine::QRP_1TexTiled(int x, int y, int w, int h, TextureId tex_id, RGBA const& tint) {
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
                                float v0, float u1, float v1, RGBA const& tint, bool alpha_only) {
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
    std::ifstream file(ttf_path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cerr << "[Unity-Nux] Falha ao abrir "
                     "fonte TTF: "
                  << ttf_path << std::endl;
        return false;
    }

    std::streamsize const size = file.tellg();
    if (size <= 0) {
        return false;
    }
    file.seekg(0, std::ios::beg);
    std::vector<unsigned char> ttf_data(static_cast<std::size_t>(size));
    if (!file.read(reinterpret_cast<char*>(ttf_data.data()), size)) {
        return false;
    }

    std::vector<unsigned char> bitmap(static_cast<std::size_t>(kFontAtlasSize * kFontAtlasSize), 0);
    int const baked = stbtt_BakeFontBitmap(ttf_data.data(), 0, pixel_height, bitmap.data(),
                                           kFontAtlasSize, kFontAtlasSize, 32, 96, font_cdata_);
    if (baked <= 0) {
        std::cerr << "[Unity-Nux] "
                     "stbtt_BakeFontBitmap "
                     "falhou para: "
                  << ttf_path << std::endl;
        return false;
    }

    stbtt_fontinfo info{};
    if (stbtt_InitFont(&info, ttf_data.data(), 0)) {
        int ascent = 0;
        int descent = 0;
        int line_gap = 0;
        stbtt_GetFontVMetrics(&info, &ascent, &descent, &line_gap);
        float const scale = stbtt_ScaleForPixelHeight(&info, pixel_height);
        font_ascent_ = static_cast<float>(ascent) * scale;
    } else {
        font_ascent_ = pixel_height * 0.8f;
    }

    if (font_texture_) {
        glDeleteTextures(1, &font_texture_);
        font_texture_ = 0;
    }

    glGenTextures(1, &font_texture_);
    glBindTexture(GL_TEXTURE_2D, font_texture_);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, kFontAtlasSize, kFontAtlasSize, 0, GL_RED,
                 GL_UNSIGNED_BYTE, bitmap.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    font_pixel_height_ = pixel_height;
    font_loaded_ = true;
    return true;
}

void GraphicsEngine::DrawText(std::string const& text, float x, float y, RGBA const& color) {
    if (!gl_initialized_ || !font_loaded_ || !font_texture_) {
        return;
    }

    float pen_x = x;
    float pen_y = y + font_ascent_;

    for (unsigned char const ch : text) {
        if (ch < 32 || ch > 127) {
            continue;
        }
        stbtt_aligned_quad q{};
        stbtt_GetBakedQuad(font_cdata_, kFontAtlasSize, kFontAtlasSize, static_cast<int>(ch) - 32,
                           &pen_x, &pen_y, &q, 1);
        QRP_1TexUV(q.x0, q.y0, q.x1 - q.x0, q.y1 - q.y0, font_texture_, q.s0, q.t0, q.s1, q.t1,
                   color, true);
    }
}

float GraphicsEngine::MeasureTextWidth(std::string const& text) const {
    if (!font_loaded_) {
        return 0.0f;
    }

    float pen_x = 0.0f;
    float pen_y = 0.0f;
    for (unsigned char const ch : text) {
        if (ch < 32 || ch > 127) {
            continue;
        }
        stbtt_aligned_quad q{};
        stbtt_GetBakedQuad(font_cdata_, kFontAtlasSize, kFontAtlasSize, static_cast<int>(ch) - 32,
                           &pen_x, &pen_y, &q, 1);
    }
    return pen_x;
}

}  // namespace nux
