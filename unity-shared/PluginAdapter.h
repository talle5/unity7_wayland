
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
 * Authored by: Jason Smith <jason.smith@canonical.com>
 */

#ifndef UNITYSHARED_PLUGINADAPTER_H
#define UNITYSHARED_PLUGINADAPTER_H

/* Compiz */
#include <core/atoms.h>
#include <core/core.h>
#include <scale/scale.h>

#include "../NuxCore/ModernSignals.h"

#include "XWindowManager.h"

namespace unity
{

class MultiActionList
{
    public:
    MultiActionList() : primary_action_(nullptr) {}

    void Initiate(std::string const &name,
                  CompOption::Vector const &extra_args = CompOption::Vector(),
                  int state                            = 0) const;
    void InitiateAll(CompOption::Vector const &extra_args = CompOption::Vector(),
                     int state                            = 0) const;
    void TerminateAll(CompOption::Vector const &extra_args = CompOption::Vector()) const;

    void AddNewAction(std::string const &name, CompAction *, bool primary);
    void RemoveAction(std::string const &name);
    [[nodiscard]] bool HasPrimary() const;

    private:
    [[nodiscard]] CompAction *GetAction(std::string const &name) const;

    CompAction *primary_action_;
    std::unordered_map<std::string, CompAction *> actions_;
};

class PluginAdapter, public XWindowManager
{
    public:
    // You shouldn't get the PluginAdapter if you really want a WindowManager.
    // The PluginAdapter::Default should really only be called from within unityshell plugin.
    static PluginAdapter &Default();
    static PluginAdapter &Initialize(CompScreen * screen);

    nux::Property<bool> bias_active_to_viewport;

    ~PluginAdapter();

    void SetScaleAction(MultiActionList & scale);
    void SetExpoAction(MultiActionList & expo);

    void SetShowHandlesAction(CompAction * action) { _grab_show_action = action; }
    void SetHideHandlesAction(CompAction * action) { _grab_hide_action = action; }
    void SetToggleHandlesAction(CompAction * action) { _grab_toggle_action = action; }

    void OnWindowClosed(CompWindow *);
    void OnScreenGrabbed();
    void OnScreenUngrabbed();

    void OnShowDesktop();
    void OnLeaveDesktop();
    void UpdateShowDesktopState();

    void TerminateScale();
    bool IsScaleActive() const;
    bool IsScaleActiveForGroup() const;

    void InitiateExpo();
    void TerminateExpo();
    bool IsExpoActive() const;

    bool IsWallActive() const;

    bool IsAnyWindowMoving() const override;

    void ShowGrabHandles(CompWindow * window, bool use_timer);
    void HideGrabHandles(CompWindow * window);
    void ToggleGrabHandles(CompWindow * window);

    void Notify(CompWindow * window, CompWindowNotify notify);
    void NotifyMoved(CompWindow * window, int x, int y);
    void NotifyResized(CompWindow * window, int x, int y, int w, int h);
    void NotifyStateChange(CompWindow * window, unsigned int state, unsigned int last_state);
    void NotifyCompizEvent(const char *plugin, const char *event, CompOption::Vector &option);

    unsigned long GetActiveWindow() const;
    std::vector<unsigned long> GetWindowsInStackingOrder() const override;

    int MonitorGeometryIn(nux::Geometry const &geo) const override;
    bool IsTopWindowFullscreenOnMonitorWithMouse() const override;

    // WindowManager implementation
    bool IsWindowMaximized(unsigned long window_id) const;
    bool IsWindowVerticallyMaximized(unsigned long window_id) const;
    bool IsWindowHorizontallyMaximized(unsigned long window_id) const;
    bool IsWindowFullscreen(unsigned long window_id) const;
    bool IsWindowDecorated(unsigned long window_id) const;
    bool IsWindowOnCurrentDesktop(unsigned long window_id) const;
    bool IsWindowObscured(unsigned long window_id) const;
    bool IsWindowMapped(unsigned long window_id) const;
    bool IsWindowVisible(unsigned long window_id) const;
    bool IsWindowOnTop(unsigned long window_id) const;
    bool IsWindowShaded(unsigned long window_id) const;
    bool IsWindowClosable(unsigned long window_id) const;
    bool IsWindowMinimized(unsigned long window_id) const;
    bool IsWindowMinimizable(unsigned long window_id) const;
    bool IsWindowMaximizable(unsigned long window_id) const;
    bool HasWindowDecorations(unsigned long window_id) const;

    void ShowActionMenu(unsigned long, unsigned long, unsigned button,
                        nux::Point2D<float> const &);
    void Maximize(unsigned long window_id);
    void VerticallyMaximize(unsigned long window_id);
    void HorizontallyMaximize(unsigned long window_id);
    void Restore(unsigned long window_id);
    void RestoreAt(unsigned long window_id, int x, int y);
    void Minimize(unsigned long window_id);
    void UnMinimize(unsigned long window_id);
    void Shade(unsigned long window_id);
    void UnShade(unsigned long window_id);
    void Close(unsigned long window_id);
    void Activate(unsigned long window_id);
    void Raise(unsigned long window_id);
    void Lower(unsigned long window_id);
    void RestackBelow(unsigned long window_id, unsigned long sibiling_id) override;

    void ShowDesktop();
    bool InShowDesktop() const;

    void SetWindowIconGeometry(unsigned long window, nux::Geometry const &geo);

    void FocusWindowGroup(std::vector<unsigned long> const &windows, FocusVisibility,
                          int monitor = -1, bool only_top_win = true);
    bool ScaleWindowGroup(std::vector<unsigned long> const &windows, int state, bool force);

    bool IsScreenGrabbed() const;
    bool IsViewPortSwitchStarted() const;

    unsigned long GetWindowActiveNumber(unsigned long window_id) const;

    bool MaximizeIfBigEnough(CompWindow * window) const;

    int GetWindowMonitor(unsigned long window_id) const;
    nux::Geometry GetWindowGeometry(unsigned long window_id) const;
    nux::Geometry GetWindowSavedGeometry(unsigned long window_id) const;
    nux::Geometry GetScreenGeometry() const;
    nux::Geometry GetWorkAreaGeometry(unsigned long window_id = 0) const;
    nux::Size GetWindowDecorationSize(unsigned long window_id, Edge) const;

    void CheckWindowIntersections(nux::Geometry const &region, bool &active, bool &any);

    int WorkspaceCount() const;

    void SetCurrentViewport(nux::Point2D<float> const &) override;
    nux::Point2D<float> GetCurrentViewport() const override;
    void SetViewportSize(int horizontal, int vertical) override;
    int GetViewportHSize() const override;
    int GetViewportVSize() const override;

    void SetCoverageAreaBeforeAutomaximize(float area);

    bool SaveInputFocus();
    bool RestoreInputFocus();

    void MoveResizeWindow(unsigned long window_id, nux::Geometry geometry);

    unsigned long GetTopWindowAbove(unsigned long xid) const;

    unsigned long GetCachedCursor(unsigned int) const;

    static bool IsNuxWindow(CompWindow * value);

    protected:
    PluginAdapter(CompScreen * screen);
    void AddProperties(debug::IntrospectionData &);

    private:
    std::string MatchStringForXids(std::vector<unsigned long> const &windows);
    void InitiateScale(std::string const &match, int state = 0);

    bool CheckWindowIntersection(nux::Geometry const &region, CompWindow *window) const;

    unsigned long GetTopMostWindowInMonitor(int monitor) const;
    unsigned long GetTopMostValidWindowInViewport() const;
    bool IsCurrentViewportEmpty() const;

    CompScreen *m_Screen;
    ScaleScreen *_scale_screen;
    MultiActionList m_ExpoActionList;
    MultiActionList m_ScaleActionList;

    float _coverage_area_before_automaximize;
    bool _spread_state;
    bool _spread_requested_state;
    bool _spread_windows_state;
    bool _expo_state;
    bool _vp_switch_started;
    bool _in_show_desktop;

    CompAction *_grab_show_action;
    CompAction *_grab_hide_action;
    CompAction *_grab_toggle_action;
    CompWindow *_last_focused_window;
};

}

#endif
