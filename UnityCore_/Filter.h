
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

#ifndef UNITY_FILTER_H
#define UNITY_FILTER_H

#include "../NuxCore/ModernSignals.h"
#include <dee.h>
#include <map>
#include <memory>


#include "GLibSignal.h"
#include "Variant.h"


namespace unity::dash
{

enum FilterColumn {
    ID = 0,
    NAME,
    ICON_HINT,
    RENDERER_NAME,
    RENDERER_STATE,
    VISIBLE,
    COLLAPSED,
    FILTERING
};

class FilterOption
{
    public:
    using Ptr = std::shared_ptr<FilterOption>;

    FilterOption(std::string id_, std::string name_, std::string icon_hint_, bool active_)
        : id(id_), name(name_), icon_hint(icon_hint_), active(active_)
    {
    }
    nux::Property<std::string> id;
    nux::Property<std::string> name;
    nux::Property<std::string> icon_hint;
    nux::Property<bool> active;
};

class Filter
{
    public:
    using Ptr = std::shared_ptr<Filter>;
    using Hints = ;

    Filter(DeeModel *model, DeeModelIter *iter);
    virtual ~Filter();

    static Filter::Ptr FilterFromIter(DeeModel *model, DeeModelIter *iter);

    virtual void Clear() = 0;
    [[nodiscard]] bool IsValid() const;

    [[nodiscard]] glib::Variant VariantValue() const;

    nux::Property<std::string> id;
    nux::Property<std::string> name;
    nux::Property<std::string> icon_hint;
    nux::Property<std::string> renderer_name;
    nux::Property<bool> visible;
    nux::Property<bool> collapsed;
    nux::Property<bool> filtering;

    nux::SimpleSignal<void()> removed;

    protected:
    virtual void Update(Hints &hints) = 0;
    void Refresh();
    void IgnoreChanges(bool ignore);

    private:
    void SetupGetters();
    static void OnModelDestroyed(Filter *self, DeeModel *old_location);
    void OnRowChanged(DeeModel *model, DeeModelIter *iter);
    void OnRowRemoved(DeeModel *model, DeeModelIter *iter);
    void HintsToMap(Hints &hints);

    [[nodiscard]] std::string get_id() const;
    [[nodiscard]] std::string get_name() const;
    [[nodiscard]] std::string get_icon_hint() const;
    [[nodiscard]] std::string get_renderer_name() const;
    [[nodiscard]] bool get_visible() const;
    [[nodiscard]] bool get_collapsed() const;
    [[nodiscard]] bool get_filtering() const;

    protected:
    DeeModel *model_;
    DeeModelIter *iter_;
    glib::SignalManager signal_manager_;
    bool ignore_changes_;
};

}


#endif
