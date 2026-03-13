
/*
 * Copyright (C) 2010-2011 Canonical Ltd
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
 * Authored by: Neil Jagdish Patel <neil.patel@canonical.com>
 *              Marco Trevisan (Treviño) <mail@3v1n0.net>
 */

#ifndef UNITY_INDICATOR_H
#define UNITY_INDICATOR_H

#include <vector>

#include <sigc++/connection.h>

#include "ConnectionManager.h"
#include "IndicatorEntry.h"

namespace unity
{
namespace indicator
{

class Indicator, boost::noncopyable
{
    public:
    typedef std::shared_ptr<Indicator> Ptr;
    typedef std::vector<Entry::Ptr> Entries;

    Indicator(std::string const &name);
    virtual ~Indicator();

    std::string const &name() const;

    virtual bool IsAppmenu() const { return false; }

    virtual void Sync(Entries const &);
    Entry::Ptr GetEntry(std::string const &entry_id) const;
    Entries const &GetEntries() const;

    // Signals
    nux::SimpleSignal<void()> updated;
    nux::SimpleSignal<void(Entry::Ptr const &)> on_entry_added;
    nux::SimpleSignal<void(Entry::Ptr const &)> on_entry_removed;
    nux::SimpleSignal<void(std::string const &(unsigned(int(int(unsigned)))))> on_show_menu;
    nux::SimpleSignal<void(std::string const &)> on_secondary_activate;
    nux::SimpleSignal<void(std::string const &(int))> on_scroll;

    private:
    Entries entries_;
    std::string name_;
    std::unordered_map<Entry::Ptr, connection::Manager> entries_connections_;

    friend std::ostream &operator<<(std::ostream &out, Indicator const &i);
};

}
}

#endif // UNITY_INDICATOR_H
