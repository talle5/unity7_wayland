/*
 * Copyright (C) 2011-2012 Canonical Ltd
 *
 * This program is free software: you can redistribute it
 * and/or modify it under the terms of the GNU General
 * Public License version 3 as published by the Free
 * Software Foundation.
 *
 * This program is distributed in the hope that it will be
 * useful, but WITHOUT ANY WARRANTY; without even the
 * implied warranty of MERCHANTABILITY or FITNESS FOR A
 * PARTICULAR PURPOSE.  See the GNU General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program.  If not, see
 * <http://www.gnu.org/licenses/>.
 *
 * Authored by: Jason Smith <jason.smith@canonical.com>
 */

#ifndef SWITCHERMODEL_H
#define SWITCHERMODEL_H

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

#include "launcher/LauncherIcon.h"

namespace unity::switcher {

/**
 * Two-level iterable model of running applications
 * and their windows for the Unity 7 Alt+Tab Switcher.
 *
 * Modernized C++23 port: zero sigc++, zero
 * GLib/Boost, zero X11/Compiz.
 */
class SwitcherModel {
public:
    using Ptr = std::shared_ptr<SwitcherModel>;
    using Applications = std::vector<launcher::LauncherIcon::Ptr>;
    using iterator = Applications::iterator;
    using const_iterator = Applications::const_iterator;
    using reverse_iterator = Applications::reverse_iterator;

    explicit SwitcherModel(Applications apps = {}, bool sort_by_active = true);
    ~SwitcherModel() = default;

    SwitcherModel(SwitcherModel const&) = delete;
    SwitcherModel& operator=(SwitcherModel const&) = delete;

    void SetApplications(Applications apps, bool sort_by_active = true);
    void Clear();

    void AddIcon(launcher::LauncherIcon::Ptr const& icon);
    void RemoveIcon(launcher::LauncherIcon::Ptr const& icon);

    [[nodiscard]] iterator begin() {
        return applications_.begin();
    }
    [[nodiscard]] iterator end() {
        return applications_.end();
    }
    [[nodiscard]] const_iterator begin() const {
        return applications_.begin();
    }
    [[nodiscard]] const_iterator end() const {
        return applications_.end();
    }
    [[nodiscard]] reverse_iterator rbegin() {
        return applications_.rbegin();
    }
    [[nodiscard]] reverse_iterator rend() {
        return applications_.rend();
    }

    [[nodiscard]] std::size_t Size() const {
        return applications_.size();
    }
    [[nodiscard]] bool Empty() const {
        return applications_.empty();
    }
    [[nodiscard]] launcher::LauncherIcon::Ptr at(std::size_t index) const;

    [[nodiscard]] launcher::LauncherIcon::Ptr Selection() const;
    [[nodiscard]] int SelectionIndex() const {
        return static_cast<int>(index_);
    }
    [[nodiscard]] std::vector<uint64_t> SelectionWindows() const;

    void Next();
    void Prev();

    void Select(launcher::LauncherIcon::Ptr const& selection);
    void Select(std::size_t index);

    std::function<void(launcher::LauncherIcon::Ptr const&)> selection_changed;
    std::function<void()> updated;

private:
    void NextIndex();
    void PrevIndex();

    Applications applications_;
    std::size_t index_ = 0;
};

}  // namespace unity::switcher

#endif  // SWITCHERMODEL_H
