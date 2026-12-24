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

#include "PanelView.h"

#include "NuxGraphics/GraphicsEngine.h"

#include <algorithm>
#include <ctime>
#include <iostream>
#include <string>

namespace unity::panel
{
namespace
{

constexpr int kDefaultPanelHeight     = 24;
constexpr int kRefineGradientMidpoint = 959;

std::string CurrentClockString()
{
    std::time_t const now = std::time(nullptr);
    std::tm tm_buf{};
    localtime_r(&now, &tm_buf);
    char buf[16]{};
    std::strftime(buf, sizeof(buf), "%H:%M", &tm_buf);
    return std::string(buf);
}

} // namespace

PanelView::PanelView(MockableBaseWindow *parent) : parent_(parent)
{
    // Authentic Unity 7 Ambiance top-panel charcoal
    bg_layer_ = std::make_unique<nux::ColorLayer>(nux::RGBA(0.22f, 0.21f, 0.20f, opacity_), true);
    bg_darken_layer_
        = std::make_unique<nux::ColorLayer>(nux::RGBA(0.08f, 0.06f, 0.09f, 0.45f), false);

    SetMinimumHeight(kDefaultPanelHeight);

    window_buttons_.close_clicked.connect([this]() { close_clicked.emit(); });
    window_buttons_.minimize_clicked.connect([this]() { minimize_clicked.emit(); });
    window_buttons_.maximize_toggle_clicked.connect([this]() { maximize_toggle_clicked.emit(); });
    UpdateWindowButtonsState();
}

PanelView::~PanelView() = default;

void PanelView::LoadTextures(std::string const &resources_dir)
{
    panel_sheen_  = nux::IOpenGLTexture2D::LoadFromFile(resources_dir + "/dash_sheen.png");
    panel_shadow_ = nux::IOpenGLTexture2D::LoadFromFile(resources_dir + "/panel_shadow.png");
    bg_refine_tex_
        = nux::IOpenGLTexture2D::LoadFromFile(resources_dir + "/refine_gradient_panel.png");
    bg_refine_single_column_tex_ = nux::IOpenGLTexture2D::LoadFromFile(
        resources_dir + "/refine_gradient_panel_single_column.png");
    window_buttons_.LoadTextures(resources_dir);

    std::cout << "[Unity-PanelView] Textures loaded: "
              << "dash_sheen=" << (panel_sheen_ ? "OK" : "FALHA")
              << ", panel_shadow=" << (panel_shadow_ ? "OK" : "FALHA")
              << ", refine_gradient_panel=" << (bg_refine_tex_ ? "OK" : "FALHA")
              << ", refine_gradient_panel_single_column="
              << (bg_refine_single_column_tex_ ? "OK" : "FALHA") << std::endl;
}

void PanelView::ReleaseTextures()
{
    window_buttons_.ReleaseTextures();
    panel_sheen_.reset();
    panel_shadow_.reset();
    bg_refine_tex_.reset();
    bg_refine_single_column_tex_.reset();
}

void PanelView::SetMonitor(int monitor) { monitor_ = monitor; }

int PanelView::GetMonitor() const { return monitor_; }

bool PanelView::IsActive() const { return is_active_; }

void PanelView::SetActive(bool active) { is_active_ = active; }

bool PanelView::InOverlayMode() const { return overlay_is_open_; }

void PanelView::EnableOverlayMode(bool overlay_mode)
{
    if (overlay_is_open_ == overlay_mode) {
        return;
    }

    overlay_is_open_ = overlay_mode;
    UpdateWindowButtonsState();
    ForceUpdateBackground();
    overlay_mode_changed.emit(overlay_is_open_);
}

void PanelView::SetOverlayOpen(bool open, int dash_width)
{
    stored_dash_width_ = dash_width;
    EnableOverlayMode(open);
}

void PanelView::SetOpacity(float opacity)
{
    float const clamped = std::clamp(opacity, 0.0001f, 1.0f);
    if (opacity_ == clamped) {
        return;
    }

    opacity_ = clamped;
    ForceUpdateBackground();
}

float PanelView::GetOpacity() const { return opacity_; }

bool PanelView::IsTransparent() const { return opacity_ < 1.0f || InOverlayMode(); }

void PanelView::SetOpacityMaximizedToggle(bool enabled)
{
    if (opacity_maximized_toggle_ == enabled) {
        return;
    }

    opacity_maximized_toggle_ = enabled;
    ForceUpdateBackground();
}

int PanelView::GetStoredDashWidth() const { return stored_dash_width_; }

void PanelView::SetActiveTitle(std::string const &title)
{ active_title_ = title.empty() ? "Unity Desktop" : title; }

std::string const &PanelView::GetActiveTitle() const { return active_title_; }

void PanelView::SetActiveWindowState(uint64_t window_id, std::string const &title, bool maximized)
{
    active_window_id_        = window_id;
    active_window_maximized_ = maximized;
    active_title_            = title.empty() ? "Unity Desktop" : title;
    UpdateWindowButtonsState();
}

uint64_t PanelView::GetActiveWindowId() const { return active_window_id_; }

bool PanelView::IsActiveWindowMaximized() const { return active_window_maximized_; }

void PanelView::UpdateWindowButtonsState()
{
    window_buttons_.SetOverlayMode(overlay_is_open_);
    window_buttons_.SetMaximized(active_window_maximized_);
    window_buttons_.SetVisible(overlay_is_open_ || active_window_id_ != 0);
}

bool PanelView::HandleMouseMove(float x, float y)
{
    if (y >= static_cast<float>(kDefaultPanelHeight)) {
        return window_buttons_.HandleMouseLeave();
    }
    return window_buttons_.HandleMouseMove(x, y);
}

bool PanelView::HandleMouseLeave() { return window_buttons_.HandleMouseLeave(); }

bool PanelView::HandleMouseButton(float x, float y, bool pressed, uint32_t time_ms)
{
    if (y >= static_cast<float>(kDefaultPanelHeight)) {
        return false;
    }

    bool consumed      = false;
    bool const changed = window_buttons_.HandleMouseButton(x, y, pressed, consumed);
    if (consumed) {
        last_titlebar_click_ms_ = 0;
        return changed;
    }

    if (pressed && !overlay_is_open_ && active_window_id_ != 0) {
        if (last_titlebar_click_ms_ != 0 && (time_ms - last_titlebar_click_ms_) <= 350) {
            last_titlebar_click_ms_ = 0;
            maximize_toggle_clicked.emit();
            return true;
        }
        last_titlebar_click_ms_ = time_ms;
    }

    return changed;
}

std::string PanelView::GetName() const { return "UnityPanel"; }

void PanelView::Resize(int width, int height)
{
    int const safe_w = width > 0 ? width : 1;
    int const safe_h = height > 0 ? height : kDefaultPanelHeight;

    SetMinimumSize(safe_w, safe_h);
    SetMaximumSize(safe_w, safe_h);
    SetGeometry(nux::Geometry(0, 0, safe_w, safe_h));

    if (parent_) {
        parent_->SetGeometry(nux::Geometry(0, 0, safe_w, safe_h));
    }
}

void PanelView::UpdateBackground()
{
    if (!is_dirty_) {
        return;
    }

    is_dirty_ = false;

    if (overlay_is_open_) {
        // Aubergine-tinted translucent bar when Dash/overlay is active
        bg_layer_ = std::make_unique<nux::ColorLayer>(
            nux::RGBA(0.17f, 0.09f, 0.14f, std::min(opacity_, 0.85f)), true);
    } else {
        // Authentic Unity 7 Ambiance charcoal bar
        bg_layer_
            = std::make_unique<nux::ColorLayer>(nux::RGBA(0.22f, 0.21f, 0.20f, opacity_), true);
    }
}

void PanelView::ForceUpdateBackground()
{
    is_dirty_ = true;
    UpdateBackground();
}

void PanelView::Draw(nux::GraphicsEngine &GfxContext, bool /*force_draw*/)
{
    nux::Geometry const &geo = GetGeometry();
    if (geo.width <= 0 || geo.height <= 0) {
        return;
    }

    int const bar_h = std::min(geo.height, kDefaultPanelHeight);
    nux::Geometry const bar_geo(geo.x, geo.y, geo.width, bar_h);

    UpdateBackground();
    GfxContext.PushClippingRectangle(geo);

    if (overlay_is_open_) {
        // Translucent aubergine vertical gradient when Dash/overlay is active
        float const ov_alpha = std::min(opacity_, 0.85f);
        GfxContext.QRP_ColorGradientV(bar_geo.x, bar_geo.y, bar_geo.width, bar_geo.height,
                                      nux::RGBA(0.20f, 0.08f, 0.16f, ov_alpha),
                                      nux::RGBA(0.11f, 0.04f, 0.09f, ov_alpha));

        if (bg_darken_layer_) {
            bg_darken_layer_->SetGeometry(bar_geo);
            bg_darken_layer_->Renderlayer(GfxContext);
        }

        if (bg_refine_tex_) {
            int const refine_x = bar_geo.x + (stored_dash_width_ - kRefineGradientMidpoint);
            GfxContext.QRP_1Tex(refine_x, bar_geo.y, bg_refine_tex_->GetWidth(),
                                std::min(bar_h, bg_refine_tex_->GetHeight()),
                                bg_refine_tex_.get());

            if (bg_refine_single_column_tex_) {
                int const fill_x = refine_x + bg_refine_tex_->GetWidth();
                GfxContext.QRP_1Tex(fill_x, bar_geo.y, bar_geo.width, bar_h,
                                    bg_refine_single_column_tex_.get());
            }
        }

        if (panel_sheen_) {
            GfxContext.QRP_1Tex(bar_geo.x, bar_geo.y, bar_geo.width, bar_h, panel_sheen_.get(),
                                nux::RGBA(1.0f, 1.0f, 1.0f, 0.35f));
        }
    } else {
        // Authentic Unity 7 Ambiance metallic vertical gradient (#59574F -> #3C3B37)
        GfxContext.QRP_ColorGradientV(bar_geo.x, bar_geo.y, bar_geo.width, bar_h,
                                      nux::RGBA(0.35f, 0.34f, 0.31f, opacity_),
                                      nux::RGBA(0.235f, 0.231f, 0.216f, opacity_));
    }

    // Subtle top highlight + crisp 1px dark bottom border
    GfxContext.QRP_Color(bar_geo.x, bar_geo.y, bar_geo.width, 1,
                         nux::RGBA(1.0f, 1.0f, 1.0f, 0.12f));
    GfxContext.QRP_Color(bar_geo.x, bar_geo.y + bar_h - 1, bar_geo.width, 1,
                         nux::RGBA(0.0f, 0.0f, 0.0f, 0.55f));

    // Authentic drop shadow below the 24px bar
    if (panel_shadow_ && geo.height > bar_h) {
        int const shadow_h = std::min(geo.height - bar_h, panel_shadow_->GetHeight());
        GfxContext.QRP_1Tex(geo.x, geo.y + bar_h, geo.width, shadow_h, panel_shadow_.get(),
                            nux::RGBA(1.0f, 1.0f, 1.0f, 0.85f));
    }

    GfxContext.PopClippingRectangle();
}

void PanelView::DrawContent(nux::GraphicsEngine &GfxContext, bool force_draw)
{
    nux::Geometry const &geo = GetGeometry();
    if (geo.width <= 0 || geo.height <= 0) {
        return;
    }

    int const bar_h = std::min(geo.height, kDefaultPanelHeight);

    GfxContext.PushClippingRectangle(nux::Geometry(geo.x, geo.y, geo.width, bar_h));

    // Official Unity 7 [Close][Minimize][Maximize/Restore] buttons on the left
    window_buttons_.DrawButtons(GfxContext, geo.x, geo.y, bar_h);

    if (GfxContext.IsFontLoaded()) {
        float const text_y = static_cast<float>(geo.y)
                             + (static_cast<float>(bar_h) - GfxContext.GetFontHeight()) * 0.5f;
        // Warm Ambiance off-white (#DFDBD2) with classic 1px dark drop shadow
        nux::RGBA const text_shadow(0.0f, 0.0f, 0.0f, 0.65f);
        nux::RGBA const text_color(0.875f, 0.859f, 0.824f, 1.0f);

        float const title_x
            = window_buttons_.IsVisible()
                  ? static_cast<float>(geo.x + window_buttons_.GetContentWidth() + 6)
                  : static_cast<float>(geo.x + 12);
        GfxContext.DrawText(active_title_, title_x, text_y + 1.0f, text_shadow);
        GfxContext.DrawText(active_title_, title_x, text_y, text_color);

        std::string const clock_str = CurrentClockString();
        float const clock_w         = GfxContext.MeasureTextWidth(clock_str);
        float const clock_x         = static_cast<float>(geo.x + geo.width) - clock_w - 14.0f;

        GfxContext.DrawText(clock_str, clock_x, text_y + 1.0f, text_shadow);
        GfxContext.DrawText(clock_str, clock_x, text_y, text_color);

        // Subtle Unity status indicator dots to the left of the clock
        int dot_x       = static_cast<int>(clock_x) - 20;
        int const dot_y = geo.y + (bar_h - 6) / 2;
        for (int i = 0; i < 3; ++i) {
            GfxContext.QRP_RoundedRect(dot_x, dot_y + 1, 6, 6, 3.0f,
                                       nux::RGBA(0.0f, 0.0f, 0.0f, 0.45f));
            GfxContext.QRP_RoundedRect(dot_x, dot_y, 6, 6, 3.0f,
                                       nux::RGBA(0.875f, 0.859f, 0.824f, 0.80f));
            dot_x -= 14;
        }
    }

    nux::View::DrawContent(GfxContext, force_draw);
    GfxContext.PopClippingRectangle();
}

} // namespace unity::panel
