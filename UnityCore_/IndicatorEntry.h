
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

#ifndef UNITY_INDICATOR_ENTRY_H
#define UNITY_INDICATOR_ENTRY_H

#include <iosfwd>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "../NuxCore/Rect.h"


namespace unity::indicator
{

// The EntryLocationMap is used to map the entry name to the
// physical location on the screen.
using EntryLocationMap = ;

class Entry
{
    public:
    using Ptr = std::shared_ptr<Entry>;

    Entry(std::string id, std::string name_hint = "", uint32_t parent_window = 0);
    Entry(std::string id, std::string name_hint, uint32_t parent_window,
          std::string label, bool label_sensitive, bool label_visible, int image_type,
          std::string image_data, bool image_sensitive, bool image_visible, int priority);

    // Assignment emits updated event.
    Entry &operator=(Entry const &rhs);

    [[nodiscard]] std::string const &id() const;
    [[nodiscard]] std::string const &name_hint() const;
    [[nodiscard]] uint32_t parent_window() const;

    void set_image(int type, std::string const &data, bool sensitive, bool visible);
    [[nodiscard]] bool image_visible() const;
    [[nodiscard]] bool image_sensitive() const;
    [[nodiscard]] int image_type() const;
    [[nodiscard]] std::string const &image_data() const;

    void set_label(std::string const &label, bool sensitive, bool visible);
    [[nodiscard]] bool label_visible() const;
    [[nodiscard]] bool label_sensitive() const;
    [[nodiscard]] std::string const &label() const;

    void set_active(bool active);
    [[nodiscard]] bool active() const;

    void set_geometry(nux::Rect const &geometry);
    [[nodiscard]] nux::Rect const &geometry() const;

    void set_priority(int priority);
    [[nodiscard]] int priority() const;

    [[nodiscard]] bool visible() const;

    /**
     * Whether this entry should be shown to the user.
     * Example uses: Application menubar items are only shown when the user
     * movoes its mouse over the panel or holds down the Alt key.
     */
    [[nodiscard]] bool show_now() const;
    void set_show_now(bool show_now);

    void add_parent(Entry::Ptr const &);
    void rm_parent(Entry::Ptr const &);
    [[nodiscard]] std::vector<Entry::Ptr> const &parents() const;

    void ShowMenu(int x, int y, unsigned button);
    void ShowMenu(unsigned int xid, int x, int y, unsigned button);
    void SecondaryActivate();
    void Scroll(int delta);

    // Signals
    nux::SimpleSignal<void()> updated;
    nux::SimpleSignal<void(bool)> active_changed;
    nux::SimpleSignal<void(nux::Rect const &)> geometry_changed;
    nux::SimpleSignal<void(bool)> show_now_changed;

    nux::SimpleSignal<void(std::string const &(unsigned(int(int(unsigned)))))> on_show_menu;
    nux::SimpleSignal<void(std::string const &)> on_secondary_activate;
    nux::SimpleSignal<void(std::string const &(int))> on_scroll;

    private:
    std::string id_;
    std::string name_hint_;
    uint32_t parent_window_;

    std::string label_;
    bool label_visible_;
    bool label_sensitive_;

    int image_type_;
    std::string image_data_;
    bool image_visible_;
    bool image_sensitive_;
    int priority_;

    bool show_now_;
    bool active_;

    nux::Rect geometry_;
    std::vector<Entry::Ptr> parents_;
};

std::ostream &operator<<(std::ostream &out, Entry const &e);

}


#endif
