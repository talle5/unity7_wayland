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
#include "NuxGraphics/IOpenGLTexture.h"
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
    explicit PanelView(MockableBaseWindow *parent = nullptr);
    ~PanelView() override;

    [[nodiscard]] MockableBaseWindow *GetParent() const { return parent_; }

    void SetMonitor(int monitor);
    [[nodiscard]] int GetMonitor() const;

    [[nodiscard]] bool IsActive() const;
    void SetActive(bool active);

    [[nodiscard]] bool InOverlayMode() const;
    void EnableOverlayMode(bool overlay_mode);
    void SetOverlayOpen(bool open, int dash_width = 0);

    void SetOpacity(float opacity);
    [[nodiscard]] float GetOpacity() const;
    [[nodiscard]] bool IsTransparent() const;
    void SetOpacityMaximizedToggle(bool enabled);

    [[nodiscard]] int GetStoredDashWidth() const;

    void SetActiveTitle(std::string const &title);
    [[nodiscard]] std::string const &GetActiveTitle() const;

    void SetActiveWindowState(uint64_t window_id, std::string const &title, bool maximized);
    [[nodiscard]] uint64_t GetActiveWindowId() const;
    [[nodiscard]] bool IsActiveWindowMaximized() const;

    bool HandleMouseMove(float x, float y);
    bool HandleMouseLeave();
    bool HandleMouseButton(float x, float y, bool pressed, uint32_t time_ms);

    void LoadTextures(std::string const &resources_dir);
    void ReleaseTextures();

    void Resize(int width, int height);

    [[nodiscard]] std::string GetName() const;

    nux::Signal<void(bool)> overlay_mode_changed;
    nux::Signal<void()> close_clicked;
    nux::Signal<void()> minimize_clicked;
    nux::Signal<void()> maximize_toggle_clicked;

    protected:
    void Draw(nux::GraphicsEngine &GfxContext, bool force_draw) override;
    void DrawContent(nux::GraphicsEngine &GfxContext, bool force_draw) override;

    private:
    void UpdateBackground();
    void ForceUpdateBackground();
    void UpdateWindowButtonsState();

    MockableBaseWindow *parent_ = nullptr;

    unity::WindowButtons window_buttons_;

    std::unique_ptr<nux::ColorLayer> bg_layer_;
    std::unique_ptr<nux::ColorLayer> bg_darken_layer_;

    std::shared_ptr<nux::IOpenGLTexture2D> panel_sheen_;
    std::shared_ptr<nux::IOpenGLTexture2D> panel_shadow_;
    std::shared_ptr<nux::IOpenGLTexture2D> bg_refine_tex_;
    std::shared_ptr<nux::IOpenGLTexture2D> bg_refine_single_column_tex_;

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
};

} // namespace unity::panel

#endif // PANEL_VIEW_H
