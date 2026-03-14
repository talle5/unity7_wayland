/*
 * Copyright (C) 2011 Canonical Ltd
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
 * Authored by: Mikkel Kamstrup Erlandsen <mikkel.kamstrup@canonical.com>
 */

#ifndef LAUNCHER_ENTRY_REMOTE_H
#define LAUNCHER_ENTRY_REMOTE_H

#include "unity-shared/Introspectable.h"
#include <UnityCore/GLibWrapper.h>
#include <glib.h>
#include <memory>


namespace unity
{
/**
 * Instances of this class mirrors the remote metadata for a laucnher entry
 * exposed by an application via the com.canonical.Unity.LauncherEntry DBus API.
 *
 * You do not create instances of LauncherEntryRemote yourself. Instead they
 * are created and managed dynamically by a LauncherEntryRemoteModel.
 */
class LauncherEntryRemote: public unity::debug::Introspectable
{
    public:
    using Ptr = std::shared_ptr<LauncherEntryRemote>;

    LauncherEntryRemote(std::string const &dbus_name, GVariant *val);

    [[nodiscard]] std::string const &AppUri() const;
    [[nodiscard]] std::string const &DBusName() const;
    [[nodiscard]] std::string const &Emblem() const;
    [[nodiscard]] int32_t Count() const;
    [[nodiscard]] double Progress() const;
    // glib::Object<DbusmenuClient> const& Quicklist() const;

    [[nodiscard]] bool EmblemVisible() const;
    [[nodiscard]] bool CountVisible() const;
    [[nodiscard]] bool ProgressVisible() const;
    [[nodiscard]] bool Urgent() const;

    /// Update this instance using details from another:
    void Update(LauncherEntryRemote::Ptr const &other);
    /// Update this instance from a GVariant property iterator.
    void Update(GVariantIter * prop_iter);
    /// Set a new DBus name. This destroys the current quicklist.
    void SetDBusName(std::string const &dbus_name);

    // from Introspectable:
    [[nodiscard]] std::string GetName() const;
    void AddProperties(debug::IntrospectionData &);

    nux::SimpleSignal<void(LauncherEntryRemote * (std::string))>
        dbus_name_changed; // gives the old name as arg
    nux::SimpleSignal<void(LauncherEntryRemote *)> emblem_changed;
    nux::SimpleSignal<void(LauncherEntryRemote *)> count_changed;
    nux::SimpleSignal<void(LauncherEntryRemote *)> progress_changed;
    nux::SimpleSignal<void(LauncherEntryRemote *)> quicklist_changed;

    nux::SimpleSignal<void(LauncherEntryRemote *)> emblem_visible_changed;
    nux::SimpleSignal<void(LauncherEntryRemote *)> count_visible_changed;
    nux::SimpleSignal<void(LauncherEntryRemote *)> progress_visible_changed;
    nux::SimpleSignal<void(LauncherEntryRemote *)> urgent_changed;

    private:
    std::string _dbus_name;

    std::string _app_uri;
    std::string _emblem;
    int32_t _count;
    double _progress;

    std::string _quicklist_dbus_path;
    // glib::Object<DbusmenuClient> _quicklist;

    bool _emblem_visible;
    bool _count_visible;
    bool _progress_visible;
    bool _urgent;

    void SetEmblem(std::string const &emblem);
    void SetCount(int32_t count);
    void SetProgress(double progress);
    void SetQuicklistPath(std::string const &dbus_path);
    // void SetQuicklist(DbusmenuClient* quicklist);
    void SetEmblemVisible(bool visible);
    void SetCountVisible(bool visible);
    void SetProgressVisible(bool visible);
    void SetUrgent(bool urgent);
};
} // namespace
#endif // LAUNCHER_ENTRY_REMOTE_H
