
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
 * Authored by: Bilal Akhtar <bilalakhtar@ubuntu.com>
 *              Marco Trevisan (Treviño) <3v1n0@ubuntu.com>
 */

#ifndef SOFTWARE_CENTER_LAUNCHERICON_H
#define SOFTWARE_CENTER_LAUNCHERICON_H

#include <string>
#include <UnityCore/GLibDBusProxy.h>
#include "ApplicationLauncherIcon.h"


namespace unity::launcher
{
class Launcher;

class SoftwareCenterLauncherIcon : public ApplicationLauncherIcon
{
  
public:
  using Ptr = std::shared_ptr<SoftwareCenterLauncherIcon>;

  SoftwareCenterLauncherIcon(ApplicationPtr const& app,
                             std::string const& aptdaemon_trans_id);

protected:
  [[nodiscard]] std::string GetName() const;
  void ActivateLauncherIcon(ActionArg arg);

private:
  std::string GetActualDesktopFileAfterInstall();
  void OnFinished(GVariant *params);
  void OnPropertyChanged(GVariant* params);

  std::shared_ptr<glib::DBusProxy> aptdaemon_trans_;
  bool finished_;
  bool needs_urgent_;
  std::string aptdaemon_trans_id_;

  friend class TestSoftwareCenterLauncherIcon;
};

}


#endif //SOFTWARE_CENTER_LAUNCHERICON_H
