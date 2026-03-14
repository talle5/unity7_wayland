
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

#include <gdk/gdkx.h>

#include "PanelIndicatorsView.h"
#include "PanelMenuView.h"
#include "PanelTray.h"
#include "launcher/EdgeBarrierController.h"
#include "unity-shared/BackgroundEffectHelper.h"
#include "unity-shared/Introspectable.h"
#include "unity-shared/MenuManager.h"
#include "unity-shared/MockableBaseWindow.h"
#include "unity-shared/UBusWrapper.h"


namespace unity::panel
{

class PanelView : public unity::debug::Introspectable,
                  public ui::EdgeBarrierSubscriber,
                  public Gtk::Box
{
    public:
    PanelView(MockableBaseWindow *parent, menu::Manager::Ptr const &);
    ~PanelView();

    [[nodiscard]] MockableBaseWindow *GetParent() const { return parent_; };

    void SetMonitor(int monitor);
    [[nodiscard]] int GetMonitor() const;

    [[nodiscard]] bool IsActive() const;
    [[nodiscard]] bool InOverlayMode() const;

    void SetOpacity(float opacity);
    void SetOpacityMaximizedToggle(bool enabled);

    [[nodiscard]] unsigned long GetTrayXid() const;
    [[nodiscard]] int GetStoredDashWidth() const;

    [[nodiscard]] bool IsMouseInsideIndicator(nux::Point2D<float> const &mouse_position) const;

    ui::EdgeBarrierSubscriber::Result
    HandleBarrierEvent(ui::PointerBarrierWrapper::Ptr const &owner,
                       ui::BarrierEvent::Ptr event) override;

    protected:
    void PreLayoutManagement();

    // Introspectable methods
    [[nodiscard]] std::string GetName() const;
    void AddProperties(debug::IntrospectionData &);

    void OnObjectAdded(indicator::Indicator::Ptr const &proxy);
    void OnObjectRemoved(indicator::Indicator::Ptr const &proxy);
    void OnIndicatorViewUpdated();

    private:
    [[nodiscard]] std::string GetPanelName() const;
    void OnBackgroundUpdate(nux::RGBA const &);
    void OnOverlayShown(GVariant *data);
    void OnOverlayHidden(GVariant *data);
    void OnSpreadInitiate();
    void OnSpreadTerminate();
    void OnLowGfxChanged();
    void OnMenuPointerMoved(int x, int y, double speed);
    void OnActiveEntryEvent(XEvent const &);
    void EnableOverlayMode(bool);
    void LoadTextures();

    bool ActivateFirstSensitive();
    bool ActivateEntry(std::string const &entry_id);
    void Resize();
    bool IsTransparent();
    void UpdateBackground();
    void ForceUpdateBackground();
    void SyncGeometries();
    void AddPanelView(PanelIndicatorsView *child, unsigned int stretchFactor);

    MockableBaseWindow *parent_;
    menu::Manager::Ptr menus_;
    indicator::Indicators::Ptr remote_;
    XOrientation orientation_;

    // No ownership is taken for these views, that is done by the AddChild method.
    PanelMenuView *menu_view_;
    PanelTray *tray_;
    PanelIndicatorsView *indicators_;
    PaintLayerPtr bg_layer_;
    PaintLayerPtr bg_darken_layer_;
    std::shared_ptr<BaseTexture> panel_sheen_;

    std::shared_ptr<BaseTexture> bg_refine_tex_;
    std::unique_ptr<nux::AbstractPaintLayer> bg_refine_layer_;
    std::shared_ptr<BaseTexture> bg_refine_single_column_tex_;
    std::unique_ptr<nux::AbstractPaintLayer> bg_refine_single_column_layer_;

    bool is_dirty_;
    bool opacity_maximized_toggle_;
    bool needs_geo_sync_;
    bool overlay_is_open_;
    float opacity_;
    int monitor_;
    int stored_dash_width_;
    std::string active_overlay_;

    connection::Manager on_indicator_updated_connections_;
    connection::Manager maximized_opacity_toggle_connections_;
    BackgroundEffectHelper bg_effect_helper_;
    std::shared_ptr<nux::IOpenGLBaseTexture> bg_blur_texture_;
    UBusManager ubus_manager_;
};

} // namespace unity::panel


#endif // PANEL_VIEW_H
