/*
 * Copyright (C) 2010-2012 Canonical Ltd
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
 *              Marco Trevisan <marco.trevisan@canonical.com>
 */

#ifndef LAUNCHERMODEL_H
#define LAUNCHERMODEL_H

#include "LauncherIcon.h"
#include "NuxCore/ModernSignals.h"

#include <memory>
#include <vector>

namespace unity::launcher
{

class LauncherModel
{
public:
    using Ptr                    = std::shared_ptr<LauncherModel>;
    using Base                   = std::vector<std::shared_ptr<LauncherIcon>>;
    using iterator               = Base::iterator;
    using reverse_iterator       = Base::reverse_iterator;

    LauncherModel() = default;

    void AddIcon(std::shared_ptr<LauncherIcon> const &icon);
    void RemoveIcon(std::shared_ptr<LauncherIcon> const &icon);
    void Sort();

    iterator begin();
    iterator end();

    iterator main_begin();
    iterator main_end();

    reverse_iterator shelf_rbegin();
    reverse_iterator shelf_rend();

    nux::SimpleSignal<void(std::shared_ptr<LauncherIcon> const &)> icon_added;
    nux::SimpleSignal<void(std::shared_ptr<LauncherIcon> const &)> icon_removed;
    nux::SimpleSignal<void()> order_changed;

private:
    bool Populate();
    void PopulatePart(iterator begin, iterator end);
    [[nodiscard]] bool IconShouldShelf(std::shared_ptr<LauncherIcon> const &icon) const;
    static bool CompareIcons(std::shared_ptr<LauncherIcon> const &first,
                             std::shared_ptr<LauncherIcon> const &second);

    Base _inner;
    Base _inner_shelf;
    Base _inner_main;
};

} // namespace unity::launcher

#endif // LAUNCHERMODEL_H
