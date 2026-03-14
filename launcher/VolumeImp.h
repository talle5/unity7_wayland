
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

#ifndef UNITYSHELL_VOLUME_IMP_H
#define UNITYSHELL_VOLUME_IMP_H

#include <memory>

#include <UnityCore/GLibWrapper.h>

#include "DeviceNotificationDisplay.h"
#include "Volume.h"


namespace unity::launcher
{

class VolumeImp : public Volume
{
public:
  using Ptr = std::shared_ptr<VolumeImp>;

  VolumeImp(glib::Object<GVolume> const&);
  ~VolumeImp() override;

  [[nodiscard]] bool CanBeEjected() const override;
  [[nodiscard]] bool CanBeFormatted() const override;
  [[nodiscard]] bool CanBeRemoved() const override;
  [[nodiscard]] bool CanBeStopped() const override;
  [[nodiscard]] std::string GetName() const override;
  [[nodiscard]] std::string GetIconName() const override;
  [[nodiscard]] std::string GetIdentifier() const override;
  [[nodiscard]] std::string GetUnixDevicePath() const override;
  [[nodiscard]] std::string GetUri() const override;
  [[nodiscard]] bool HasSiblings() const override;
  [[nodiscard]] bool IsMounted() const override;

  void Eject() override;
  void Mount() override;
  void StopDrive() override;
  void Unmount() override;

private:
  class Impl;
  std::unique_ptr<Impl> pimpl;
};

}


#endif
