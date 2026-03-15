
/*
 * Copyright (C) 2014 Canonical Ltd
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
 * Authored by: Marco Trevisan <marco@ubuntu.com>
 */

#ifndef UNITYSHELL_SPREAD_FILTER_H
#define UNITYSHELL_SPREAD_FILTER_H

#include <memory>

#include "../Nux/BaseWindow.h"
#include "../NuxCore/Animation.h"
#include "Introspectable.h"

namespace unity
{
class SearchBar;

namespace spread
{

class Filter : public debug::Introspectable
{
    public:
    using Ptr = std::shared_ptr<Filter>;

    Filter();

    nux::Property<std::string> text;

    [[nodiscard]] bool Visible() const;
    [[nodiscard]] nux::Geometry const &GetAbsoluteGeometry() const;

    [[nodiscard]] std::set<unsigned long> const &FilteredWindows() const;

    protected:
    // Introspectable
    [[nodiscard]] std::string GetName() const override;
    void AddProperties(debug::IntrospectionData &) override;

    private:
    void OnWindowChanged();
    void UpdateFilteredWindows();

    std::shared_ptr<SearchBar> search_bar_;
    std::shared_ptr<nux::BaseWindow> view_window_;
    nux::animation::AnimateValue<double> fade_animator_;
    std::set<unsigned long> filtered_windows_;
    connection::Manager title_connections_;
};

} // namespace spread
} // namespace unity

#endif
