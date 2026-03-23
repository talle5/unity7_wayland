
/*
 * Copyright (C) 2012 Canonical Ltd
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
 * Authored by: Tim Penhey <tim.penhey@canonical.com>
 */

#ifndef UNITYSHARED_BAMF_APPLICATION_MANAGER_H
#define UNITYSHARED_BAMF_APPLICATION_MANAGER_H

// #include <libbamf/libbamf.h>
struct BamfView;
struct BamfWindow;
struct BamfTab;
struct BamfApplication;
struct BamfMatcher;
#include <unordered_map>

#include "unity-shared/DesktopApplicationManager.h"

namespace unity
{
namespace bamf
{
class View
{
    public:
    View(ApplicationManager const &manager, glib::Object<BamfView> const &view);

    std::string GetTitle() const;
    std::string GetIcon() const;

    bool GetVisible() const;
    bool GetActive() const;
    bool GetRunning() const;
    bool GetUrgent() const;
    bool GetStarting() const;

    protected:
    ApplicationManager const &manager_;
    glib::Object<BamfView> bamf_view_;
    glib::SignalManager signals_;
};

class WindowBase : public ::unity::ApplicationWindow, public View
{
    protected:
    WindowBase(ApplicationManager const &manager, glib::Object<BamfView> const &window);

    public:
    bool Focus() const override;

    bool operator==(unity::ApplicationWindow const &other) const override
    {
        return static_cast<WindowBase const *>(this)->bamf_view_
               == static_cast<WindowBase const &>(other).bamf_view_;
    }
    bool operator!=(unity::ApplicationWindow const &other) const override
    { return !(operator==(other)); }
};

// NOTE: Can't use unsigned long as a type as there is a #define for unsigned long to some integer
// value.
class AppWindow : public WindowBase
{
    public:
    AppWindow(ApplicationManager const &manager, glib::Object<BamfWindow> const &window);
    AppWindow(ApplicationManager const &manager, glib::Object<BamfView> const &window);

    WindowType type() const override;
    unsigned long window_id() const override;
    std::shared_ptr<Application> application() const override;
    void Quit() const override;

    private:
    int GetMonitor() const;
    bool GetMaximized() const;

    glib::Object<BamfWindow> bamf_window_;
};

class Tab : public WindowBase
{
    public:
    Tab(ApplicationManager const &manager, glib::Object<BamfTab> const &tab);
    Tab(ApplicationManager const &manager, glib::Object<BamfView> const &tab);

    WindowType type() const override;
    unsigned long window_id() const override;
    std::shared_ptr<Application> application() const override;
    bool Focus() const override;
    void Quit() const override;

    private:
    glib::Object<BamfTab> bamf_tab_;
};

class Application : public ::unity::desktop::Application, public View
{
    public:
    Application(ApplicationManager const &manager, glib::Object<BamfApplication> const &app);
    Application(ApplicationManager const &manager, glib::Object<BamfView> const &app);

    virtual AppType type() const;

    virtual std::vector<std::shared_ptr<ApplicationWindow> > const &GetWindows() const;
    virtual bool OwnsWindow(unsigned long window_id) const;

    virtual std::vector<std::string> GetSupportedMimeTypes() const;

    virtual std::shared_ptr<ApplicationWindow> GetFocusableWindow() const;
    virtual void Focus(bool show_on_visible, int monitor) const;

    virtual void Quit() const;

    virtual bool CreateLocalDesktopFile() const;

    virtual std::string repr() const;

    bool operator==(unity::Application const &other) const override
    {
        return static_cast<Application const *>(this)->bamf_app_
               == static_cast<Application const &>(other).bamf_app_;
    }
    bool operator!=(unity::Application const &other) const override
    { return !(operator==(other)); }

    private: // Property getters and setters
    std::string GetDesktopFile() const;

    bool GetSeen() const;
    bool SetSeen(bool param);

    bool GetSticky() const;
    bool SetSticky(bool param);

    void UpdateWindows();

    private:
    glib::Object< ::BamfApplication> bamf_app_;
    std::vector<std::shared_ptr<ApplicationWindow> > windows_;
    glib::SignalManager signals_;
    std::string type_;
};

class Manager : public ::unity::ApplicationManager
{
    public:
    Manager();
    ~Manager();

    std::shared_ptr<Application> GetUnityApplication() const override;
    std::shared_ptr<Application> GetActiveApplication() const override;
    std::shared_ptr<ApplicationWindow> GetActiveWindow() const override;
    std::shared_ptr<Application>
    GetApplicationForDesktopFile(std::string const &desktop_file) const override;
    std::vector<std::shared_ptr<Application> > GetRunningApplications() const override;
    std::vector<std::shared_ptr<ApplicationWindow> > GetWindowsForMonitor(int monitor
                                                                          = -1) const override;
    std::shared_ptr<Application> GetApplicationForWindow(unsigned long xid) const override;
    std::shared_ptr<ApplicationWindow> GetWindowForId(unsigned long xid) const override;

    std::shared_ptr<Application> EnsureApplication(BamfView *) const;
    std::shared_ptr<ApplicationWindow> EnsureWindow(BamfView *) const;

    void FocusWindowGroup(std::vector<std::shared_ptr<ApplicationWindow> > const &,
                          bool show_on_visible, int monitor) const;

    private:
    void OnViewOpened(BamfMatcher *matcher, BamfView *view);
    void OnViewClosed(BamfMatcher *matcher, BamfView *view);

    private:
    glib::Object<BamfMatcher> matcher_;
    glib::SignalManager signals_;
};

} // namespace bamf
} // namespace unity

#endif // UNITYSHARED_APPLICATION_MANAGER_H
