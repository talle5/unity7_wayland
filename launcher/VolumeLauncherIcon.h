
/*
 * Copyright (C) 2010 Canonical Ltd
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

#ifndef UNITYSHELL_VOLUME_LAUNCHER_ICON_H
#define UNITYSHELL_VOLUME_LAUNCHER_ICON_H

#include "DeviceNotificationDisplay.h"
#include "DevicesSettings.h"
#include "StorageLauncherIcon.h"
#include "Volume.h"
#include "unity-shared/FileManager.h"

namespace unity::launcher
{

class VolumeLauncherIcon : public StorageLauncherIcon
{
    public:
    using Ptr = std::shared_ptr<VolumeLauncherIcon>;

    VolumeLauncherIcon(Volume::Ptr const &, DevicesSettings::Ptr const &,
                       DeviceNotificationDisplay::Ptr const &, FileManager::Ptr const &);
    virtual ~VolumeLauncherIcon();

    void AboutToRemove() override;

    [[nodiscard]] bool CanEject() const; // TODO: rename to public virtual bool IsTrashable();
    void EjectAndShowNotification();     // TODO: rename to private virtual void DoDropToTrash();
    [[nodiscard]] bool CanStop() const;
    void StopDrive();
    void Stick(bool save = true) override;
    void UnStick() override;

    MenuItemsVector GetMenus();
    [[nodiscard]] std::string GetRemoteUri() const;
    [[nodiscard]] std::string GetVolumeUri() const;

    protected:
    void OnAcceptDrop(DndData const &);
    nux::DndAction OnQueryAcceptDrop(DndData const &);
    [[nodiscard]] std::vector<std::shared_ptr<ApplicationWindow> >
    GetStorageWindows() const override;
    void OpenInstanceLauncherIcon(unsigned long timestamp) override;

    // Introspection
    [[nodiscard]] virtual std::string GetName() const;

    private:
    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

}

#endif
