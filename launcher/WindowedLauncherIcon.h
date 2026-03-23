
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

#ifndef WINDOWED_LAUNCHER_ICON_H
#define WINDOWED_LAUNCHER_ICON_H

#include "SimpleLauncherIcon.h"

namespace unity::launcher
{

class WindowedLauncherIcon : public SimpleLauncherIcon
{

    public:
    WindowedLauncherIcon(LauncherIcon::IconType);

    std::vector<std::shared_ptr<ApplicationWindow> > Windows() override;
    std::vector<std::shared_ptr<ApplicationWindow> > WindowsOnViewport() override;
    std::vector<std::shared_ptr<ApplicationWindow> > WindowsForMonitor(int monitor) override;

    [[nodiscard]] virtual bool IsActive() const;
    [[nodiscard]] virtual bool IsStarting() const;
    [[nodiscard]] virtual bool IsRunning() const;
    [[nodiscard]] virtual bool IsUrgent() const;
    [[nodiscard]] virtual bool IsUserVisible() const;

    virtual void Quit() const;

    protected:
    [[nodiscard]] virtual std::vector<std::shared_ptr<ApplicationWindow> >
    GetManagedWindows() const = 0;
    void EnsureWindowState();
    void EnsureWindowsLocation();

    virtual void UpdateIconGeometries(std::vector<nux::Point3D<float> > const &centers);

    [[nodiscard]] std::string GetName() const override;
    void AddProperties(debug::IntrospectionData &) override;

    bool HandlesSpread();
    bool ShowInSwitcher(bool current) override;
    [[nodiscard]] bool AllowDetailViewInSwitcher() const override;
    unsigned long SwitcherPriority() override;
    void AboutToRemove() override;

    void ActivateLauncherIcon(ActionArg arg);
    void PerformScroll(ScrollDirection direction, unsigned long timestamp) override;
    virtual void Focus(ActionArg arg);
    virtual bool Spread(bool current_desktop, int state, bool force);

    using WindowFilterMask = unsigned long int;
    enum WindowFilter {
        MAPPED             = (1 << 0),
        USER_VISIBLE       = (1 << 1),
        ON_CURRENT_DESKTOP = (1 << 2),
        ON_ALL_MONITORS    = (1 << 3),
    };

    std::vector<std::shared_ptr<ApplicationWindow> > GetWindows(WindowFilterMask filter = 0,
                                                                int monitor             = -1);
    std::vector<std::shared_ptr<ApplicationWindow> > GetWindowsOnCurrentDesktopInStackingOrder();

    // MenuItemsVector GetWindowsMenuItems();

    private:
    void OnCenterStabilized(std::vector<nux::Point3D<float> > const &centers);
    void OnWindowMinimized(unsigned long);
    void OnDndEnter();
    void OnDndLeave();

    unsigned long last_scroll_timestamp_{0};
    unsigned int progressive_scroll_{0};
};

} // namespace unity::launcher

#endif // WINDOWED_LAUNCHER_ICON_H
