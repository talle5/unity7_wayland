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

#include "SwitcherModel.h"
#include <algorithm>

namespace unity::switcher
{

SwitcherModel::SwitcherModel(Applications apps, bool sort_by_active)
{
    SetApplications(std::move(apps), sort_by_active);
}

void SwitcherModel::SetApplications(Applications apps, bool sort_by_active)
{
    applications_.clear();
    applications_.reserve(apps.size());

    for (auto &icon : apps) {
        if (icon) {
            applications_.push_back(std::move(icon));
        }
    }

    if (sort_by_active) {
        std::stable_sort(
            applications_.begin(), applications_.end(),
            [](launcher::LauncherIcon::Ptr const &a, launcher::LauncherIcon::Ptr const &b) {
                if (a->IsActive() != b->IsActive()) {
                    return a->IsActive();
                }
                if (a->IsRunning() != b->IsRunning()) {
                    return a->IsRunning();
                }
                return a->SortPriority() < b->SortPriority();
            });
    }

    index_                  = 0;
    last_index_             = 0;
    detail_selection_       = false;
    detail_selection_index_ = 0;

    updated.emit();
}

void SwitcherModel::Clear()
{
    applications_.clear();
    index_                  = 0;
    last_index_             = 0;
    detail_selection_       = false;
    detail_selection_index_ = 0;
    updated.emit();
}

void SwitcherModel::AddIcon(launcher::LauncherIcon::Ptr const &icon)
{
    if (!icon) {
        return;
    }
    if (std::find(applications_.begin(), applications_.end(), icon) != applications_.end()) {
        return;
    }
    applications_.push_back(icon);
    updated.emit();
}

void SwitcherModel::RemoveIcon(launcher::LauncherIcon::Ptr const &icon)
{
    auto it = std::find(applications_.begin(), applications_.end(), icon);
    if (it == applications_.end()) {
        return;
    }

    std::size_t const removed_idx = static_cast<std::size_t>(std::distance(applications_.begin(), it));
    applications_.erase(it);

    if (applications_.empty()) {
        index_      = 0;
        last_index_ = 0;
    } else if (removed_idx <= index_ && index_ > 0) {
        --index_;
    }
    if (last_index_ >= applications_.size()) {
        last_index_ = 0;
    }

    UnsetDetailSelection();
    updated.emit();
}

launcher::LauncherIcon::Ptr SwitcherModel::at(std::size_t index) const
{
    if (index >= applications_.size()) {
        return nullptr;
    }
    return applications_[index];
}

launcher::LauncherIcon::Ptr SwitcherModel::Selection() const
{
    if (applications_.empty() || index_ >= applications_.size()) {
        return nullptr;
    }
    return applications_[index_];
}

bool SwitcherModel::SelectionIsActive() const
{
    auto const sel = Selection();
    return sel && sel->IsActive();
}

launcher::LauncherIcon::Ptr SwitcherModel::LastSelection() const
{
    if (applications_.empty() || last_index_ >= applications_.size()) {
        return nullptr;
    }
    return applications_[last_index_];
}

std::vector<uint64_t> SwitcherModel::SelectionWindows() const
{
    auto const sel = Selection();
    if (!sel) {
        return {};
    }
    return sel->GetWindowIds();
}

uint64_t SwitcherModel::DetailSelectionWindow() const
{
    auto const windows = SelectionWindows();
    if (windows.empty()) {
        return 0;
    }
    std::size_t const clamped = std::min(detail_selection_index_, windows.size() - 1);
    return windows[clamped];
}

void SwitcherModel::NextIndex()
{
    if (applications_.empty()) {
        return;
    }
    last_index_ = index_;
    index_      = (index_ + 1) % applications_.size();
}

void SwitcherModel::PrevIndex()
{
    if (applications_.empty()) {
        return;
    }
    last_index_ = index_;
    index_      = (index_ == 0) ? (applications_.size() - 1) : (index_ - 1);
}

void SwitcherModel::UnsetDetailSelection()
{
    detail_selection_index_ = 0;
    if (detail_selection_) {
        detail_selection_ = false;
        detail_selection_changed.emit(false);
    }
}

void SwitcherModel::Next()
{
    if (applications_.empty()) {
        return;
    }
    UnsetDetailSelection();
    NextIndex();
    selection_changed.emit(Selection());
}

void SwitcherModel::Prev()
{
    if (applications_.empty()) {
        return;
    }
    UnsetDetailSelection();
    PrevIndex();
    selection_changed.emit(Selection());
}

void SwitcherModel::NextDetail()
{
    auto const windows = SelectionWindows();
    if (windows.size() <= 1) {
        return;
    }
    detail_selection_index_ = (detail_selection_index_ + 1) % windows.size();
    detail_selection_index_changed.emit(detail_selection_index_);
}

void SwitcherModel::PrevDetail()
{
    auto const windows = SelectionWindows();
    if (windows.size() <= 1) {
        return;
    }
    detail_selection_index_
        = (detail_selection_index_ == 0) ? (windows.size() - 1) : (detail_selection_index_ - 1);
    detail_selection_index_changed.emit(detail_selection_index_);
}

void SwitcherModel::SetDetailSelection(bool detail)
{
    if (detail_selection_ == detail) {
        return;
    }
    detail_selection_       = detail;
    detail_selection_index_ = 0;
    detail_selection_changed.emit(detail_selection_);
}

void SwitcherModel::Select(launcher::LauncherIcon::Ptr const &selection)
{
    auto it = std::find(applications_.begin(), applications_.end(), selection);
    if (it == applications_.end()) {
        return;
    }
    Select(static_cast<std::size_t>(std::distance(applications_.begin(), it)));
}

void SwitcherModel::Select(std::size_t index)
{
    if (applications_.empty() || index >= applications_.size()) {
        return;
    }
    if (index == index_) {
        return;
    }
    UnsetDetailSelection();
    last_index_ = index_;
    index_      = index;
    selection_changed.emit(Selection());
}

} // namespace unity::switcher
