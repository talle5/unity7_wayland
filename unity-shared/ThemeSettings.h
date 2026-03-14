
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
 * Authored by: Marco Trevisan <marco.trevisan@canonical.com>
 */

#ifndef UNITY_THEME_SETTINGS
#define UNITY_THEME_SETTINGS

#include "../NuxCore/ModernSignals.h"
#include <memory>

struct _GtkIconTheme;


namespace unity::theme
{

class Settings
{
    public:
    using Ptr = std::shared_ptr<Settings>;

    static Settings::Ptr const &Get();
    ~Settings();

    nux::Property<std::string> theme;
    nux::Property<std::string> font;

    [[nodiscard]] std::string ThemedFilePath(std::string const &basename,
                               std::vector<std::string> const &extra_folders    = {},
                               std::vector<std::string> const &extra_extensions = {}) const;
    [[nodiscard]] _GtkIconTheme *UnityIconTheme() const;

    // nux::SimpleSignal<void()> icons_changed;

    private:
    Settings();
    Settings(Settings const &)            = delete;
    Settings &operator=(Settings const &) = delete;

    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // theme namespace
// unity namespace

#endif // UNITY_THEME_SETTINGS
