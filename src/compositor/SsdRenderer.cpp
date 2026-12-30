#include "SsdRenderer.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>

#include "CompositorGL.h"
#include "ShaderLoader.h"
#include "SvgLoader.h"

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

    std::string const rect_vs = nux::LoadShaderSource("compositor/ssd_rect.vert");
    std::string const rect_fs = nux::LoadShaderSource("compositor/ssd_rect.frag");
    std::string const tex_vs = nux::LoadShaderSource("compositor/ssd_tex.vert");
    std::string const tex_fs = nux::LoadShaderSource("compositor/ssd_tex.frag");
    std::string const shadow_vs = nux::LoadShaderSource("compositor/ssd_shadow.vert");
    std::string const shadow_fs = nux::LoadShaderSource("compositor/ssd_shadow.frag");
    if (rect_vs.empty() || rect_fs.empty() || tex_vs.empty() || tex_fs.empty() ||
        shadow_vs.empty() || shadow_fs.empty()) {
        return false;
    }

    rect_prog_ = gl_util::LinkProgram(rect_vs.c_str(), rect_fs.c_str(), "ssd_rect");
    tex_prog_ = gl_util::LinkProgram(tex_vs.c_str(), tex_fs.c_str(), "ssd_tex");
    shadow_prog_ = gl_util::LinkProgram(shadow_vs.c_str(), shadow_fs.c_str(), "ssd_shadow");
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

    // Load Ubuntu-Regular.ttf at 13px via shared FreeType2 FontAtlas
    std::string const font_path = std::string(UNITY_RESOURCES_DIR) + "/Ubuntu-Regular.ttf";
    std::vector<unsigned char> rgba;
    if (font_atlas_.Load(font_path, font_height_, true, rgba)) {
        glGenTextures(1, &font_tex_);
        glBindTexture(GL_TEXTURE_2D, font_tex_);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, nux::FontAtlas::kAtlasSize,
                     nux::FontAtlas::kAtlasSize, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba.data());
    }

    // Load official Unity 7 SVG window buttons at 18x18 via shared SvgLoader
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
            auto bmp = nux::LoadSvgBitmapRGBA(path, kSsdButtonSize, kSsdButtonSize);
            if (bmp.isNull()) {
                continue;
            }
            GLuint tex = 0;
            glGenTextures(1, &tex);
            glBindTexture(GL_TEXTURE_2D, tex);
            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, bmp.width(), bmp.height(), 0, GL_RGBA,
                         GL_UNSIGNED_BYTE, bmp.data());
            btn_tex_[b][s] = tex;
            ++loaded;
        }
    }

    std::cout << "[Unity-SSD] Ambiance decorations initialized (font="
              << (font_atlas_.IsLoaded() ? "OK" : "FALHA") << ", buttons=" << loaded << "/12)"
              << std::endl;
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
    return font_atlas_.MeasureWidth(text);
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
    if (font_atlas_.IsLoaded() && !d.title.empty()) {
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

            float const baseline = ty + (th - font_height_) * 0.5f + font_atlas_.Ascent() - 1.0f;
            nux::Color const text_col =
                d.active ? nux::colors::AmbianceText : nux::colors::AmbianceTextInactive;

            auto draw_str = [&](float ox, float oy, nux::Color const& col) {
                float cx = ox;
                std::size_t i = 0;
                while (i < title.size()) {
                    char32_t const cp = nux::FontAtlas::NextUtf8(title, i);
                    auto const* g = font_atlas_.GetGlyph(cp);
                    if (!g) {
                        continue;
                    }
                    float const gw = g->x1 - g->x0;
                    float const gh = g->y1 - g->y0;
                    if (gw > 0.0f && gh > 0.0f) {
                        DrawTex(cx + g->x0, oy + g->y0, gw, gh, out_w, out_h, font_tex_, g->u0,
                                g->v0, g->u1, g->v1, col, true);
                    }
                    cx += g->advance;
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
