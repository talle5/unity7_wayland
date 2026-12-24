/*
 * Copyright (C) 2010 Canonical Ltd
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
 */

#ifndef PANEL_VIEW_H
#define PANEL_VIEW_H

#include "Nux/PaintLayer.h"
#include "Nux/View.h"
#include "NuxCore/ModernSignals.h"
#include "NuxGraphics/TextureManager.h"
#include "unity-shared/MockableBaseWindow.h"
#include "unity-shared/WindowButtons.h"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace unity::panel
{

class PanelView : public nux::View
{
    public:
    PanelView(MockableBaseWindow *parent) : parent_(parent)
    {
        // Authentic Unity 7 Ambiance top-panel charcoal
        bg_layer_
            = std::make_unique<nux::ColorLayer>(nux::RGBA(0.22f, 0.21f, 0.20f, opacity_), true);
        bg_darken_layer_
            = std::make_unique<nux::ColorLayer>(nux::RGBA(0.08f, 0.06f, 0.09f, 0.45f), false);

        SetMinimumHeight(kDefaultPanelHeight);

        window_buttons_.close_clicked.connect([this]() { close_clicked.emit(); });
        window_buttons_.minimize_clicked.connect([this]() { minimize_clicked.emit(); });
        window_buttons_.maximize_toggle_clicked.connect(
            [this]() { maximize_toggle_clicked.emit(); });
        UpdateWindowButtonsState();
    }

    ~PanelView() = default;

    void LoadTextures(std::string const &resources_dir)
    {
        auto &tm                     = nux::TextureManager::Instance();
        panel_sheen_                 = tm.Load(resources_dir + "/dash_sheen.png");
        panel_shadow_                = tm.Load(resources_dir + "/panel_shadow.png");
        bg_refine_tex_               = tm.Load(resources_dir + "/refine_gradient_panel.png");
        bg_refine_single_column_tex_ = tm.Load(resources_dir + "/refine_gradient_panel_single_column.png");
        window_buttons_.LoadTextures(resources_dir);

        std::cout << "[Unity-PanelView] Textures loaded: "
                  << "dash_sheen=" << (panel_sheen_ ? "OK" : "FALHA")
                  << ", panel_shadow=" << (panel_shadow_ ? "OK" : "FALHA")
                  << ", refine_gradient_panel=" << (bg_refine_tex_ ? "OK" : "FALHA")
                  << ", refine_gradient_panel_single_column="
                  << (bg_refine_single_column_tex_ ? "OK" : "FALHA") << std::endl;
    }

    void ReleaseTextures()
    {
        window_buttons_.ReleaseTextures();
        panel_sheen_                 = nux::kInvalidTextureId;
        panel_shadow_                = nux::kInvalidTextureId;
        bg_refine_tex_               = nux::kInvalidTextureId;
        bg_refine_single_column_tex_ = nux::kInvalidTextureId;
    }

    void SetMonitor(int monitor) { monitor_ = monitor; }

    int GetMonitor() const { return monitor_; }

    bool IsActive() const { return is_active_; }

    void SetActive(bool active) { is_active_ = active; }

    bool InOverlayMode() const { return overlay_is_open_; }

    void EnableOverlayMode(bool overlay_mode)
    {
        if (overlay_is_open_ == overlay_mode) {
            return;
        }

        overlay_is_open_ = overlay_mode;
        UpdateWindowButtonsState();
        ForceUpdateBackground();
        overlay_mode_changed.emit(overlay_is_open_);
    }

    void SetOverlayOpen(bool open, int dash_width)
    {
        stored_dash_width_ = dash_width;
        EnableOverlayMode(open);
    }

    void SetOpacity(float opacity)
    {
        float const clamped = std::clamp(opacity, 0.0001f, 1.0f);
        if (opacity_ == clamped) {
            return;
        }

        opacity_ = clamped;
        ForceUpdateBackground();
    }

    float GetOpacity() const { return opacity_; }

    bool IsTransparent() const { return opacity_ < 1.0f || InOverlayMode(); }

    void SetOpacityMaximizedToggle(bool enabled)
    {
        if (opacity_maximized_toggle_ == enabled) {
            return;
        }

        opacity_maximized_toggle_ = enabled;
        ForceUpdateBackground();
    }

    int GetStoredDashWidth() const { return stored_dash_width_; }

    void SetActiveTitle(std::string const &title)
    { active_title_ = title.empty() ? "Unity Desktop" : title; }

    std::string const &GetActiveTitle() const { return active_title_; }

    void SetActiveWindowState(uint64_t window_id, std::string const &title,
                                         bool maximized)
    {
        active_window_id_        = window_id;
        active_window_maximized_ = maximized;
        active_title_            = title.empty() ? "Unity Desktop" : title;
        UpdateWindowButtonsState();
    }

    uint64_t GetActiveWindowId() const { return active_window_id_; }

    bool IsActiveWindowMaximized() const { return active_window_maximized_; }

    bool HandleMouseMove(float x, float y)
    {
        if (y >= static_cast<float>(kDefaultPanelHeight)) {
            return window_buttons_.HandleMouseLeave();
        }
        return window_buttons_.HandleMouseMove(x, y);
    }

    bool HandleMouseLeave() { return window_buttons_.HandleMouseLeave(); }

    bool HandleMouseButton(float x, float y, bool pressed, uint32_t time_ms)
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

    std::string GetName() const { return "UnityPanel"; }

    void Resize(int width, int height)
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

    nux::Signal<void(bool)> overlay_mode_changed;
    nux::Signal<void()> close_clicked;
    nux::Signal<void()> minimize_clicked;
    nux::Signal<void()> maximize_toggle_clicked;

    protected:
    void Draw(nux::GraphicsEngine &GfxContext, bool /*force_draw*/) override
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

            if (auto const *ref = nux::TextureManager::Instance().Get(bg_refine_tex_)) {
                int const refine_x = bar_geo.x + (stored_dash_width_ - kRefineGradientMidpoint);
                GfxContext.QRP_1Tex(refine_x, bar_geo.y, ref->width,
                                    std::min(bar_h, static_cast<int>(ref->height)),
                                    bg_refine_tex_);

                if (bg_refine_single_column_tex_) {
                    int const fill_x = refine_x + ref->width;
                    GfxContext.QRP_1Tex(fill_x, bar_geo.y, bar_geo.width, bar_h,
                                        bg_refine_single_column_tex_);
                }
            }

            if (panel_sheen_) {
                GfxContext.QRP_1Tex(bar_geo.x, bar_geo.y, bar_geo.width, bar_h, panel_sheen_,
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
        if (auto const *sh = nux::TextureManager::Instance().Get(panel_shadow_);
            sh && geo.height > bar_h) {
            int const shadow_h = std::min(geo.height - bar_h, static_cast<int>(sh->height));
            GfxContext.QRP_1Tex(geo.x, geo.y + bar_h, geo.width, shadow_h, panel_shadow_,
                                nux::RGBA(1.0f, 1.0f, 1.0f, 0.85f));
        }

        GfxContext.PopClippingRectangle();
    }

    void DrawContent(nux::GraphicsEngine &GfxContext, bool force_draw) override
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

            std::string const clock_str = []() {
                std::time_t const now = std::time(nullptr);
                std::tm tm_buf{};
                localtime_r(&now, &tm_buf);
                char buf[16]{};
                std::strftime(buf, sizeof(buf), "%H:%M", &tm_buf);
                return std::string(buf);
            }();
            float const clock_w = GfxContext.MeasureTextWidth(clock_str);
            float const clock_x = static_cast<float>(geo.x + geo.width) - clock_w - 14.0f;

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

    private:
    void UpdateWindowButtonsState()
    {
        window_buttons_.SetOverlayMode(overlay_is_open_);
        window_buttons_.SetMaximized(active_window_maximized_);
        window_buttons_.SetVisible(overlay_is_open_ || active_window_id_ != 0);
    }

    void UpdateBackground()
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
            bg_layer_ = std::make_unique<nux::ColorLayer>(nux::RGBA(0.22f, 0.21f, 0.20f, opacity_),
                                                          true);
        }
    }

    void ForceUpdateBackground()
    {
        is_dirty_ = true;
        UpdateBackground();
    }

    MockableBaseWindow *parent_ = nullptr;

    unity::WindowButtons window_buttons_;

    std::unique_ptr<nux::ColorLayer> bg_layer_;
    std::unique_ptr<nux::ColorLayer> bg_darken_layer_;

    nux::TextureId panel_sheen_                 = nux::kInvalidTextureId;
    nux::TextureId panel_shadow_                = nux::kInvalidTextureId;
    nux::TextureId bg_refine_tex_               = nux::kInvalidTextureId;
    nux::TextureId bg_refine_single_column_tex_ = nux::kInvalidTextureId;

    bool is_dirty_                   = true;
    bool is_active_                  = true;
    bool opacity_maximized_toggle_   = false;
    bool overlay_is_open_            = false;
    float opacity_                   = 0.94f;
    int monitor_                     = 0;
    int stored_dash_width_           = 0;
    uint64_t active_window_id_       = 0;
    bool active_window_maximized_    = false;
    uint32_t last_titlebar_click_ms_ = 0;
    std::string active_title_        = "Unity Desktop";
    int kDefaultPanelHeight          = 24;
    int kRefineGradientMidpoint      = 959;
};

} // namespace unity::panel

#endif // PANEL_VIEW_H
