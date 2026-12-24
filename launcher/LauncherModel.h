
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

#include <list>
#include <string>
#include <vector>

#include "LauncherIcon.h"
#include "NuxCore/ModernSignals.h"

namespace unity::launcher
{

class LauncherModel
{
    public:
    typedef std::shared_ptr<LauncherModel> Ptr;
    typedef std::vector<std::shared_ptr<LauncherIcon> > Base;
    typedef Base::iterator iterator;
    typedef Base::const_iterator const_iterator;
    typedef Base::reverse_iterator reverse_iterator;
    typedef Base::reverse_iterator const_reverse_iterator;

    LauncherModel();

    void AddIcon(std::shared_ptr<LauncherIcon> const &icon);
    void RemoveIcon(std::shared_ptr<LauncherIcon> const &icon);
    void Save();
    void Sort();
    [[nodiscard]] int Size() const;

    [[nodiscard]] bool IconHasSister(std::shared_ptr<LauncherIcon> const &icon) const;
    [[nodiscard]] int IconIndex(std::shared_ptr<LauncherIcon> const &icon) const;

    void ReorderAfter(std::shared_ptr<LauncherIcon> const &icon,
                      std::shared_ptr<LauncherIcon> const &other);
    void ReorderBefore(std::shared_ptr<LauncherIcon> const &icon,
                       std::shared_ptr<LauncherIcon> const &other, bool animate);
    void ReorderSmart(std::shared_ptr<LauncherIcon> const &icon,
                      std::shared_ptr<LauncherIcon> const &other, bool animate);

    [[nodiscard]] std::shared_ptr<LauncherIcon> const &Selection() const;
    [[nodiscard]] int SelectionIndex() const;
    void SetSelection(int selection);
    void SelectNext();
    void SelectPrevious();

    std::shared_ptr<LauncherIcon> GetClosestIcon(std::shared_ptr<LauncherIcon> const &icon,
                                                 bool &is_before) const;

    iterator begin();
    iterator end();
    iterator at(int index);
    reverse_iterator rbegin();
    reverse_iterator rend();

    iterator main_begin();
    iterator main_end();
    reverse_iterator main_rbegin();
    reverse_iterator main_rend();

    iterator shelf_begin();
    iterator shelf_end();
    reverse_iterator shelf_rbegin();
    reverse_iterator shelf_rend();

    nux::SimpleSignal<void(std::shared_ptr<LauncherIcon> const &)> icon_added;
    nux::SimpleSignal<void(std::shared_ptr<LauncherIcon> const &)> icon_removed;
    nux::SimpleSignal<void(std::shared_ptr<LauncherIcon> const &)> selection_changed;
    nux::SimpleSignal<void()> order_changed;
    nux::SimpleSignal<void()> saved;

    protected:
    // Introspectable methods
    [[nodiscard]] std::string GetName() const;

    private:
    Base _inner;
    Base _inner_shelf;
    Base _inner_main;
    int selection_{0};

    bool Populate();
    void PopulatePart(iterator begin, iterator end);
    void OnIconRemove(std::shared_ptr<LauncherIcon> const &icon);
    [[nodiscard]] bool IconShouldShelf(std::shared_ptr<LauncherIcon> const &icon) const;
    static bool CompareIcons(std::shared_ptr<LauncherIcon> const &first,
                             std::shared_ptr<LauncherIcon> const &second);

    /* Template Methods */
    public:
    template <class T> std::list<std::shared_ptr<LauncherIcon> > GetSublist()
    {
        std::list<std::shared_ptr<LauncherIcon> > result;

        for (auto &it : *this) {
            result.push_back(it);
        }

        return result;
    }
};

}

#endif // LAUNCHERMODEL_H
