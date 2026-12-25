/*
 * Copyright (C) 2010-2012 Canonical Ltd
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
 *              Marco Trevisan
 * <marco.trevisan@canonical.com>
 */

#include "LauncherModel.h"

#include <algorithm>

namespace unity::launcher {

bool LauncherModel::IconShouldShelf(std::shared_ptr<LauncherIcon> const& icon) const {
    return icon->GetPosition() == LauncherIcon::Position::END;
}

bool LauncherModel::CompareIcons(std::shared_ptr<LauncherIcon> const& first,
                                 std::shared_ptr<LauncherIcon> const& second) {
    if (first->GetPosition() < second->GetPosition())
        return true;
    if (first->GetPosition() > second->GetPosition())
        return false;

    return first->SortPriority() < second->SortPriority();
}

void LauncherModel::PopulatePart(iterator begin, iterator end) {
    std::shared_ptr<LauncherIcon> prev_icon;

    for (auto it = begin; it != end; ++it) {
        auto const& icon = *it;
        _inner.push_back(icon);

        if (prev_icon && icon->SortPriority() < prev_icon->SortPriority()) {
            icon->SetSortPriority(prev_icon->SortPriority() + 1);
        }

        prev_icon = icon;
    }
}

bool LauncherModel::Populate() {
    Base copy = _inner;
    _inner.clear();
    PopulatePart(main_begin(), main_end());
    PopulatePart(_inner_shelf.begin(), _inner_shelf.end());

    return copy.size() == _inner.size() && !std::equal(begin(), end(), copy.begin());
}

void LauncherModel::AddIcon(std::shared_ptr<LauncherIcon> const& icon) {
    if (!icon || std::find(begin(), end(), icon) != end())
        return;

    if (IconShouldShelf(icon))
        _inner_shelf.push_back(icon);
    else
        _inner_main.push_back(icon);

    Sort();
    if (icon_added)
        icon_added(icon);
}

void LauncherModel::RemoveIcon(std::shared_ptr<LauncherIcon> const& icon) {
    std::erase(_inner_shelf, icon);
    std::erase(_inner_main, icon);

    std::size_t const size = _inner.size();
    std::erase(_inner, icon);

    if (size != _inner.size() && icon_removed) {
        icon_removed(icon);
    }
}

void LauncherModel::Sort() {
    std::stable_sort(_inner_shelf.begin(), _inner_shelf.end(), &LauncherModel::CompareIcons);
    std::stable_sort(_inner_main.begin(), _inner_main.end(), &LauncherModel::CompareIcons);

    if (Populate() && order_changed) {
        order_changed();
    }
}

LauncherModel::iterator LauncherModel::begin() {
    return _inner.begin();
}
LauncherModel::iterator LauncherModel::end() {
    return _inner.end();
}

LauncherModel::iterator LauncherModel::main_begin() {
    return _inner_main.begin();
}
LauncherModel::iterator LauncherModel::main_end() {
    return _inner_main.end();
}

LauncherModel::reverse_iterator LauncherModel::shelf_rbegin() {
    return _inner_shelf.rbegin();
}
LauncherModel::reverse_iterator LauncherModel::shelf_rend() {
    return _inner_shelf.rend();
}

}  // namespace unity::launcher
