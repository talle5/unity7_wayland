
/*
 * Copyright (C) 2013 Canonical Ltd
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
 * Authored by: Marco Trevisan (Treviño) <marco@ubuntu.com>
 */

#ifndef UNITY_SESSION_MANAGER_H
#define UNITY_SESSION_MANAGER_H

#include <memory>


#include "../NuxCore/ModernSignals.h"


namespace unity::session
{

class Manager
{
    public:
    using Ptr = std::shared_ptr<Manager>;

    Manager() = default;
    virtual ~Manager() = default;

    nux::Property<bool> have_other_open_sessions;
    nux::Property<bool> is_locked;
    nux::Property<bool> is_session_active;

    [[nodiscard]] virtual std::string RealName() const                                              = 0;
    [[nodiscard]] virtual std::string UserName() const                                              = 0;
    [[nodiscard]] virtual std::string HostName() const                                              = 0;
    virtual void UserIconFile(std::function<void(std::string const &)> const &) const = 0;
    [[nodiscard]] virtual bool AutomaticLogin() const                                               = 0;

    virtual void ScreenSaverActivate()   = 0;
    virtual void ScreenSaverDeactivate() = 0;
    virtual void LockScreen()            = 0;
    virtual void PromptLockScreen()      = 0;
    virtual void Logout()                = 0;
    virtual void Reboot()                = 0;
    virtual void Shutdown()              = 0;
    virtual void Suspend()               = 0;
    virtual void Hibernate()             = 0;
    virtual void SwitchToGreeter()       = 0;

    [[nodiscard]] virtual bool CanLock() const       = 0;
    [[nodiscard]] virtual bool CanShutdown() const   = 0;
    [[nodiscard]] virtual bool CanSuspend() const    = 0;
    [[nodiscard]] virtual bool CanHibernate() const  = 0;
    [[nodiscard]] virtual bool HasInhibitors() const = 0;

    virtual void CancelAction() = 0;

    // not copyable class
    Manager(const Manager &)            = delete;
    Manager &operator=(const Manager &) = delete;

    nux::SimpleSignal<void()> lock_requested;
    nux::SimpleSignal<void()> unlock_requested;
    nux::SimpleSignal<void()> prompt_lock_requested;
    nux::SimpleSignal<void()> locked;
    nux::SimpleSignal<void()> unlocked;
    nux::SimpleSignal<void(bool /* inhibitors */)> logout_requested;
    nux::SimpleSignal<void(bool /* inhibitors */)> reboot_requested;
    nux::SimpleSignal<void(bool /* inhibitors */)> shutdown_requested;
    nux::SimpleSignal<void(bool /* is_idle */)> presence_status_changed;
    nux::SimpleSignal<void(bool /* active */)> screensaver_requested;

    nux::SimpleSignal<void()> cancel_requested;
};

} // namespace unity::session


#endif // UNITY_SESSION_MANAGER_H
