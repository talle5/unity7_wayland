
/*
 * Copyright (C) 2016 Canonical Ltd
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

#ifndef UNITYSHARED_APPSTREAM_APPLICATION_H
#define UNITYSHARED_APPSTREAM_APPLICATION_H

#include "DesktopApplicationManager.h"

namespace unity::appstream
{

class Application : public desktop::Application
{
    public:
    Application(std::string const &appstream_id);

    [[nodiscard]] AppType type() const override;
    [[nodiscard]] std::string repr() const override;

    [[nodiscard]] std::vector<std::shared_ptr<ApplicationWindow> > const &
    GetWindows() const override;
    [[nodiscard]] bool OwnsWindow(unsigned long window_id) const override;

    [[nodiscard]] std::vector<std::string> GetSupportedMimeTypes() const override;

    [[nodiscard]] std::shared_ptr<ApplicationWindow> GetFocusableWindow() const override;
    void Focus(bool show_on_visible, int monitor) const override;
    void Quit() const override;

    [[nodiscard]] bool CreateLocalDesktopFile() const override;

    [[nodiscard]] std::string desktop_id() const override;

    private:
    std::string appstream_id_;
    std::string title_;
    glib::Object<GdkPixbuf> icon_pixbuf_;
    std::vector<std::shared_ptr<ApplicationWindow> > window_list_;
};

}

#endif
