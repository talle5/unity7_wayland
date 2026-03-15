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
 */

#ifndef UNITYSHARED_WINDOW_MANAGER_H
#define UNITYSHARED_WINDOW_MANAGER_H

#include <memory>

#include <vector>

// To bring in nux::Geometry we first need the Rect header, then Utils.
#include "../Nux/Utils.h"
#include "../NuxCore/ModernSignals.h"
#include "../NuxCore/Rect.h"
#include "NuxCore/Size.h"
#include "unity-shared/Introspectable.h"

namespace unity
{
class WindowManager;
using WindowManagerPtr = std::shared_ptr<WindowManager>;

// This function is used by the static Default method on the WindowManager
// class, and uses link time to make sure there is a function available.
WindowManagerPtr create_window_manager();

class WindowManager : public debug::Introspectable
{
    // This is a glue interface that breaks the dependancy of Unity with Compiz
    // Basically it has a default implementation that does nothing useful, but
    // the idea is that unity.cpp uses SetDefault() early enough in it's
    // initialization so the things that require it get a usable implementation

    public:
    ~WindowManager() override = default;

    enum class FocusVisibility {
        OnlyVisible,
        ForceUnminimizeInvisible,
        ForceUnminimizeOnCurrentDesktop
    };

    enum class Edge : unsigned { LEFT, RIGHT, TOP, BOTTOM };

    static WindowManager &Default();

    [[nodiscard]] virtual unsigned long GetActiveWindow() const                        = 0;
    [[nodiscard]] virtual std::vector<unsigned long> GetWindowsInStackingOrder() const = 0;

    [[nodiscard]] virtual int MonitorGeometryIn(nux::Geometry const &geo) const = 0;
    [[nodiscard]] virtual bool IsTopWindowFullscreenOnMonitorWithMouse() const  = 0;

    [[nodiscard]] virtual bool IsWindowMaximized(unsigned long window_id) const             = 0;
    [[nodiscard]] virtual bool IsWindowVerticallyMaximized(unsigned long window_id) const   = 0;
    [[nodiscard]] virtual bool IsWindowHorizontallyMaximized(unsigned long window_id) const = 0;
    [[nodiscard]] virtual bool IsWindowFullscreen(unsigned long window_id) const            = 0;
    [[nodiscard]] virtual bool IsWindowDecorated(unsigned long window_id) const             = 0;
    [[nodiscard]] virtual bool IsWindowOnCurrentDesktop(unsigned long window_id) const      = 0;
    [[nodiscard]] virtual bool IsWindowObscured(unsigned long window_id) const              = 0;
    [[nodiscard]] virtual bool IsWindowMapped(unsigned long window_id) const                = 0;
    [[nodiscard]] virtual bool IsWindowVisible(unsigned long window_id) const               = 0;
    [[nodiscard]] virtual bool IsWindowOnTop(unsigned long window_id) const                 = 0;
    [[nodiscard]] virtual bool IsWindowShaded(unsigned long window_id) const                = 0;
    [[nodiscard]] virtual bool IsWindowClosable(unsigned long window_id) const              = 0;
    [[nodiscard]] virtual bool IsWindowMinimized(unsigned long window_id) const             = 0;
    [[nodiscard]] virtual bool IsWindowMinimizable(unsigned long window_id) const           = 0;
    [[nodiscard]] virtual bool IsWindowMaximizable(unsigned long window_id) const           = 0;
    [[nodiscard]] virtual bool HasWindowDecorations(unsigned long window_id) const          = 0;

    virtual void ShowDesktop()                       = 0;
    [[nodiscard]] virtual bool InShowDesktop() const = 0;

    virtual void ShowActionMenu(unsigned long, unsigned long, unsigned button,
                                nux::Point2D<float> const &)      = 0;
    virtual void Maximize(unsigned long window_id)                = 0;
    virtual void VerticallyMaximize(unsigned long window_id)      = 0;
    virtual void HorizontallyMaximize(unsigned long window_id)    = 0;
    virtual void Restore(unsigned long window_id)                 = 0;
    virtual void RestoreAt(unsigned long window_id, int x, int y) = 0;
    virtual void Minimize(unsigned long window_id)                = 0;
    virtual void UnMinimize(unsigned long window_id)              = 0;
    virtual void Shade(unsigned long window_id)                   = 0;
    virtual void UnShade(unsigned long window_id)                 = 0;
    virtual void Close(unsigned long window_id)                   = 0;

    virtual void Activate(unsigned long window_id)                                = 0;
    virtual void Raise(unsigned long window_id)                                   = 0;
    virtual void Lower(unsigned long window_id)                                   = 0;
    virtual void RestackBelow(unsigned long window_id, unsigned long sibiling_id) = 0;

    virtual void TerminateScale()                            = 0;
    [[nodiscard]] virtual bool IsScaleActive() const         = 0;
    [[nodiscard]] virtual bool IsScaleActiveForGroup() const = 0;

    virtual void InitiateExpo()                     = 0;
    virtual void TerminateExpo()                    = 0;
    [[nodiscard]] virtual bool IsExpoActive() const = 0;

    [[nodiscard]] virtual bool IsWallActive() const = 0;

    [[nodiscard]] virtual bool IsAnyWindowMoving() const = 0;

    virtual void FocusWindowGroup(std::vector<unsigned long> const &windows, FocusVisibility,
                                  int monitor = -1, bool only_top_win = true) = 0;
    virtual bool ScaleWindowGroup(std::vector<unsigned long> const &windows, int state, bool force)
        = 0;

    [[nodiscard]] virtual bool IsScreenGrabbed() const         = 0;
    [[nodiscard]] virtual bool IsViewPortSwitchStarted() const = 0;

    virtual void MoveResizeWindow(unsigned long window_id, nux::Geometry geometry) = 0;
    virtual void StartMove(unsigned long window_id, int x, int y)                  = 0;
    virtual void UnGrabMousePointer(unsigned long, int button, int x, int y)       = 0;

    [[nodiscard]] virtual int GetWindowMonitor(unsigned long window_id) const                 = 0;
    [[nodiscard]] virtual nux::Geometry GetWindowGeometry(unsigned long window_id) const      = 0;
    [[nodiscard]] virtual nux::Geometry GetWindowSavedGeometry(unsigned long window_id) const = 0;
    [[nodiscard]] virtual nux::Size GetWindowDecorationSize(unsigned long window_id, Edge) const
        = 0;
    [[nodiscard]] virtual nux::Geometry GetScreenGeometry() const                              = 0;
    [[nodiscard]] virtual nux::Geometry GetWorkAreaGeometry(unsigned long window_id = 0) const = 0;

    [[nodiscard]] virtual unsigned long GetWindowActiveNumber(unsigned long window_id) const = 0;

    virtual void SetWindowIconGeometry(unsigned long window, nux::Geometry const &geo) = 0;

    virtual void CheckWindowIntersections(nux::Geometry const &region, bool &active, bool &any)
        = 0;

    [[nodiscard]] virtual int WorkspaceCount() const = 0;

    [[nodiscard]] virtual nux::Point2D<float> GetCurrentViewport() const = 0;
    virtual void SetCurrentViewport(nux::Point2D<float> const &)         = 0;
    virtual void SetViewportSize(int horizontal, int vertical)           = 0;
    [[nodiscard]] virtual int GetViewportHSize() const                   = 0;
    [[nodiscard]] virtual int GetViewportVSize() const                   = 0;

    virtual bool SaveInputFocus()    = 0;
    virtual bool RestoreInputFocus() = 0;

    [[nodiscard]] virtual std::string GetWindowName(unsigned long window_id) const = 0;
    [[nodiscard]] virtual bool IsOnscreenKeyboard(unsigned long window_id) const   = 0;

    [[nodiscard]] virtual std::string GetStringProperty(unsigned long, unsigned long) const   = 0;
    virtual void SetCardinalProperty(unsigned long, unsigned long, std::vector<long> const &) = 0;
    [[nodiscard]] virtual std::vector<long> GetCardinalProperty(unsigned long, unsigned long) const
        = 0;

    [[nodiscard]] virtual unsigned long GetCachedCursor(unsigned int cursor_name) const = 0;

    // Nux Modifiers, Nux Keycode (= X11 KeySym)
    nux::Property<std::pair<unsigned, unsigned> > close_window_key;
    nux::Property<std::pair<unsigned, unsigned> > activate_indicators_key;
    nux::Property<nux::RGBA> average_color;

    // Signals
    nux::SimpleSignal<void(unsigned long)> window_mapped;
    nux::SimpleSignal<void(unsigned long)> window_unmapped;
    nux::SimpleSignal<void(unsigned long)> window_maximized;
    nux::SimpleSignal<void(unsigned long)> window_restored;
    nux::SimpleSignal<void(unsigned long)> window_minimized;
    nux::SimpleSignal<void(unsigned long)> window_unminimized;
    nux::SimpleSignal<void(unsigned long)> window_fullscreen;
    nux::SimpleSignal<void(unsigned long)> window_unfullscreen;
    nux::SimpleSignal<void(unsigned long)> window_shaded;
    nux::SimpleSignal<void(unsigned long)> window_unshaded;
    nux::SimpleSignal<void(unsigned long)> window_shown;
    nux::SimpleSignal<void(unsigned long)> window_hidden;
    nux::SimpleSignal<void(unsigned long)> window_resized;
    nux::SimpleSignal<void(unsigned long)> window_moved;
    nux::SimpleSignal<void(unsigned long)> window_focus_changed;

    nux::SimpleSignal<void()> show_desktop_changed;

    nux::SimpleSignal<void()> initiate_spread;
    nux::SimpleSignal<void()> terminate_spread;

    nux::SimpleSignal<void()> initiate_expo;
    nux::SimpleSignal<void()> terminate_expo;

    nux::SimpleSignal<void()> screen_grabbed;
    nux::SimpleSignal<void()> screen_ungrabbed;
    nux::SimpleSignal<void()> screen_viewport_switch_started;
    nux::SimpleSignal<void()> screen_viewport_switch_ended;
    nux::SimpleSignal<void(int(int))> viewport_layout_changed;

    protected:
    [[nodiscard]] std::string GetName() const override;
    void AddProperties(debug::IntrospectionData &introspection) override = 0;
};

}

#endif // UNITYSHARED_WINDOW_MANAGER_H
