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

#ifndef WINDOW_BUTTONS_H
#define WINDOW_BUTTONS_H

#include "Nux/View.h"
#include "NuxCore/ModernSignals.h"
#include "NuxGraphics/TextureManager.h"

#include <array>
#include <string>

namespace unity
{

class WindowButtons : public nux::View
{
public:
    WindowButtons();
    ~WindowButtons() override;

    WindowButtons(WindowButtons const &)            = delete;
    WindowButtons &operator=(WindowButtons const &) = delete;

    void LoadTextures(std::string const &resources_dir);
    void ReleaseTextures();

    void SetVisible(bool visible);
    [[nodiscard]] bool IsVisible() const { return visible_; }

    void SetOverlayMode(bool overlay);
    [[nodiscard]] bool IsOverlayMode() const { return overlay_mode_; }

    void SetMaximized(bool maximized);
    [[nodiscard]] bool IsMaximized() const { return maximized_; }

    [[nodiscard]] int GetContentWidth() const;

    bool HandleMouseMove(float x, float y);
    bool HandleMouseLeave();
    bool HandleMouseButton(float x, float y, bool pressed, bool &consumed);

    void DrawButtons(nux::GraphicsEngine &gfx, int origin_x, int origin_y, int bar_height);

    nux::Signal<void()> close_clicked;
    nux::Signal<void()> minimize_clicked;
    nux::Signal<void()> maximize_toggle_clicked;

protected:
    void Draw(nux::GraphicsEngine &GfxContext, bool force_draw) override;
    void DrawContent(nux::GraphicsEngine &GfxContext, bool force_draw) override;

private:
    enum ButtonIndex { BTN_CLOSE = 0, BTN_MINIMIZE = 1, BTN_MAXIMIZE = 2, BTN_COUNT = 3 };

    struct ButtonStateTextures {
        nux::TextureId normal   = nux::kInvalidTextureId;
        nux::TextureId prelight = nux::kInvalidTextureId;
        nux::TextureId pressed  = nux::kInvalidTextureId;
        nux::TextureId disabled = nux::kInvalidTextureId;

        void Reset()
        {
            normal   = nux::kInvalidTextureId;
            prelight = nux::kInvalidTextureId;
            pressed  = nux::kInvalidTextureId;
            disabled = nux::kInvalidTextureId;
        }
    };

    [[nodiscard]] bool IsButtonEnabled(int index) const;
    [[nodiscard]] int HitTest(float x, float y) const;
    [[nodiscard]] bool IsInsideStrip(float x, float y) const;
    [[nodiscard]] nux::TextureId TextureForButton(int index) const;

    std::array<ButtonStateTextures, 4> tex_sets_; // close, minimize, maximize, unmaximize

    bool visible_        = false;
    bool overlay_mode_   = false;
    bool maximized_      = false;
    int hovered_button_  = -1;
    int pressed_button_  = -1;
    int last_origin_x_   = 0;
    int last_origin_y_   = 0;
    int last_bar_height_ = 24;
};

} // namespace unity

#endif // WINDOW_BUTTONS_H
