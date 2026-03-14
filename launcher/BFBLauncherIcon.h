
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
 */

#ifndef UNITYSHELL_BFBLAUNCHERICON_H
#define UNITYSHELL_BFBLAUNCHERICON_H

// #include "GSettingsScopes.h"
#include "GLibWrapper.h"
#include "GLibSignal.h"

#include "LauncherOptions.h"
#include "SimpleLauncherIcon.h"
#include "unity-shared/UBusWrapper.h"


namespace unity::launcher
{

class BFBLauncherIcon : public SimpleLauncherIcon
{

public:
  BFBLauncherIcon();

  [[nodiscard]] virtual nux::RGBA BackgroundColor() const;
  virtual nux::RGBA GlowColor();

  void ActivateLauncherIcon(ActionArg arg);
  void SetHideMode(LauncherHideMode hide_mode);

protected:
  MenuItemsVector GetMenus();
  [[nodiscard]] std::string GetName() const;

private:
  void OnOverlayShown(GVariant *data, bool visible);
  void OnMenuitemActivated(DbusmenuMenuitem* item, int time, std::string const& scope_id);
  void UpdateDefaultSearchText();
  void UpdateIcon();

  nux::RGBA background_color_;
  // dash::GSettingsScopesReader::Ptr reader_;
  LauncherHideMode launcher_hide_mode_{LAUNCHER_HIDE_NEVER};
  UBusManager ubus_manager_;
  glib::SignalManager signals_;
};

}


#endif // UNITYSHELL_BFBLAUNCHERICON_H
