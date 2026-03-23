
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

#ifndef UNITYSHARED_APPLICATION_MANAGER_H
#define UNITYSHARED_APPLICATION_MANAGER_H

#include <memory>
#include <vector>

#include "../NuxCore/ModernSignals.h"

#include <unity-shared/WindowManager.h>

struct GdkPixbuf;

namespace unity
{

class Application;
class ApplicationManager;
class ApplicationWindow;
class ApplicationSubject;

enum class ApplicationEventType { CREATE, DELETE, ACCESS, LEAVE };

enum class AppType { NORMAL, WEBAPP, MOCK, UNKNOWN };

enum class WindowType {
    NORMAL,
    DESKTOP,
    DOCK,
    DIALOG,
    TOOLBAR,
    MENU,
    UTILITY,
    SPLASHSCREEN,
    TAB,
    MOCK,
    UNKNOWN
};

class ApplicationWindow
{
    public:
    virtual ~ApplicationWindow() = default;

    [[nodiscard]] virtual WindowType type() const         = 0;
    [[nodiscard]] virtual unsigned long window_id() const = 0;

    // It is possible for this to be null, especially in situations where
    // the application is starting up or shutting down.
    [[nodiscard]] virtual std::shared_ptr<Application> application() const = 0;
    // Returns true if we made a best effort at focusing the window, or
    // false if this was not possible for some reason (like a missing window_id).
    [[nodiscard]] virtual bool Focus() const = 0;
    // Closes the window, or the browser tab if a webapp.
    virtual void Quit() const = 0;

    virtual bool operator==(ApplicationWindow const &other) const
    { return (window_id() == other.window_id()); }

    virtual bool operator!=(ApplicationWindow const &other) const { return !(operator==(other)); }

    nux::Property<int> monitor;

    nux::Property<std::string> title;
    nux::Property<std::string> icon;

    nux::Property<bool> visible;
    nux::Property<bool> active;
    nux::Property<bool> urgent;
    nux::Property<bool> maximized;

    nux::SimpleSignal<void()> closed;
};

class Application
{
    public:
    virtual ~Application() = default;

    [[nodiscard]] virtual AppType type() const = 0;

    // A string representation of the object.
    [[nodiscard]] virtual std::string repr() const = 0;

    [[nodiscard]] virtual std::vector<std::shared_ptr<ApplicationWindow> > const &
    GetWindows() const                                                   = 0;
    [[nodiscard]] virtual bool OwnsWindow(unsigned long window_id) const = 0;

    [[nodiscard]] virtual std::vector<std::string> GetSupportedMimeTypes() const = 0;

    [[nodiscard]] virtual std::shared_ptr<ApplicationWindow> GetFocusableWindow() const = 0;
    virtual void Focus(bool show_on_visible, int monitor) const                         = 0;
    // Calls quit on all the Windows for this application.
    virtual void Quit() const = 0;

    [[nodiscard]] virtual bool CreateLocalDesktopFile() const = 0;

    virtual void LogEvent(ApplicationEventType, std::shared_ptr<ApplicationSubject> const &) const
        = 0;

    [[nodiscard]] virtual std::string desktop_id() const = 0;

    virtual bool operator==(Application const &other) const
    { return (!desktop_id().empty() && (desktop_id() == other.desktop_id())); }

    virtual bool operator!=(Application const &other) const { return !(operator==(other)); }

    nux::Property<std::string> desktop_file;
    nux::Property<std::string> title;
    nux::Property<std::string> icon;

    // Considering using a property for the "unity-seen" quark
    nux::Property<bool> seen;
    nux::Property<bool> sticky;

    nux::Property<bool> visible;
    nux::Property<bool> active;
    nux::Property<bool> running;
    nux::Property<bool> urgent;
    nux::Property<bool> starting;

    nux::SimpleSignal<void()> closed;

    nux::SimpleSignal<void(std::shared_ptr<ApplicationWindow> const &)> window_opened;
    nux::SimpleSignal<void(std::shared_ptr<ApplicationWindow> const &)> window_moved;
    nux::SimpleSignal<void(std::shared_ptr<ApplicationWindow> const &)> window_closed;
};

class ApplicationSubject
{
    public:
    virtual ~ApplicationSubject() = default;

    nux::Property<std::string> uri;
    nux::Property<std::string> origin;
    nux::Property<std::string> text;
    nux::Property<std::string> storage;
    nux::Property<std::string> current_uri;
    nux::Property<std::string> current_origin;
    nux::Property<std::string> mimetype;
    nux::Property<std::string> interpretation;
    nux::Property<std::string> manifestation;

    bool operator==(ApplicationSubject const &other) const
    {
        return uri() == other.uri() && origin() == other.origin() && text() == other.text()
               && storage() == other.storage() && current_uri() == other.current_uri()
               && current_origin() == other.current_origin() && mimetype() == other.mimetype()
               && interpretation() == other.interpretation()
               && manifestation() == other.manifestation();
    }

    bool operator!=(ApplicationSubject const &other) const { return !(operator==(other)); }
};

class ApplicationManager
{
    public:
    virtual ~ApplicationManager() = default;

    static ApplicationManager &Default();

    [[nodiscard]] virtual std::shared_ptr<Application> GetUnityApplication() const   = 0;
    [[nodiscard]] virtual std::shared_ptr<Application> GetActiveApplication() const  = 0;
    [[nodiscard]] virtual std::shared_ptr<ApplicationWindow> GetActiveWindow() const = 0;
    [[nodiscard]] virtual std::shared_ptr<Application>
    GetApplicationForDesktopFile(std::string const &desktop_file) const = 0;
    [[nodiscard]] virtual std::vector<std::shared_ptr<Application> > GetRunningApplications() const
        = 0;
    [[nodiscard]] virtual std::vector<std::shared_ptr<ApplicationWindow> >
    GetWindowsForMonitor(int monitor = -1) const = 0;
    [[nodiscard]] virtual std::shared_ptr<Application>
    GetApplicationForWindow(unsigned long xid) const = 0;
    [[nodiscard]] virtual std::shared_ptr<ApplicationWindow>
    GetWindowForId(unsigned long xid) const                                = 0;
    virtual void FocusWindowGroup(std::vector<std::shared_ptr<ApplicationWindow> > const &,
                                  bool show_on_visible, int monitor) const = 0;

    nux::SimpleSignal<void(std::shared_ptr<Application> const &)> application_started;
    nux::SimpleSignal<void(std::shared_ptr<Application> const &)> application_stopped;
    nux::SimpleSignal<void(std::shared_ptr<Application> const &)> active_application_changed;
    nux::SimpleSignal<void(std::shared_ptr<ApplicationWindow> const &)> window_opened;
    nux::SimpleSignal<void(std::shared_ptr<ApplicationWindow> const &)> window_closed;
    nux::SimpleSignal<void(std::shared_ptr<ApplicationWindow> const &)> active_window_changed;
};

bool operator==(std::shared_ptr<Application> const &, std::shared_ptr<Application> const &);
bool operator!=(std::shared_ptr<Application> const &, std::shared_ptr<Application> const &);
bool operator==(std::shared_ptr<ApplicationWindow> const &,
                std::shared_ptr<ApplicationWindow> const &);
bool operator!=(std::shared_ptr<ApplicationWindow> const &,
                std::shared_ptr<ApplicationWindow> const &);

}

#endif // UNITYSHARED_APPLICATION_MANAGER_H
