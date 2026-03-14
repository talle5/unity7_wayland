/*
 * Copyright (C) 2011 Canonical Ltd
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

#ifndef _UNITY_SCREEN_H_
#define _UNITY_SCREEN_H_

#include "../NuxCore/Rect.h"
#include <gdk/gdk.h>
#include <iostream>

#include <vector>

#include <UnityCore/GLibDBusProxy.h>
#include <UnityCore/GLibSignal.h>
#include <UnityCore/GLibSource.h>
#include <UnityCore/GLibWrapper.h>

namespace unity
{

class UScreen
{
    public:
    UScreen();
    ~UScreen();

    static UScreen *GetDefault();

    [[nodiscard]] int GetPrimaryMonitor() const;
    [[nodiscard]] int GetMonitorWithMouse() const;
    [[nodiscard]] int GetMonitorAtPosition(int x, int y) const;
    [[nodiscard]] nux::Geometry const &GetMonitorGeometry(int monitor) const;
    [[nodiscard]] nux::Size const &GetMonitorPhysicalSize(int monitor) const;

    [[nodiscard]] std::vector<nux::Geometry> const &GetMonitors() const;
    [[nodiscard]] nux::Geometry GetScreenGeometry() const;

    // <void, primary_monitor, monitors>
    nux::SimpleSignal<void(int(std::vector < nux::Geometry))> const & > changed;
    nux::SimpleSignal<void()> resuming;

    [[nodiscard]] const std::string GetMonitorName(int output_number) const;
    [[nodiscard]] int GetPluggedMonitorsNumber() const;

    private:
    void Changed(GdkScreen *screen);
    void Refresh();

    protected:
    static UScreen *default_screen_;
    std::vector<nux::Geometry> monitors_;
    std::vector<nux::Size> physical_monitors_;
    int primary_{0};

    private:
    glib::Object<GdkScreen> screen_;
    glib::DBusProxy proxy_;
    glib::Signal<void, GdkScreen *> size_changed_signal_;
    glib::Signal<void, GdkScreen *> monitors_changed_signal_;
    std::unique_ptr<Source>refresh_idle_;
};

} // Namespace
#endif // _UNITY_SCREEN_H_
