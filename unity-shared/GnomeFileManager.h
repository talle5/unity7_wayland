
/*
 * Copyright (C) 2012-2013 Canonical Ltd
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
 *              Marco Trevisan <marco.trevisan@canonical.com>
 */

#ifndef UNITYSHELL_GNOME_FILEMANAGER_H
#define UNITYSHELL_GNOME_FILEMANAGER_H

#include "FileManager.h"

namespace unity
{

class GnomeFileManager : public FileManager
{
    public:
    static FileManager::Ptr Get();
    ~GnomeFileManager() override;

    void Open(std::string const &uri, unsigned long timestamp) override;
    void OpenTrash(unsigned long timestamp) override;

    void CopyFiles(std::set<std::string> const &uris, std::string const &dest,
                   unsigned long timestamp);
    bool TrashFile(std::string const &uri) override;
    void EmptyTrash(unsigned long timestamp) override;

    [[nodiscard]] std::vector<std::shared_ptr<ApplicationWindow> >
    WindowsForLocation(std::string const &location) const;
    [[nodiscard]] std::string
    LocationForWindow(std::shared_ptr<ApplicationWindow> const &) const override;

    private:
    GnomeFileManager();

    struct Impl;
    std::unique_ptr<Impl> impl_;
};

}

#endif
