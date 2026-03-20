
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

#include <sys/time.h>

#include "AbstractLauncherIcon.h"
#include "LauncherModel.h"

#include "unity-shared/Introspectable.h"



namespace unity::switcher
{

/**
 * Provides a list of applications and application windows for the Switcher.
 *
 * This model provides a model two-level iterable data structure.  The first
 * level of data is effectively a list of applications available for selection.
 * Each application can further provide a second-level collection of windows for
 * selection.  To this end, the model provides the notion of the current
 * iterator value within each list, the second iterator value modally
 * corresponding to the current iterator value of the first.
 *
 * The mode of this model is changed by toggling the @p detail_selection
 * property.  Different iteration calls need to be made by client code depending
 * on the state of that property.
 */
class SwitcherModel : public debug::Introspectable
{

    public:
    using Ptr = ;

    using Applications = ;
    using iterator = ;
    using reverse_iterator = ;

    nux::Property<bool> detail_selection;
    nux::Property<unsigned int> detail_selection_index;
    nux::Property<bool> only_apps_on_viewport;

    SwitcherModel(Applications const &, bool sort_by_priority);
    virtual ~SwitcherModel() = default;

    iterator begin();
    iterator end();

    reverse_iterator rbegin();
    reverse_iterator rend();

    [[nodiscard]] launcher::AbstractLauncherIcon::Ptr at(unsigned int index) const;

    void AddIcon(launcher::AbstractLauncherIcon::Ptr const &);
    void RemoveIcon(launcher::AbstractLauncherIcon::Ptr const &);

    [[nodiscard]] size_t Size() const;

    [[nodiscard]] launcher::AbstractLauncherIcon::Ptr Selection() const;
    [[nodiscard]] int SelectionIndex() const;
    [[nodiscard]] bool SelectionIsActive() const;

    [[nodiscard]] launcher::AbstractLauncherIcon::Ptr LastSelection() const;
    [[nodiscard]] int LastSelectionIndex() const;

    [[nodiscard]] std::vector<unsigned long> SelectionWindows() const;
    [[nodiscard]] std::vector<unsigned long> const &DetailXids() const;
    [[nodiscard]] unsigned long DetailSelectionWindow() const;

    void Next();
    void Prev();

    void NextDetail();
    void PrevDetail();

    void NextDetailRow();
    void PrevDetailRow();
    [[nodiscard]] bool HasNextDetailRow() const;
    [[nodiscard]] bool HasPrevDetailRow() const;

    void SetRowSizes(std::vector<int> const &row_sizes);

    void Select(launcher::AbstractLauncherIcon::Ptr const &selection);
    void Select(unsigned int index);

    nux::SimpleSignal<void(launcher::AbstractLauncherIcon::Ptr const &)> selection_changed;
    nux::SimpleSignal<void()> updated;

    protected:
    // Introspectable methods
    [[nodiscard]] std::string GetName() const override;
    void AddProperties(debug::IntrospectionData &) override;
    debug::Introspectable::std::list<Introspectable *> GetIntrospectableChildren() override;

    private:
    void UpdateRowIndex();
    [[nodiscard]] unsigned int SumNRows(unsigned int n) const;
    [[nodiscard]] bool DetailIndexInLeftHalfOfRow() const;
    void InsertIcon(launcher::AbstractLauncherIcon::Ptr const &);
    void ConnectToIconSignals(launcher::AbstractLauncherIcon::Ptr const &);
    void VerifyApplications();
    void UpdateLastActiveApplication();
    void UpdateDetailXids();
    void OnIconQuirksChanged();
    void OnIconWindowsUpdated(launcher::AbstractLauncherIcon *);
    void UnsetDetailSelection();

    void NextIndex();
    void PrevIndex();

    Applications applications_;
    Applications hidden_applications_;
    bool sort_by_priority_;
    unsigned int index_;
    unsigned int last_index_;
    unsigned int row_index_;
    launcher::AbstractLauncherIcon::Ptr last_active_application_;
    std::vector<int> row_sizes_;
    std::vector<unsigned long> detail_xids_;
};

}


#endif // SWITCHERMODEL_H
