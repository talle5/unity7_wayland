
/*
 * Copyright (C) 2015 Canonical Ltd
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
 * Authored by: Marco Trevisan <marco.trevisan@canonical.com>
 */

#ifndef FILEMANAGER_LAUNCHER_ICON_H
#define FILEMANAGER_LAUNCHER_ICON_H

#include "ApplicationLauncherIcon.h"
#include "DeviceLauncherSection.h"
#include "StorageLauncherIcon.h"

namespace unity::launcher
{

class FileManagerLauncherIcon : public ApplicationLauncherIcon, public StorageLauncherIcon
{
    public:
    using Ptr = std::shared_ptr<FileManagerLauncherIcon>;

    FileManagerLauncherIcon(std::shared_ptr<Application> const &,
                            DeviceLauncherSection::Ptr const &,
                            FileManager::Ptr const & = nullptr);

    [[nodiscard]] bool IsUserVisible() const override;

    protected:
    std::vector<std::shared_ptr<ApplicationWindow> > WindowsOnViewport() override;
    std::vector<std::shared_ptr<ApplicationWindow> > WindowsForMonitor(int monitor) override;

    private:
    [[nodiscard]] std::vector<std::shared_ptr<ApplicationWindow> >
    GetManagedWindows() const override;
    [[nodiscard]] std::vector<std::shared_ptr<ApplicationWindow> >
    GetStorageWindows() const override;
    void Focus(ActionArg arg) override;
    void Quit() const override;
    bool OnShouldHighlightOnDrag(DndData const &dnd_data) override;

    [[nodiscard]] bool IsLocationManaged(std::string const &) const;

    DeviceLauncherSection::Ptr devices_;
};

} // namespace unity::launcher

#endif // FILEMANAGER_LAUNCHER_ICON_H
