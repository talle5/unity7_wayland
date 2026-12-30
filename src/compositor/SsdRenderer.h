#pragma once

#include <GLES2/gl2.h>

#include <array>
#include <cstdint>
#include <string>

#include "Color.h"
#include "stb_truetype.h"

namespace unity::compositor {

inline constexpr int kSsdTitlebarHeight = 28;
inline constexpr int kSsdButtonSize = 18;
inline constexpr int kSsdButtonLeftPad = 8;
inline constexpr int kSsdButtonStep = 22;

struct WindowDecoration {
    uint64_t id = 0;
    int win_x = 0;
    int win_y = 0;
    int win_w = 0;
    int win_h = 0;
    bool active = false;
    int hovered_button = -1;  // 0=close, 1=minimize, 2=maximize
    int pressed_button = -1;
    std::string title;
};

/**
 * Renders Unity 7 Ambiance server-side window decorations (rounded titlebar,
 * 1px border, SDF Gaussian drop shadow, official SVG buttons, Ubuntu title).
 */
class SsdRenderer {
public:
    void Draw(WindowDecoration const& d, int wx, int wy, int ww, int wh, int out_w, int out_h,
              GLuint quad_vbo) const;
    void ReleaseGLResources() const;

private:
    bool EnsureResources() const;
    void DrawRect(float x, float y, float w, float h, int out_w, int out_h,
                  nux::Color const& top_col, nux::Color const& bot_col, float top_radius,
                  float border_w, nux::Color const& border_col) const;
    void DrawTex(float x, float y, float w, float h, int out_w, int out_h, GLuint tex, float u0,
                 float v0, float u1, float v1, nux::Color const& color, bool alpha_only) const;
    void DrawShadow(float ix, float iy, float iw, float ih, int out_w, int out_h, float top_radius,
                    float blur, float y_offset, float opacity) const;
    float MeasureText(std::string const& text) const;

    mutable bool init_attempted_ = false;
    mutable bool ready_ = false;

    mutable GLuint rect_prog_ = 0;
    mutable GLint r_viewport_ = -1;
    mutable GLint r_rect_ = -1;
    mutable GLint r_top_col_ = -1;
    mutable GLint r_bot_col_ = -1;
    mutable GLint r_top_radius_ = -1;
    mutable GLint r_border_w_ = -1;
    mutable GLint r_border_col_ = -1;

    mutable GLuint tex_prog_ = 0;
    mutable GLint t_viewport_ = -1;
    mutable GLint t_rect_ = -1;
    mutable GLint t_uv_rect_ = -1;
    mutable GLint t_color_ = -1;
    mutable GLint t_alpha_only_ = -1;
    mutable GLint t_sampler_ = -1;

    mutable GLuint shadow_prog_ = 0;
    mutable GLint s_viewport_ = -1;
    mutable GLint s_rect_ = -1;
    mutable GLint s_inner_center_ = -1;
    mutable GLint s_half_size_ = -1;
    mutable GLint s_top_radius_ = -1;
    mutable GLint s_blur_ = -1;
    mutable GLint s_y_offset_ = -1;
    mutable GLint s_opacity_ = -1;

    mutable GLuint font_tex_ = 0;
    mutable stbtt_bakedchar font_cdata_[96]{};
    mutable float font_height_ = 13.0f;
    mutable float font_ascent_ = 10.0f;
    mutable bool font_loaded_ = false;

    mutable std::array<std::array<GLuint, 4>, 3> btn_tex_{};
};

}  // namespace unity::compositor
