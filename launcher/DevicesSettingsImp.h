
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
 * Authored by: Andrea Azzarone <andrea.azzarone@canonical.com>
 */

#ifndef UNITYSHELL_DEVICES_SETTINGS_IMP_H
#define UNITYSHELL_DEVICES_SETTINGS_IMP_H

#include "DevicesSettings.h"


namespace unity::launcher
{

class DevicesSettingsImp : public DevicesSettings
{
public:
  using Ptr = std::shared_ptr<DevicesSettingsImp>; 

  DevicesSettingsImp();
  ~DevicesSettingsImp() override;

  [[nodiscard]] bool IsABlacklistedDevice(std::string const& uuid) const override;
  void TryToBlacklist(std::string const& uuid) override;
  void TryToUnblacklist(std::string const& uuid) override;

private:
  class Impl;
  std::unique_ptr<Impl> pimpl;
};

}


#endif
