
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
 *              Marco Trevisan <3v1n0@ubuntu.com>
 */

#ifndef PANEL_MENU_VIEW_H
#define PANEL_MENU_VIEW_H

#include "../NuxCore/Animation.h"

#include "PanelIndicatorsView.h"
#include "PanelTitlebarGrabAreaView.h"
#include "unity-shared/ApplicationManager.h"
#include "unity-shared/MenuManager.h"
#include "unity-shared/StaticCairoText.h"
#include "unity-shared/UBusWrapper.h"
#include "unity-shared/WindowButtons.h"

namespace unity::panel
{

class PanelMenuView : public PanelIndicatorsView
{
    public:
    PanelMenuView(menu::Manager::Ptr const &);
    ~PanelMenuView() override;

    nux::Property<unsigned long> active_window;
    nux::Property<unsigned long> maximized_window;
    nux::Property<bool> focused;

    void SetMousePosition(int x, int y);
    void SetMonitor(int monitor) override;

    [[nodiscard]] unsigned long GetTopWindow() const;
    [[nodiscard]] bool GetControlsActive() const;
    [[nodiscard]] bool HasMenus() const;
    [[nodiscard]] bool HasKeyActivableMenus() const;

    void NotifyAllMenusClosed();

    virtual void AddIndicator(indicator::Indicator::Ptr const &indicator);

    void OverlayShown() override;
    void OverlayHidden() override;

    protected:
    [[nodiscard]] std::string GetName() const;
    void AddProperties(debug::IntrospectionData &);

    void Draw(nux::GraphicsEngine &GfxContext, bool force_draw) override;
    void DrawContent(nux::GraphicsEngine &GfxContext, bool force_draw) override;
    void PreLayoutManagement() override;
    nux::Area *FindAreaUnderMouse(const nux::Point2D<float> &mouse_position,
                                  nux::NuxEventType event_type) override;
    virtual void OnEntryAdded(indicator::Entry::Ptr const &entry);
    [[nodiscard]] virtual std::string GetActiveViewName(bool use_appname = false) const;
    [[nodiscard]] virtual std::string GetMaximizedViewName(bool use_appname = false) const;

    private:
    friend class TestPanelMenuView;

    void SetupPanelMenuViewSignals();
    void SetupWindowButtons();
    void SetupLayout();
    void SetupTitlebarGrabArea();
    void SetupWindowManagerSignals();
    void SetupUBusManagerInterests();

    void OnActiveChanged(PanelIndicatorEntryView *view, bool is_active);
    void OnEntryViewAdded(PanelIndicatorEntryView *view);
    void OnApplicationStarted(std::shared_ptr<Application> const &);
    void OnApplicationClosed(std::shared_ptr<Application> const &);
    void OnWindowOpened(std::shared_ptr<ApplicationWindow> const &);
    void OnWindowClosed(std::shared_ptr<ApplicationWindow> const &);
    void OnActiveWindowChanged(std::shared_ptr<ApplicationWindow> const &);
    void OnActiveAppChanged(std::shared_ptr<Application> const &);
    void OnStyleChanged();
    void OnLIMChanged(bool);
    void OnAlwaysShowMenusChanged(bool);

    void OnSpreadInitiate();
    void OnSpreadTerminate();
    void OnWindowMinimized(unsigned long xid);
    void OnWindowUnminimized(unsigned long xid);
    void OnWindowUnmapped(unsigned long xid);
    void OnWindowMapped(unsigned long xid);
    void OnWindowMaximized(unsigned long xid);
    void OnWindowRestored(unsigned long xid);
    void OnWindowUnFullscreen(unsigned long xid);
    void OnWindowMoved(unsigned long xid);
    void OnShowDesktopChanged();

    void OnMaximizedActivate(int x, int y);
    void OnMaximizedDoubleClicked(int x, int y);
    void OnMaximizedMiddleClicked(int x, int y);
    void OnMaximizedRightClicked(int x, int y);
    void OnMaximizedGrabStart(int x, int y);
    void OnMaximizedGrabMove(int x, int y);
    void OnMaximizedGrabEnd(int x, int y);
    void MaximizedWindowWMAction(int x, int y, unsigned button);

    void FullRedraw();
    [[nodiscard]] std::string GetCurrentTitle() const;
    bool Refresh(bool force = false);
    void RefreshAndRedraw();

    void UpdateTitleTexture(nux::Rect const &, std::string const &label);
    void UpdateLastGeometry(nux::Rect const &geo);
    void UpdateTitleGradientTexture();
    void UpdateMaximizedWindow();

    void OnPanelViewMouseEnter(int x, int y, unsigned long mouse_button_state,
                               unsigned long special_keys_state);
    void OnPanelViewMouseLeave(int x, int y, unsigned long mouse_button_state,
                               unsigned long special_keys_state);

    void OnSwitcherShown(GVariant *data);
    void OnLauncherKeyNavStarted(GVariant *data);
    void OnLauncherKeyNavEnded(GVariant *data);
    void OnLauncherSelectionChanged(GVariant *data);

    void UpdateTargetWindowItems();
    void UpdateShowNow(bool ignore);
    bool CheckMouseInside();

    bool UpdateActiveWindowPosition();
    bool UpdateShowNowWithDelay();
    bool OnNewAppShow();
    bool OnNewAppHide();

    [[nodiscard]] bool IsValidWindow(unsigned long xid) const;
    [[nodiscard]] bool IsWindowUnderOurControl(unsigned long xid) const;

    [[nodiscard]] bool ShouldDrawMenus() const;
    [[nodiscard]] bool ShouldDrawButtons() const;
    [[nodiscard]] bool ShouldDrawFadingTitle() const;
    [[nodiscard]] bool HasVisibleMenus() const;

    [[nodiscard]] double GetTitleOpacity() const;

    void StartFadeIn(int duration = -1);
    void StartFadeOut(int duration = -1);
    void OnFadeAnimatorUpdated(double opacity);

    void ActivateIntegratedMenus(nux::Point2D<float> const &);

    menu::Manager::Ptr menu_manager_;

    nux::TextureLayer *title_layer_;
    std::shared_ptr<WindowButtons> window_buttons_;
    std::shared_ptr<PanelTitlebarGrabArea> titlebar_grab_area_;
    std::shared_ptr<nux::IOpenGLBaseTexture> title_texture_;
    std::shared_ptr<nux::IOpenGLBaseTexture> gradient_texture_;

    bool is_inside_;
    bool is_grabbed_;
    bool is_maximized_;
    bool is_desktop_focused_;

    PanelIndicatorEntryView *last_active_view_;
    std::deque<unsigned long> maximized_wins_;
    std::shared_ptr<Application> new_application_;
    std::list<std::shared_ptr<Application> > new_apps_;
    std::string panel_title_;
    nux::Rect last_geo_;
    nux::Rect title_geo_;

    bool switcher_showing_;
    bool spread_showing_;
    bool launcher_keynav_;
    bool show_now_activated_;
    bool we_control_active_;
    bool new_app_menu_shown_;
    bool ignore_menu_visibility_;
    bool integrated_menus_;
    bool always_show_menus_;

    nux::Rect monitor_geo_;
    const std::string desktop_name_;

    connection::Wrapper app_name_changed_conn_;
    connection::Wrapper win_name_changed_conn_;

    UBusManager ubus_manager_;
    unity::launcher::ActionArg::SourceManager sources_;

    nux::animation::AnimateValue<double> opacity_animator_;
};

} // namespace unity::panel

#endif
