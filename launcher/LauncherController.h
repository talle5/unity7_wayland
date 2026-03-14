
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
 * Authored by: Jason Smith <jason.smith@canonical.com>
 *              Tim Penhey <tim.penhey@canonical.com>
 */

#ifndef LAUNCHERCONTROLLER_H
#define LAUNCHERCONTROLLER_H

#include <memory>

#include <vector>
#include "LauncherOptions.h"
#include "SoftwareCenterLauncherIcon.h"


namespace unity::launcher
{

class AbstractLauncherIcon;
class Launcher;
class LauncherModel;
class TestLauncherController;

class Controller : public unity::debug::Introspectable
{
    public:
    typedef std::shared_ptr<Controller> Ptr;
    typedef std::vector<std::shared_ptr<Launcher> > LauncherList;

    nux::Property<Options::Ptr> options;
    nux::Property<bool> multiple_launchers;

    // Controller(XdndManager::Ptr const &xdnd_manager,
    //            ui::EdgeBarrierController::Ptr const &edge_barriers);
    ~Controller();

    [[nodiscard]] Launcher &launcher() const;
    [[nodiscard]] LauncherList &launchers() const;
    [[nodiscard]] unsigned long LauncherWindowId(int launcher) const;
    [[nodiscard]] unsigned long KeyNavLauncherInputWindowId() const;

    void UpdateNumWorkspaces(int workspaces);
    [[nodiscard]] std::vector<char> GetAllShortcuts() const;
    [[nodiscard]] std::vector<AbstractLauncherIcon::Ptr> GetAltTabIcons(bool current,
                                                          bool show_deskop_disabled) const;

    void PushToFront();

    [[nodiscard]] bool AboutToShowDash(int was_tap, int when) const;

    void HandleLauncherKeyPress(int when);
    void HandleLauncherKeyRelease(bool was_tap, int when);
    bool HandleLauncherKeyEvent(unsigned long key_state, unsigned int key_sym,
                                unsigned long timestamp);

    void KeyNavActivate();
    void KeyNavGrab();
    void KeyNavTerminate(bool activate = true);
    void KeyNavNext();
    void KeyNavPrevious();
    [[nodiscard]] bool KeyNavIsActive() const;

    [[nodiscard]] bool IsOverlayOpen() const;

    void ClearTooltips();

    nux::SimpleSignal<void(AbstractLauncherIcon::Ptr const &)> icon_added;
    nux::SimpleSignal<void(AbstractLauncherIcon::Ptr const &)> icon_removed;

    protected:
    // Introspectable methods
    [[nodiscard]] std::string GetName() const;
    void AddProperties(debug::IntrospectionData &);

    private:
    friend class TestLauncherController;
    class Impl;
    std::unique_ptr<Impl> pimpl;
};

}


#endif // LAUNCHERCONTROLLER_H
