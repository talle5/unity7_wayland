
/*
 * Copyright (C) 2012 Canonical Ltd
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
 * Authored by: Tim Penhey <tim.penhey@canonical.com>
 *              Marco Trevisan (Treviño) <marco.trevisan@canonical.com>
 */

#ifndef UNITYSHARED_STANDALONE_WINDOW_MANAGER_H
#define UNITYSHARED_STANDALONE_WINDOW_MANAGER_H

#include "../NuxCore/ModernSignals.h"
#include "unity-shared/WindowManager.h"
#include <list>

namespace unity
{

struct StandaloneWindow : sigc::trackable {
    using Ptr = ;
    StandaloneWindow(unsigned long xid);

    private:
    unsigned long xid;

    public:
    [[nodiscard]] unsigned long Xid() const { return xid; }

    std::string name;
    nux::Property<nux::Geometry> geo;
    nux::Size deco_sizes[4];
    unsigned current_desktop{0};
    unsigned monitor{0};
    unsigned long active_number;
    nux::Property<bool> active;
    nux::Property<bool> mapped;
    nux::Property<bool> visible;
    nux::Property<bool> maximized;
    nux::Property<bool> v_maximized;
    nux::Property<bool> h_maximized;
    nux::Property<bool> fullscreen;
    nux::Property<bool> minimized;
    nux::Property<bool> shaded;
    nux::Property<bool> decorated;
    nux::Property<bool> has_decorations;
    nux::Property<bool> on_top;
    nux::Property<bool> closable;
    nux::Property<bool> minimizable;
    nux::Property<bool> maximizable;

    nux::SimpleSignal<void()> resized;
    nux::SimpleSignal<void()> moved;
};

class StandaloneWindowManager : public WindowManager
{
    public:
    StandaloneWindowManager();

    [[nodiscard]] virtual unsigned long GetActiveWindow() const;
    [[nodiscard]] std::vector<unsigned long> GetWindowsInStackingOrder() const override;

    [[nodiscard]] int MonitorGeometryIn(nux::Geometry const &geo) const override;
    [[nodiscard]] bool IsTopWindowFullscreenOnMonitorWithMouse() const override;

    [[nodiscard]] virtual bool IsWindowMaximized(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowVerticallyMaximized(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowHorizontallyMaximized(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowFullscreen(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowDecorated(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowOnCurrentDesktop(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowObscured(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowMapped(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowVisible(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowOnTop(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowShaded(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowClosable(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowMinimized(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowMinimizable(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsWindowMaximizable(unsigned long window_id) const;
    [[nodiscard]] virtual bool HasWindowDecorations(unsigned long) const;

    virtual void ShowDesktop();
    [[nodiscard]] virtual bool InShowDesktop() const;

    virtual void ShowActionMenu(unsigned long, unsigned long, unsigned button,
                                nux::Point2D<float> const &)
    {
    }
    virtual void Maximize(unsigned long window_id);
    virtual void VerticallyMaximize(unsigned long window_id);
    virtual void HorizontallyMaximize(unsigned long window_id);
    virtual void Restore(unsigned long window_id);
    virtual void RestoreAt(unsigned long window_id, int x, int y);
    virtual void Minimize(unsigned long window_id);
    virtual void UnMinimize(unsigned long window_id);
    virtual void Shade(unsigned long window_id);
    virtual void UnShade(unsigned long window_id);
    virtual void Close(unsigned long window_id);

    virtual void Activate(unsigned long window_id);
    virtual void Raise(unsigned long window_id);
    virtual void Lower(unsigned long window_id);
    void RestackBelow(unsigned long window_id, unsigned long sibiling_id) override;

    virtual void TerminateScale();
    [[nodiscard]] virtual bool IsScaleActive() const;
    [[nodiscard]] virtual bool IsScaleActiveForGroup() const;

    virtual void InitiateExpo();
    virtual void TerminateExpo();
    [[nodiscard]] virtual bool IsExpoActive() const;

    [[nodiscard]] virtual bool IsWallActive() const;

    void SetIsAnyWindowMoving(bool is_any_window_moving);
    [[nodiscard]] bool IsAnyWindowMoving() const override;

    virtual void FocusWindowGroup(std::vector<unsigned long> const &windows, FocusVisibility,
                                  int monitor = -1, bool only_top_win = true);
    virtual bool ScaleWindowGroup(std::vector<unsigned long> const &windows, int state,
                                  bool force);

    [[nodiscard]] virtual bool IsScreenGrabbed() const;
    [[nodiscard]] virtual bool IsViewPortSwitchStarted() const;

    virtual void MoveResizeWindow(unsigned long window_id, nux::Geometry geometry);
    virtual void StartMove(unsigned long window_id, int x, int y);
    virtual void UnGrabMousePointer(unsigned long, int button, int x, int y) {}

    [[nodiscard]] virtual int GetWindowMonitor(unsigned long window_id) const;
    [[nodiscard]] virtual nux::Geometry GetWindowGeometry(unsigned long window_id) const;
    [[nodiscard]] virtual nux::Geometry GetWindowSavedGeometry(unsigned long window_id) const;
    [[nodiscard]] virtual nux::Size GetWindowDecorationSize(unsigned long window_id, Edge) const;
    [[nodiscard]] virtual nux::Geometry GetScreenGeometry() const;
    [[nodiscard]] virtual nux::Geometry GetWorkAreaGeometry(unsigned long window_id) const;

    [[nodiscard]] virtual unsigned long GetWindowActiveNumber(unsigned long window_id) const;

    virtual void SetWindowIconGeometry(unsigned long window, nux::Geometry const &geo);

    virtual void CheckWindowIntersections(nux::Geometry const &region, bool &active, bool &any);

    [[nodiscard]] virtual int WorkspaceCount() const;

    void SetCurrentViewport(nux::Point2D<float> const &) override;
    [[nodiscard]] nux::Point2D<float> GetCurrentViewport() const override;
    void SetViewportSize(int horizontal, int vertical);
    [[nodiscard]] int GetViewportHSize() const override;
    [[nodiscard]] int GetViewportVSize() const override;

    virtual bool SaveInputFocus();
    virtual bool RestoreInputFocus();

    [[nodiscard]] virtual std::string GetWindowName(unsigned long window_id) const;
    [[nodiscard]] virtual bool IsOnscreenKeyboard(unsigned long window_id) const;
    [[nodiscard]] virtual std::string GetStringProperty(unsigned long window_id,
                                                        unsigned long) const;
    virtual void SetCardinalProperty(unsigned long window_id, unsigned long,
                                     std::vector<long> const &);
    [[nodiscard]] virtual std::vector<long> GetCardinalProperty(unsigned long window_id,
                                                                unsigned long) const;

    // Mock functions
    [[nodiscard]] StandaloneWindow::Ptr GetWindowByXid(unsigned long window_id) const;
    void AddStandaloneWindow(StandaloneWindow::Ptr const &window);
    [[nodiscard]] std::list<StandaloneWindow::Ptr> GetStandaloneWindows() const;

    void SetScaleActive(bool scale_active);
    void SetScaleActiveForGroup(bool scale_active_for_group);
    void SetExpoActive(bool expo_active);
    void SetCurrentDesktop(unsigned desktop_id);

    void SetWorkareaGeometry(nux::Geometry const &geo);

    [[nodiscard]] unsigned long GetCachedCursor(unsigned int cursor_name) const;

    void ResetStatus();

    protected:
    virtual void AddProperties(debug::IntrospectionData &);

    private:
    bool expo_state_{false};
    bool in_show_desktop_{false};
    bool scale_active_{false};
    bool scale_active_for_group_{false};
    bool is_any_window_moving_{false};
    unsigned current_desktop_{0};
    nux::Size viewport_size_;
    nux::Point2D<float> current_vp_;
    nux::Geometry workarea_geo_;
    std::list<StandaloneWindow::Ptr> standalone_windows_;
};

}

#endif // UNITYSHARED_WINDOW_MANAGER_H
