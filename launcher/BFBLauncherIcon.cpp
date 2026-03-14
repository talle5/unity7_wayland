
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
 * Authored by: Jason Smith <jason.smith@canonical.com>
 *              Andrea Azzarone <azzaronea@gmail.com>
 */

#include "BFBLauncherIcon.h"
#include "AbstractLauncherIcon.h"
#include "SimpleLauncherIcon.h"
#include "LauncherOptions.h"
#include "unity-shared/ThemeSettings.h"
#include "unity-shared/UBusMessages.h"
#include "unity-shared/UnitySettings.h"
#include <glib/gi18n-lib.h>
#include <iostream>
#include <string>


namespace unity::launcher
{

BFBLauncherIcon::BFBLauncherIcon()
    : SimpleLauncherIcon(IconType::HOME), background_color_(1.0f, 1.0f, 1.0f, 1.0f)
      
{
    tooltip_text = "Dash";
    // tooltip_secure_ = true;
}
void BFBLauncherIcon::UpdateIcon()
{ icon_name = theme::Settings::Get()->ThemedFilePath("launcher_bfb", {PKGDATADIR}); }

void BFBLauncherIcon::SetHideMode(LauncherHideMode hide_mode) { launcher_hide_mode_ = hide_mode; }

void BFBLauncherIcon::OnOverlayShown(GVariant *data, bool visible)
{
    unity::glib::String overlay_identity;
    gboolean can_maximise  = FALSE;
    gint32 overlay_monitor = 0;
    int width, height;
    g_variant_get(data, UBUS_OVERLAY_FORMAT_STRING, &overlay_identity, &can_maximise,
                  &overlay_monitor, &width, &height);

    if (overlay_identity.Str() == "dash" && IsVisibleOnMonitor(overlay_monitor)) {
        tooltip_enabled = !visible;
        SetQuirk(Quirk::ACTIVE, visible, overlay_monitor);
    }
    // If the hud is open, we hide the BFB if we have a locked launcher
    else if (overlay_identity.Str() == "hud") {
        if (launcher_hide_mode_ == LAUNCHER_HIDE_NEVER
            && Settings::Instance().launcher_position() == LauncherPosition::LEFT) {
            SetVisibleOnMonitor(overlay_monitor, !visible);
            SkipQuirkAnimation(Quirk::VISIBLE, overlay_monitor);
        }
    }
}

nux::RGBA BFBLauncherIcon::BackgroundColor() const { return background_color_; }

nux::RGBA BFBLauncherIcon::GlowColor() { return background_color_; }

void BFBLauncherIcon::ActivateLauncherIcon(ActionArg arg)
{ std::cout << "[Unity] Botão do Dash Clicado!" << std::endl; }

void BFBLauncherIcon::OnMenuitemActivated(DbusmenuMenuitem *item, int time,
                                          std::string const &scope_id)
{
}

AbstractLauncherIcon::MenuItemsVector BFBLauncherIcon::GetMenus()
{ return AbstractLauncherIcon::MenuItemsVector(); }

void BFBLauncherIcon::UpdateDefaultSearchText() {}

std::string BFBLauncherIcon::GetName() const { return "BFBLauncherIcon"; }

} // namespace unity::launcher

