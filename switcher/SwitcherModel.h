/*
 * Copyright (C) 2011-2012 Canonical Ltd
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
 */

#ifndef SWITCHERMODEL_H
#define SWITCHERMODEL_H

#include "NuxCore/ModernSignals.h"
#include "launcher/LauncherIcon.h"

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

namespace unity::switcher
{

/**
 * Two-level iterable model of running applications and their windows for the
 * Unity 7 Alt+Tab Switcher.
 *
 * Modernized C++23 port: zero sigc++, zero GLib/Boost, zero X11/Compiz.
 */
class SwitcherModel
{
    public:
    using Ptr              = std::shared_ptr<SwitcherModel>;
    using Applications     = std::vector<launcher::LauncherIcon::Ptr>;
    using iterator         = Applications::iterator;
    using const_iterator   = Applications::const_iterator;
    using reverse_iterator = Applications::reverse_iterator;

    explicit SwitcherModel(Applications apps = {}, bool sort_by_active = true);
    ~SwitcherModel() = default;

    SwitcherModel(SwitcherModel const &)            = delete;
    SwitcherModel &operator=(SwitcherModel const &) = delete;

    void SetApplications(Applications apps, bool sort_by_active = true);
    void Clear();

    void AddIcon(launcher::LauncherIcon::Ptr const &icon);
    void RemoveIcon(launcher::LauncherIcon::Ptr const &icon);

    [[nodiscard]] iterator begin() { return applications_.begin(); }
    [[nodiscard]] iterator end() { return applications_.end(); }
    [[nodiscard]] const_iterator begin() const { return applications_.begin(); }
    [[nodiscard]] const_iterator end() const { return applications_.end(); }
    [[nodiscard]] reverse_iterator rbegin() { return applications_.rbegin(); }
    [[nodiscard]] reverse_iterator rend() { return applications_.rend(); }

    [[nodiscard]] std::size_t Size() const { return applications_.size(); }
    [[nodiscard]] bool Empty() const { return applications_.empty(); }
    [[nodiscard]] launcher::LauncherIcon::Ptr at(std::size_t index) const;

    [[nodiscard]] launcher::LauncherIcon::Ptr Selection() const;
    [[nodiscard]] int SelectionIndex() const { return static_cast<int>(index_); }
    [[nodiscard]] bool SelectionIsActive() const;

    [[nodiscard]] launcher::LauncherIcon::Ptr LastSelection() const;
    [[nodiscard]] int LastSelectionIndex() const { return static_cast<int>(last_index_); }

    [[nodiscard]] std::vector<uint64_t> SelectionWindows() const;
    [[nodiscard]] uint64_t DetailSelectionWindow() const;

    void Next();
    void Prev();

    void NextDetail();
    void PrevDetail();

    void SetDetailSelection(bool detail);
    [[nodiscard]] bool IsDetailSelection() const { return detail_selection_; }
    [[nodiscard]] std::size_t DetailSelectionIndex() const { return detail_selection_index_; }

    void Select(launcher::LauncherIcon::Ptr const &selection);
    void Select(std::size_t index);

    nux::SimpleSignal<void(launcher::LauncherIcon::Ptr const &)> selection_changed;
    nux::SimpleSignal<void(bool)> detail_selection_changed;
    nux::SimpleSignal<void(std::size_t)> detail_selection_index_changed;
    nux::SimpleSignal<void()> updated;

    private:
    void NextIndex();
    void PrevIndex();
    void UnsetDetailSelection();

    Applications applications_;
    std::size_t index_                  = 0;
    std::size_t last_index_             = 0;
    bool detail_selection_              = false;
    std::size_t detail_selection_index_ = 0;
};

} // namespace unity::switcher

#endif // SWITCHERMODEL_H
