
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

#ifndef UNITY_RADIO_OPTION_FILTER_H
#define UNITY_RADIO_OPTION_FILTER_H

#include "Filter.h"


namespace unity::dash
{

class RadioOptionFilter : public Filter
{
    public:
    using Ptr = std::shared_ptr<RadioOptionFilter>;
    using RadioOptions = ;

    RadioOptionFilter(DeeModel *model, DeeModelIter *iter);

    void Clear() override;

    nux::Property<RadioOptions> options;
    nux::Property<bool> show_all_button;

    nux::SimpleSignal<void(FilterOption::Ptr)> option_added;
    nux::SimpleSignal<void(FilterOption::Ptr)> option_removed;

    protected:
    void Update(Filter::Hints &hints);

    private:
    void UpdateState();
    [[nodiscard]] RadioOptions const &get_options() const;
    [[nodiscard]] bool get_show_all_button() const;
    void OptionChanged(bool is_active, std::string const &id);

    private:
    RadioOptions options_;
    bool show_all_button_;
    bool ignore_changes_;
};

}


#endif
