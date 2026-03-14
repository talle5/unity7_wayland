
/*
 * Copyright (C) 2010, 2011, 2012 Canonical Ltd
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
 *              Andrea Azzarone <andrea.azzarone@canonical.com>
 */

#ifndef UNITYSHELL_SETTINGS_H
#define UNITYSHELL_SETTINGS_H

#include "../NuxCore/ModernSignals.h"
#include "EMConverter.h"
#include <memory>

namespace unity
{

enum class FormFactor { DESKTOP = 1, NETBOOK, TV };

enum class LauncherPosition { LEFT = 0, BOTTOM };

enum class DesktopType { UBUNTU, UBUNTUKYLIN };

class Settings
{
    public:
    Settings();
    ~Settings();

    static Settings &Instance();
    [[nodiscard]] EMConverter::Ptr const &em(int monitor = 0) const;

    void SetLauncherSize(int launcher_size, int monitor);
    [[nodiscard]] int LauncherSize(int mointor) const;

    nux::Property<bool> low_gfx;
    nux::Property<bool> supports_3d;
    nux::Property<FormFactor> form_factor;
    nux::Property<bool> is_standalone;
    nux::Property<DesktopType> desktop_type;
    nux::Property<bool> pam_check_account_type;
    nux::Property<bool> double_click_activate;
    nux::Property<unsigned> lim_movement_thresold;
    nux::Property<unsigned> lim_double_click_wait;
    nux::Property<bool> lim_unfocused_popup;
    nux::Property<double> font_scaling;
    nux::Property<bool> remote_content;
    nux::Property<LauncherPosition> launcher_position;
    nux::Property<bool> gestures_launcher_drag;
    nux::Property<bool> gestures_dash_tap;
    nux::Property<bool> gestures_windows_drag_pinch;

    // nux::SimpleSignal<void()> dpi_changed;
    // nux::SimpleSignal<void()> gestures_changed;

    private:
    class Impl;
    std::unique_ptr<Impl> pimpl;
};

}

#endif
