/*
 * Copyright (C) 2010-2012 Canonical Ltd
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 * Authored by: Neil Jagdish Patel <neil.patel@canonical.com>
 *              Marco Trevisan (Treviño) <3v1n0@ubuntu.com>
 */

#include "WindowButtons.h"

#include "NuxGraphics/GraphicsEngine.h"

#include <iostream>

namespace unity
{
namespace
{

constexpr int kButtonSize  = 19;
constexpr int kButtonGap   = 2;
constexpr int kLeftPadding = 6;
constexpr int kStripWidth  = kLeftPadding + 3 * kButtonSize + 2 * kButtonGap + 3; // 70

constexpr int kTexClose      = 0;
constexpr int kTexMinimize   = 1;
constexpr int kTexMaximize   = 2;
constexpr int kTexUnmaximize = 3;

} // namespace

WindowButtons::WindowButtons() = default;

WindowButtons::~WindowButtons() { ReleaseTextures(); }

void WindowButtons::LoadTextures(std::string const &resources_dir)
{
    struct Spec {
        int slot;
        char const *base;
    };

    static constexpr Spec kSpecs[] = {
        {     kTexClose,      "close_dash"},
        {  kTexMinimize,   "minimize_dash"},
        {  kTexMaximize,   "maximize_dash"},
        {kTexUnmaximize, "unmaximize_dash"},
    };

    int loaded = 0;
    for (auto const &spec : kSpecs) {
        std::string const prefix = resources_dir + "/" + spec.base;
        auto &set                = tex_sets_[static_cast<std::size_t>(spec.slot)];
        set.normal
            = nux::IOpenGLTexture2D::LoadFromFile(prefix + ".svg", kButtonSize, kButtonSize);
        set.prelight = nux::IOpenGLTexture2D::LoadFromFile(prefix + "_prelight.svg", kButtonSize,
                                                           kButtonSize);
        set.pressed  = nux::IOpenGLTexture2D::LoadFromFile(prefix + "_pressed.svg", kButtonSize,
                                                           kButtonSize);
        set.disabled = nux::IOpenGLTexture2D::LoadFromFile(prefix + "_disabled.svg", kButtonSize,
                                                           kButtonSize);

        if (set.normal)
            ++loaded;
        if (set.prelight)
            ++loaded;
        if (set.pressed)
            ++loaded;
        if (set.disabled)
            ++loaded;
    }

    std::cout << "[Unity-WindowButtons] SVG textures loaded: " << loaded << "/16" << std::endl;
}

void WindowButtons::ReleaseTextures()
{
    for (auto &set : tex_sets_) {
        set.Reset();
    }
}

void WindowButtons::SetVisible(bool visible)
{
    if (visible_ == visible) {
        return;
    }
    visible_ = visible;
    if (!visible_) {
        hovered_button_ = -1;
        pressed_button_ = -1;
    }
}

void WindowButtons::SetOverlayMode(bool overlay)
{
    if (overlay_mode_ == overlay) {
        return;
    }
    overlay_mode_ = overlay;
    if (overlay_mode_ && pressed_button_ != BTN_CLOSE) {
        pressed_button_ = -1;
    }
}

void WindowButtons::SetMaximized(bool maximized) { maximized_ = maximized; }

int WindowButtons::GetContentWidth() const { return visible_ ? kStripWidth : 0; }

bool WindowButtons::IsButtonEnabled(int index) const
{
    if (index == BTN_CLOSE) {
        return true;
    }
    if (index == BTN_MINIMIZE || index == BTN_MAXIMIZE) {
        return !overlay_mode_;
    }
    return false;
}

bool WindowButtons::IsInsideStrip(float x, float y) const
{
    if (!visible_) {
        return false;
    }
    float const x0 = static_cast<float>(last_origin_x_);
    float const y0 = static_cast<float>(last_origin_y_);
    return x >= x0 && x < x0 + static_cast<float>(kStripWidth) && y >= y0
           && y < y0 + static_cast<float>(last_bar_height_);
}

int WindowButtons::HitTest(float x, float y) const
{
    if (!visible_) {
        return -1;
    }

    int const btn_y = last_origin_y_ + (last_bar_height_ - kButtonSize) / 2;
    if (y < static_cast<float>(btn_y - 2) || y > static_cast<float>(btn_y + kButtonSize + 2)) {
        return -1;
    }

    for (int i = 0; i < BTN_COUNT; ++i) {
        int const bx = last_origin_x_ + kLeftPadding + i * (kButtonSize + kButtonGap);
        if (x >= static_cast<float>(bx) && x <= static_cast<float>(bx + kButtonSize)) {
            return i;
        }
    }
    return -1;
}

bool WindowButtons::HandleMouseMove(float x, float y)
{
    int const hit = HitTest(x, y);
    if (hovered_button_ == hit) {
        return false;
    }
    hovered_button_ = hit;
    return true;
}

bool WindowButtons::HandleMouseLeave()
{
    bool const changed = (hovered_button_ != -1 || pressed_button_ != -1);
    hovered_button_    = -1;
    pressed_button_    = -1;
    return changed;
}

bool WindowButtons::HandleMouseButton(float x, float y, bool pressed, bool &consumed)
{
    consumed = false;
    if (!visible_) {
        return false;
    }

    int const hit = HitTest(x, y);
    if (pressed) {
        if (IsInsideStrip(x, y)) {
            consumed = true;
        }
        int const next_pressed = (hit >= 0 && IsButtonEnabled(hit)) ? hit : -1;
        bool const changed     = (pressed_button_ != next_pressed || hovered_button_ != hit);
        hovered_button_        = hit;
        pressed_button_        = next_pressed;
        return changed;
    }

    // Release
    if (pressed_button_ < 0) {
        return false;
    }

    int const released_btn = pressed_button_;
    pressed_button_        = -1;
    hovered_button_        = hit;
    consumed               = true;

    if (hit == released_btn && IsButtonEnabled(released_btn)) {
        if (released_btn == BTN_CLOSE) {
            close_clicked.emit();
        } else if (released_btn == BTN_MINIMIZE) {
            minimize_clicked.emit();
        } else if (released_btn == BTN_MAXIMIZE) {
            maximize_toggle_clicked.emit();
        }
    }

    return true;
}

nux::IOpenGLTexture2D *WindowButtons::TextureForButton(int index) const
{
    int slot = kTexClose;
    if (index == BTN_MINIMIZE) {
        slot = kTexMinimize;
    } else if (index == BTN_MAXIMIZE) {
        slot = maximized_ ? kTexUnmaximize : kTexMaximize;
    }

    auto const &set = tex_sets_[static_cast<std::size_t>(slot)];
    if (!IsButtonEnabled(index)) {
        return set.disabled ? set.disabled.get() : set.normal.get();
    }
    if (pressed_button_ == index && hovered_button_ == index) {
        return set.pressed ? set.pressed.get() : set.normal.get();
    }
    if (hovered_button_ == index) {
        return set.prelight ? set.prelight.get() : set.normal.get();
    }
    return set.normal.get();
}

void WindowButtons::DrawButtons(nux::GraphicsEngine &gfx, int origin_x, int origin_y,
                                int bar_height)
{
    last_origin_x_   = origin_x;
    last_origin_y_   = origin_y;
    last_bar_height_ = bar_height > 0 ? bar_height : 24;

    if (!visible_) {
        return;
    }

    int const btn_y = origin_y + (last_bar_height_ - kButtonSize) / 2;
    for (int i = 0; i < BTN_COUNT; ++i) {
        int const bx = origin_x + kLeftPadding + i * (kButtonSize + kButtonGap);
        if (auto *tex = TextureForButton(i)) {
            gfx.QRP_1Tex(bx, btn_y, kButtonSize, kButtonSize, tex);
        }
    }
}

void WindowButtons::Draw(nux::GraphicsEngine & /*GfxContext*/, bool /*force_draw*/) {}

void WindowButtons::DrawContent(nux::GraphicsEngine &GfxContext, bool /*force_draw*/)
{
    auto const &geo = GetGeometry();
    DrawButtons(GfxContext, geo.x, geo.y, geo.height);
}

} // namespace unity
