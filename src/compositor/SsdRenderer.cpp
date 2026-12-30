#include "SsdRenderer.h"

#include <lunasvg.h>

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <vector>

#include "CompositorGL.h"

#ifndef UNITY_RESOURCES_DIR
#define UNITY_RESOURCES_DIR "resources"
#endif

namespace unity::compositor {

void SsdRenderer::ReleaseGLResources() const {
    if (rect_prog_) {
        glDeleteProgram(rect_prog_);
        rect_prog_ = 0;
    }
    if (tex_prog_) {
        glDeleteProgram(tex_prog_);
        tex_prog_ = 0;
    }
    if (shadow_prog_) {
        glDeleteProgram(shadow_prog_);
        shadow_prog_ = 0;
    }
    if (font_tex_) {
        glDeleteTextures(1, &font_tex_);
        font_tex_ = 0;
    }
    for (auto& row : btn_tex_) {
        for (GLuint& t : row) {
            if (t) {
                glDeleteTextures(1, &t);
                t = 0;
            }
        }
    }
    font_loaded_ = false;
    ready_ = false;
}

bool SsdRenderer::EnsureResources() const {
    if (ready_) {
        return true;
    }
    if (init_attempted_) {
        return false;
    }
    init_attempted_ = true;

    static constexpr char const* kDecoRectVS = R"(
attribute vec2 a_pos;
uniform vec2 u_viewport;
uniform vec4 u_rect;
varying mediump vec2 v_local;
varying mediump vec2 v_size;
void main()
{
    vec2 px = u_rect.xy + a_pos * u_rect.zw;
    v_local = a_pos * u_rect.zw;
    v_size = u_rect.zw;
    vec2 ndc = (px / u_viewport) * 2.0 - 1.0;
    gl_Position = vec4(ndc.x, -ndc.y, 0.0, 1.0);
}
)";

    static constexpr char const* kDecoRectFS = R"(
precision mediump float;
uniform vec4 u_color_top;
uniform vec4 u_color_bot;
uniform float u_top_radius;
uniform float u_border_w;
uniform vec4 u_border_color;
varying vec2 v_local;
varying vec2 v_size;
void main()
{
    vec2 size = v_size;
    float alpha = 1.0;
    float border_mask = 0.0;

    if (u_top_radius > 0.0) {
        if (v_local.y < u_top_radius) {
            float dx = min(v_local.x, size.x - v_local.x);
            if (dx < u_top_radius) {
                vec2 corner = vec2(u_top_radius - dx, u_top_radius - v_local.y);
                float dist = length(corner);
                alpha = clamp(u_top_radius + 0.5 - dist, 0.0, 1.0);
                if (u_border_w > 0.0) {
                    float inner = u_top_radius - u_border_w;
                    border_mask = clamp(dist - inner + 0.5, 0.0, 1.0);
                }
            }
        }
    }

    if (u_border_w > 0.0) {
        if (v_local.x < u_border_w || v_local.x > size.x - u_border_w ||
            v_local.y < u_border_w || v_local.y > size.y - u_border_w) {
            border_mask = 1.0;
        }
    }

    float t = clamp(v_local.y / max(size.y, 1.0), 0.0, 1.0);
    vec4 fill = mix(u_color_top, u_color_bot, t);
    vec4 col = mix(fill, u_border_color, border_mask);
    col.a *= alpha;
    if (col.a <= 0.002) {
        discard;
    }
    gl_FragColor = col;
}
)";

    static constexpr char const* kDecoTexVS = R"(
attribute vec2 a_pos;
uniform vec2 u_viewport;
uniform vec4 u_rect;
uniform vec4 u_uv_rect;
varying vec2 v_uv;
void main()
{
    vec2 px = u_rect.xy + a_pos * u_rect.zw;
    v_uv = mix(u_uv_rect.xy, u_uv_rect.zw, a_pos);
    vec2 ndc = (px / u_viewport) * 2.0 - 1.0;
    gl_Position = vec4(ndc.x, -ndc.y, 0.0, 1.0);
}
)";

    static constexpr char const* kDecoTexFS = R"(
precision mediump float;
uniform sampler2D u_tex;
uniform vec4 u_color;
uniform float u_alpha_only;
varying vec2 v_uv;
void main()
{
    vec4 s = texture2D(u_tex, v_uv);
    vec4 col = mix(s * u_color, vec4(u_color.rgb, s.a * u_color.a), u_alpha_only);
    if (col.a <= 0.002) {
        discard;
    }
    gl_FragColor = col;
}
)";

    static constexpr char const* kDecoShadowVS = R"(
attribute vec2 a_pos;
uniform vec2 u_viewport;
uniform vec4 u_rect;
uniform vec2 u_inner_center;
varying mediump vec2 v_rel;
void main()
{
    vec2 px = u_rect.xy + a_pos * u_rect.zw;
    v_rel = px - u_inner_center;
    vec2 ndc = (px / u_viewport) * 2.0 - 1.0;
    gl_Position = vec4(ndc.x, -ndc.y, 0.0, 1.0);
}
)";

    static constexpr char const* kDecoShadowFS = R"(
precision mediump float;
uniform vec2 u_half_size;
uniform float u_top_radius;
uniform float u_blur;
uniform float u_y_offset;
uniform float u_opacity;
varying vec2 v_rel;
float sdTopRoundedBox(vec2 p, vec2 b, float r_top)
{
    float r = (p.y < 0.0) ? r_top : 0.0;
    vec2 q = abs(p) - b + vec2(r);
    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - r;
}
void main()
{
    float d_win = sdTopRoundedBox(v_rel, u_half_size, u_top_radius);
    if (d_win <= 0.0) {
        discard;
    }
    float d_sh = max(sdTopRoundedBox(v_rel - vec2(0.0, u_y_offset), u_half_size, u_top_radius), 0.0);
    float t = d_sh / max(u_blur, 1.0);
    float alpha = u_opacity * exp(-t * t * 3.2);
    if (alpha <= 0.002) {
        discard;
    }
    gl_FragColor = vec4(0.0, 0.0, 0.0, alpha);
}
)";

    rect_prog_ = gl_util::LinkProgram(kDecoRectVS, kDecoRectFS, "ssd_rect");
    tex_prog_ = gl_util::LinkProgram(kDecoTexVS, kDecoTexFS, "ssd_tex");
    shadow_prog_ = gl_util::LinkProgram(kDecoShadowVS, kDecoShadowFS, "ssd_shadow");
    if (!rect_prog_ || !tex_prog_ || !shadow_prog_) {
        ReleaseGLResources();
        return false;
    }

    r_viewport_ = glGetUniformLocation(rect_prog_, "u_viewport");
    r_rect_ = glGetUniformLocation(rect_prog_, "u_rect");
    r_top_col_ = glGetUniformLocation(rect_prog_, "u_color_top");
    r_bot_col_ = glGetUniformLocation(rect_prog_, "u_color_bot");
    r_top_radius_ = glGetUniformLocation(rect_prog_, "u_top_radius");
    r_border_w_ = glGetUniformLocation(rect_prog_, "u_border_w");
    r_border_col_ = glGetUniformLocation(rect_prog_, "u_border_color");

    t_viewport_ = glGetUniformLocation(tex_prog_, "u_viewport");
    t_rect_ = glGetUniformLocation(tex_prog_, "u_rect");
    t_uv_rect_ = glGetUniformLocation(tex_prog_, "u_uv_rect");
    t_color_ = glGetUniformLocation(tex_prog_, "u_color");
    t_alpha_only_ = glGetUniformLocation(tex_prog_, "u_alpha_only");
    t_sampler_ = glGetUniformLocation(tex_prog_, "u_tex");

    s_viewport_ = glGetUniformLocation(shadow_prog_, "u_viewport");
    s_rect_ = glGetUniformLocation(shadow_prog_, "u_rect");
    s_inner_center_ = glGetUniformLocation(shadow_prog_, "u_inner_center");
    s_half_size_ = glGetUniformLocation(shadow_prog_, "u_half_size");
    s_top_radius_ = glGetUniformLocation(shadow_prog_, "u_top_radius");
    s_blur_ = glGetUniformLocation(shadow_prog_, "u_blur");
    s_y_offset_ = glGetUniformLocation(shadow_prog_, "u_y_offset");
    s_opacity_ = glGetUniformLocation(shadow_prog_, "u_opacity");

    // Load Ubuntu-Regular.ttf at 13px into an Color texture (255,255,255,alpha)
    std::string const font_path = std::string(UNITY_RESOURCES_DIR) + "/Ubuntu-Regular.ttf";
    std::ifstream file(font_path, std::ios::binary | std::ios::ate);
    if (file) {
        std::streamsize const sz = file.tellg();
        file.seekg(0, std::ios::beg);
        std::vector<unsigned char> ttf(static_cast<std::size_t>(sz));
        if (sz > 0 && file.read(reinterpret_cast<char*>(ttf.data()), sz)) {
            constexpr int kAtlas = 512;
            std::vector<unsigned char> gray(static_cast<std::size_t>(kAtlas * kAtlas), 0);
            int const bake = stbtt_BakeFontBitmap(ttf.data(), 0, font_height_, gray.data(), kAtlas,
                                                  kAtlas, 32, 96, font_cdata_);
            if (bake > 0) {
                std::vector<unsigned char> Color(static_cast<std::size_t>(kAtlas * kAtlas * 4),
                                                 255);
                for (std::size_t i = 0; i < gray.size(); ++i) {
                    Color[i * 4 + 3] = gray[i];
                }
                glGenTextures(1, &font_tex_);
                glBindTexture(GL_TEXTURE_2D, font_tex_);
                glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
                glTexImage2D(GL_TEXTURE_2D, 0, GL_Color, kAtlas, kAtlas, 0, GL_Color,
                             GL_UNSIGNED_BYTE, Color.data());

                stbtt_fontinfo finfo{};
                if (stbtt_InitFont(&finfo, ttf.data(), 0)) {
                    int asc = 0;
                    int desc = 0;
                    int line_gap = 0;
                    stbtt_GetFontVMetrics(&finfo, &asc, &desc, &line_gap);
                    float const scale = stbtt_ScaleForPixelHeight(&finfo, font_height_);
                    font_ascent_ = static_cast<float>(asc) * scale;
                }
                font_loaded_ = true;
            }
        }
    }

    // Load official Unity 7 SVG window buttons at 18x18
    static constexpr char const* kBtnFiles[3][4] = {
        {"close_dash.svg", "close_dash_prelight.svg", "close_dash_pressed.svg",
         "close_dash_disabled.svg"},
        {"minimize_dash.svg", "minimize_dash_prelight.svg", "minimize_dash_pressed.svg",
         "minimize_dash_disabled.svg"},
        {"maximize_dash.svg", "maximize_dash_prelight.svg", "maximize_dash_pressed.svg",
         "maximize_dash_disabled.svg"},
    };
    int loaded = 0;
    for (int b = 0; b < 3; ++b) {
        for (int s = 0; s < 4; ++s) {
            std::string const path = std::string(UNITY_RESOURCES_DIR) + "/" + kBtnFiles[b][s];
            auto doc = lunasvg::Document::loadFromFile(path);
            if (!doc) {
                continue;
            }
            auto bmp = doc->renderToBitmap(kSsdButtonSize, kSsdButtonSize, 0x00000000);
            if (bmp.isNull() || bmp.width() <= 0 || bmp.height() <= 0) {
                continue;
            }
            bmp.convertToColor();
            GLuint tex = 0;
            glGenTextures(1, &tex);
            glBindTexture(GL_TEXTURE_2D, tex);
            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_Color, bmp.width(), bmp.height(), 0, GL_Color,
                         GL_UNSIGNED_BYTE, bmp.data());
            btn_tex_[b][s] = tex;
            ++loaded;
        }
    }

    std::cout << "[Unity-SSD] Ambiance decorations initialized (font="
              << (font_loaded_ ? "OK" : "FALHA") << ", buttons=" << loaded << "/12)" << std::endl;
    ready_ = true;
    return true;
}

void SsdRenderer::DrawRect(float x, float y, float w, float h, int out_w, int out_h,
                           nux::Color const& top_col, nux::Color const& bot_col, float top_radius,
                           float border_w, nux::Color const& border_col) const {
    if (w <= 0.0f || h <= 0.0f) {
        return;
    }
    glUseProgram(rect_prog_);
    glUniform2f(r_viewport_, static_cast<float>(out_w), static_cast<float>(out_h));
    glUniform4f(r_rect_, x, y, w, h);
    glUniform4fv(r_top_col_, 1, top_col.Data());
    glUniform4fv(r_bot_col_, 1, bot_col.Data());
    glUniform1f(r_top_radius_, top_radius);
    glUniform1f(r_border_w_, border_w);
    glUniform4fv(r_border_col_, 1, border_col.Data());
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

void SsdRenderer::DrawTex(float x, float y, float w, float h, int out_w, int out_h, GLuint tex,
                          float u0, float v0, float u1, float v1, nux::Color const& color,
                          bool alpha_only) const {
    if (!tex || w <= 0.0f || h <= 0.0f) {
        return;
    }
    glUseProgram(tex_prog_);
    glUniform2f(t_viewport_, static_cast<float>(out_w), static_cast<float>(out_h));
    glUniform4f(t_rect_, x, y, w, h);
    glUniform4f(t_uv_rect_, u0, v0, u1, v1);
    glUniform4fv(t_color_, 1, color.Data());
    glUniform1f(t_alpha_only_, alpha_only ? 1.0f : 0.0f);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, tex);
    glUniform1i(t_sampler_, 0);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

float SsdRenderer::MeasureText(std::string const& text) const {
    if (!font_loaded_) {
        return 0.0f;
    }
    float x = 0.0f;
    float y = 0.0f;
    for (unsigned char c : text) {
        if (c < 32 || c >= 128) {
            c = '?';
        }
        stbtt_aligned_quad q{};
        stbtt_GetBakedQuad(font_cdata_, 512, 512, static_cast<int>(c) - 32, &x, &y, &q, 1);
    }
    return x;
}

void SsdRenderer::DrawShadow(float ix, float iy, float iw, float ih, int out_w, int out_h,
                             float top_radius, float blur, float y_offset, float opacity) const {
    if (!shadow_prog_ || iw <= 0.0f || ih <= 0.0f || opacity <= 0.0f) {
        return;
    }
    float const pad = blur * 1.4f + std::abs(y_offset) + 2.0f;
    glUseProgram(shadow_prog_);
    glUniform2f(s_viewport_, static_cast<float>(out_w), static_cast<float>(out_h));
    glUniform4f(s_rect_, ix - pad, iy - pad, iw + pad * 2.0f, ih + pad * 2.0f);
    glUniform2f(s_inner_center_, ix + iw * 0.5f, iy + ih * 0.5f);
    glUniform2f(s_half_size_, iw * 0.5f, ih * 0.5f);
    glUniform1f(s_top_radius_, top_radius);
    glUniform1f(s_blur_, blur);
    glUniform1f(s_y_offset_, y_offset);
    glUniform1f(s_opacity_, opacity);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
}

void SsdRenderer::Draw(WindowDecoration const& d, int wx, int wy, int ww, int wh, int out_w,
                       int out_h, GLuint quad_vbo) const {
    if (!EnsureResources() || ww <= 0 || wh <= 0) {
        return;
    }

    float const tx = static_cast<float>(wx);
    float const ty = static_cast<float>(wy - kSsdTitlebarHeight);
    float const tw = static_cast<float>(ww);
    float const th = static_cast<float>(kSsdTitlebarHeight);
    float const total_h = static_cast<float>(wh + kSsdTitlebarHeight);

    glDisable(GL_SCISSOR_TEST);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBindBuffer(GL_ARRAY_BUFFER, quad_vbo);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, nullptr);

    // 1. Single-pass SDF Gaussian drop shadow hugging the rounded top corners
    DrawShadow(tx - 1.0f, ty, tw + 2.0f, total_h + 1.0f, out_w, out_h, 6.0f,
               d.active ? 16.0f : 11.0f, d.active ? 4.0f : 2.0f, d.active ? 0.45f : 0.25f);

    // 2. Crisp 1px outer frame around client area (left, right, bottom)
    nux::Color const frame_col =
        d.active ? nux::colors::AmbianceFrameActive : nux::colors::AmbianceFrameInactive;
    DrawRect(tx - 1.0f, static_cast<float>(wy), 1.0f, static_cast<float>(wh), out_w, out_h,
             frame_col, frame_col, 0.0f, 0.0f, nux::colors::Transparent);
    DrawRect(tx + tw, static_cast<float>(wy), 1.0f, static_cast<float>(wh), out_w, out_h, frame_col,
             frame_col, 0.0f, 0.0f, nux::colors::Transparent);
    DrawRect(tx - 1.0f, static_cast<float>(wy + wh), tw + 2.0f, 1.0f, out_w, out_h, frame_col,
             frame_col, 0.0f, 0.0f, nux::colors::Transparent);

    // 3. Ambiance 28px rounded-top titlebar (#59574F -> #3C3B37 active)
    nux::Color const top_col =
        d.active ? nux::colors::AmbianceTop.WithAlpha(0.98f) : nux::colors::AmbianceInactiveTop;
    nux::Color const bot_col = d.active ? nux::colors::AmbianceBottom.WithAlpha(0.98f)
                                        : nux::colors::AmbianceInactiveBottom;
    DrawRect(tx - 1.0f, ty, tw + 2.0f, th, out_w, out_h, top_col, bot_col, 6.0f, 1.0f, frame_col);

    // Subtle top bevel highlight + bottom separator line
    nux::Color const highlight = nux::colors::White.WithAlpha(0.12f);
    nux::Color const sep = nux::colors::Black.WithAlpha(0.45f);
    DrawRect(tx + 5.0f, ty + 1.0f, std::max(0.0f, tw - 10.0f), 1.0f, out_w, out_h, highlight,
             highlight, 0.0f, 0.0f, nux::colors::Transparent);
    DrawRect(tx, ty + th - 1.0f, tw, 1.0f, out_w, out_h, sep, sep, 0.0f, 0.0f,
             nux::colors::Transparent);

    // 4. Official Unity 7 [Close][Minimize][Maximize] buttons on the left
    float const by = ty + (th - static_cast<float>(kSsdButtonSize)) * 0.5f;
    for (int i = 0; i < 3; ++i) {
        int state = 0;
        if (!d.active) {
            state = 3;
        } else if (d.pressed_button == i) {
            state = 2;
        } else if (d.hovered_button == i) {
            state = 1;
        }
        GLuint tex = btn_tex_[i][state];
        if (!tex) {
            tex = btn_tex_[i][0];
        }
        float const bx = tx + static_cast<float>(kSsdButtonLeftPad + i * kSsdButtonStep);
        DrawTex(bx, by, static_cast<float>(kSsdButtonSize), static_cast<float>(kSsdButtonSize),
                out_w, out_h, tex, 0.0f, 0.0f, 1.0f, 1.0f, nux::colors::White, false);
    }

    // 5. Window title (Ubuntu-Regular 13px, Ambiance off-white + 1px shadow)
    if (font_loaded_ && !d.title.empty()) {
        float const text_left = tx + 78.0f;
        float const max_w = std::max(0.0f, tw - 90.0f);
        if (max_w > 10.0f) {
            std::string title = d.title;
            if (MeasureText(title) > max_w) {
                while (!title.empty() && MeasureText(title + "...") > max_w) {
                    title.pop_back();
                }
                title += "...";
            }

            float const baseline = ty + (th - font_height_) * 0.5f + font_ascent_ - 1.0f;
            nux::Color const text_col =
                d.active ? nux::colors::AmbianceText : nux::colors::AmbianceTextInactive;

            auto draw_str = [&](float ox, float oy, nux::Color const& col) {
                float cx = ox;
                float cy = oy;
                for (unsigned char c : title) {
                    if (c < 32 || c >= 128) {
                        c = '?';
                    }
                    stbtt_aligned_quad q{};
                    stbtt_GetBakedQuad(font_cdata_, 512, 512, static_cast<int>(c) - 32, &cx, &cy,
                                       &q, 1);
                    DrawTex(q.x0, q.y0, q.x1 - q.x0, q.y1 - q.y0, out_w, out_h, font_tex_, q.s0,
                            q.t0, q.s1, q.t1, col, true);
                }
            };

            draw_str(text_left, baseline + 1.0f, nux::colors::TextShadow);
            draw_str(text_left, baseline, text_col);
        }
    }

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glUseProgram(0);
}

}  // namespace unity::compositor
