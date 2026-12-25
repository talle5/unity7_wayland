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

#include "SwitcherModel.h"

#include <algorithm>

namespace unity::switcher {

SwitcherModel::SwitcherModel(Applications apps, bool sort_by_active) {
    SetApplications(std::move(apps), sort_by_active);
}

void SwitcherModel::SetApplications(Applications apps, bool sort_by_active) {
    applications_.clear();
    applications_.reserve(apps.size());

    for (auto& icon : apps) {
        if (icon) {
            applications_.push_back(std::move(icon));
        }
    }

    if (sort_by_active) {
        std::stable_sort(
            applications_.begin(), applications_.end(),
            [](launcher::LauncherIcon::Ptr const& a, launcher::LauncherIcon::Ptr const& b) {
                if (a->IsActive() != b->IsActive()) {
                    return a->IsActive();
                }
                if (a->IsRunning() != b->IsRunning()) {
                    return a->IsRunning();
                }
                return a->SortPriority() < b->SortPriority();
            });
    }

    index_ = 0;
    if (updated)
        updated();
}

void SwitcherModel::Clear() {
    applications_.clear();
    index_ = 0;
    if (updated)
        updated();
}

void SwitcherModel::AddIcon(launcher::LauncherIcon::Ptr const& icon) {
    if (!icon ||
        std::find(applications_.begin(), applications_.end(), icon) != applications_.end()) {
        return;
    }
    applications_.push_back(icon);
    if (updated)
        updated();
}

void SwitcherModel::RemoveIcon(launcher::LauncherIcon::Ptr const& icon) {
    auto it = std::find(applications_.begin(), applications_.end(), icon);
    if (it == applications_.end()) {
        return;
    }

    std::size_t const removed_idx =
        static_cast<std::size_t>(std::distance(applications_.begin(), it));
    applications_.erase(it);

    if (applications_.empty()) {
        index_ = 0;
    } else if (removed_idx <= index_ && index_ > 0) {
        --index_;
    }

    if (updated)
        updated();
}

launcher::LauncherIcon::Ptr SwitcherModel::at(std::size_t index) const {
    return (index < applications_.size()) ? applications_[index] : nullptr;
}

launcher::LauncherIcon::Ptr SwitcherModel::Selection() const {
    return (index_ < applications_.size()) ? applications_[index_] : nullptr;
}

std::vector<uint64_t> SwitcherModel::SelectionWindows() const {
    auto const sel = Selection();
    return sel ? sel->GetWindowIds() : std::vector<uint64_t>{};
}

void SwitcherModel::NextIndex() {
    if (!applications_.empty()) {
        index_ = (index_ + 1) % applications_.size();
    }
}

void SwitcherModel::PrevIndex() {
    if (!applications_.empty()) {
        index_ = (index_ == 0) ? (applications_.size() - 1) : (index_ - 1);
    }
}

void SwitcherModel::Next() {
    if (applications_.empty()) {
        return;
    }
    NextIndex();
    if (selection_changed)
        selection_changed(Selection());
}

void SwitcherModel::Prev() {
    if (applications_.empty()) {
        return;
    }
    PrevIndex();
    if (selection_changed)
        selection_changed(Selection());
}

void SwitcherModel::Select(launcher::LauncherIcon::Ptr const& selection) {
    auto it = std::find(applications_.begin(), applications_.end(), selection);
    if (it != applications_.end()) {
        Select(static_cast<std::size_t>(std::distance(applications_.begin(), it)));
    }
}

void SwitcherModel::Select(std::size_t index) {
    if (applications_.empty() || index >= applications_.size() || index == index_) {
        return;
    }
    index_ = index;
    if (selection_changed)
        selection_changed(Selection());
}

}  // namespace unity::switcher
