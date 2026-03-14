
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

#ifndef UNITY_GNOME_SESSION_MANAGER_H
#define UNITY_GNOME_SESSION_MANAGER_H

#include "SessionManager.h"


namespace unity::session
{

class GnomeManager : public Manager
{
public:
  GnomeManager();
  ~GnomeManager() override;

  [[nodiscard]] std::string RealName() const override;
  [[nodiscard]] std::string UserName() const override;
  [[nodiscard]] std::string HostName() const override;
  void UserIconFile(std::function<void(std::string const&)> const&) const override;
  [[nodiscard]] bool AutomaticLogin() const override;

  void ScreenSaverActivate() override;
  void ScreenSaverDeactivate() override;
  void LockScreen() override;
  void PromptLockScreen() override;
  void Logout() override;
  void Reboot() override;
  void Shutdown() override;
  void Suspend() override;
  void Hibernate() override;
  void SwitchToGreeter() override;

  [[nodiscard]] bool CanLock() const override;
  [[nodiscard]] bool CanShutdown() const override;
  [[nodiscard]] bool CanSuspend() const override;
  [[nodiscard]] bool CanHibernate() const override;
  [[nodiscard]] bool HasInhibitors() const override;

  void CancelAction() override;

  struct Impl;
protected:
  struct TestMode {};
  GnomeManager(TestMode const&);

private:
  std::unique_ptr<Impl> impl_;
};

} // namespace unity::session


#endif //UNITY_GNOME_SESSION_MANAGER_H
