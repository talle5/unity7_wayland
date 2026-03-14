
/*
 * Copyright (C) 2010-2015 Canonical Ltd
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
 *              Marco Trevisan (Treviño) <3v1n0@ubuntu.com>
 */

#ifndef APPLICATION_LAUNCHER_ICON_H
#define APPLICATION_LAUNCHER_ICON_H

#include <set>
#include <libayatana-indicator/indicator-desktop-shortcuts.h>
#include "WindowedLauncherIcon.h"

namespace unity::launcher
{

    class Launcher;

    class ApplicationLauncherIcon : public virtual WindowedLauncherIcon
    {

    public:
        ApplicationLauncherIcon(ApplicationPtr const &);
        ~ApplicationLauncherIcon() override;

        [[nodiscard]] std::string DesktopFile() const override;

        [[nodiscard]] bool IsSticky() const override;
        [[nodiscard]] bool IsUserVisible() const override;
        [[nodiscard]] bool GetQuirk(Quirk quirk, int monitor = 0) const override;

        void Quit() const override;

        void Stick(bool save = true) override;
        void UnStick() override;

    protected:
        // This must be defined here as it's used both in ApplicationLauncherIcon and in
        // FileManagerLauncherIcon.
        static constexpr const char *ICON_REMOVE_TIMEOUT = "application-icon-remove";

        void SetApplication(ApplicationPtr const &app);
        [[nodiscard]] ApplicationPtr GetApplication() const;

        [[nodiscard]] WindowList GetManagedWindows() const override;

        void LogUnityEvent(ApplicationEventType);
        void Remove();

        void AboutToRemove() override;
        [[nodiscard]] bool AllowDetailViewInSwitcher() const override;
        uint64_t SwitcherPriority() override;
        void UpdateIconGeometries(std::vector<nux::Point3> const &centers) override;
        [[nodiscard]] nux::RGBA BackgroundColor() const override;
        MenuItemsVector GetMenus();
        [[nodiscard]] std::string GetRemoteUri() const;

        void OpenInstanceLauncherIcon(unsigned long timestamp);
        void OpenInstanceWithUris(std::set<std::string> const &uris, unsigned long timestamp);
        void Focus(ActionArg arg) override;

        // nux::DndAction OnQueryAcceptDrop(DndData const &) override;

        [[nodiscard]] std::string GetName() const override;
        void AddProperties(debug::IntrospectionData &) override;

        void UnsetApplication();
        void SetupApplicationSignalsConnections();
        void EnsureMenuItemsDefaultReady();
        void EnsureMenuItemsStaticQuicklist();
        void UpdateBackgroundColor();
        void UpdateDesktopQuickList();
        void UpdateDesktopFile();
        void UpdateRemoteUri();
        void ToggleSticky();
        void OnApplicationClosed();

        const std::set<std::string> GetSupportedTypes();
        ApplicationSubjectPtr GetSubject();

        ApplicationPtr app_;
        std::string remote_uri_;
        unsigned long startup_notification_timestamp_;
        std::set<std::string> supported_types_;
        MenuItemsVector menu_items_;
        glib::Object<IndicatorDesktopShortcuts> desktop_shortcuts_;
        glib::Object<DbusmenuMenuitem> menu_desktop_shortcuts_;
        glib::Object<GFileMonitor> desktop_file_monitor_;

        bool use_custom_bg_color_;
        nux::RGBA bg_color_;
    };

}

#endif // APPLICATION_LAUNCHER_ICON_H
