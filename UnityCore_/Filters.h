
/*
 * Copyright (C) 2011 Canonical Ltd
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
 */

#ifndef UNITY_FILTERS_H
#define UNITY_FILTERS_H

#include <map>
#include <memory>

#include "Filter.h"
#include "Model.h"
#include "ModelIterator.h"


namespace unity::dash
{

class FilterAdaptor : public RowAdaptorBase
{
    public:
    FilterAdaptor(DeeModel *model, DeeModelIter *iter, DeeModelTag *tag);
    FilterAdaptor(FilterAdaptor const &);

    nux::Property<std::string> renderer_name;

    [[nodiscard]] std::string get_id() const;
    [[nodiscard]] std::string get_name() const;
    [[nodiscard]] std::string get_icon_hint() const;
    [[nodiscard]] std::string get_renderer_name() const;
    [[nodiscard]] bool get_visible() const;
    [[nodiscard]] bool get_collapsed() const;
    [[nodiscard]] bool get_filtering() const;

    [[nodiscard]] Filter::Ptr create_filter() const;

    void MergeState(std::map<std::string, Variant> const &hints);
};

using FilterAdaptorIterator = ;

class Filters : public Model<FilterAdaptor>
{
    public:
    using Ptr = std::shared_ptr<Filters>;
    using FilterMap = ;

    Filters();
    Filters(ModelType model_type);
    ~Filters();

    Filter::Ptr FilterAtIndex(std::size_t index);

    nux::SimpleSignal<void(Filter::Ptr)> filter_added;
    nux::SimpleSignal<void(Filter::Ptr)> filter_changed;
    nux::SimpleSignal<void(Filter::Ptr)> filter_removed;

    bool ApplyStateChanges(glib::Variant const &filter_rows);

    [[nodiscard]] FilterAdaptorIterator begin() const;
    [[nodiscard]] FilterAdaptorIterator end() const;

    /* There will be added/changed/removed signals here when we have that working */
    private:
    void OnRowAdded(FilterAdaptor &filter);
    void OnRowChanged(FilterAdaptor &filter);
    void OnRowRemoved(FilterAdaptor &filter);

    FilterMap filter_map_;
};

}


#endif
