
/*
 * Copyright (C) 2013 Canonical Ltd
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
 * Authored by: Nick Dedekind <nick.dedekind@canonical.com>
 */

#ifndef UNITY_SCOPE_PROXY_INTERFACE_H
#define UNITY_SCOPE_PROXY_INTERFACE_H

#include "../NuxCore/ModernSignals.h"
#include "GLibWrapper.h"
#include <dee.h>

#include "Categories.h"
#include "Filters.h"
#include "GLibWrapper.h"
#include "Results.h"
#include "ScopeData.h"

namespace unity
{
namespace dash
{

enum ScopeHandledType {
    NOT_HANDLED = 0,
    SHOW_DASH,
    HIDE_DASH,
    GOTO_DASH_URI,
    SHOW_PREVIEW,
    PERFORM_SEARCH
};

enum ScopeViewType { HIDDEN = 0, HOME_VIEW, SCOPE_VIEW };

typedef std::function<void(std::string const &, glib::HintsMap const &, glib::Error const &)>
    SearchCallback;
typedef std::function<void(LocalResult const &, ScopeHandledType, glib::Error const &)>
    ActivateCallback;

class ScopeProxyInterface, boost::noncopyable
{
    public:
    typedef std::shared_ptr<ScopeProxyInterface> Ptr;

    virtual ~ScopeProxyInterface() {}

    nux::Property<std::string> dbus_name;
    nux::Property<std::string> dbus_path;
    nux::Property<bool> connected;
    nux::Property<std::string> channel;

    nux::Property<bool> visible;
    nux::Property<bool> is_master;
    nux::Property<bool> results_dirty;
    nux::Property<std::string> search_hint;
    nux::Property<ScopeViewType> view_type;
    nux::Property<std::string> form_factor;

    nux::Property<Results::Ptr> results;
    nux::Property<Filters::Ptr> filters;
    nux::Property<Categories::Ptr> categories;
    nux::Property<std::vector<unsigned int> > category_order;

    nux::Property<std::string> name;
    nux::Property<std::string> description;
    nux::Property<std::string> icon_hint;
    nux::Property<std::string> category_icon_hint;
    nux::Property<std::vector<std::string> > keywords;
    nux::Property<std::string> type;
    nux::Property<std::string> query_pattern;
    nux::Property<std::string> shortcut;

    virtual void ConnectProxy()    = 0;
    virtual void DisconnectProxy() = 0;

    typedef std::function<void(std::string const &search_string, glib::HintsMap const &,
                               glib::Error const &)>
        SearchCallback;
    virtual void Search(std::string const &search_hint, glib::HintsMap const &,
                        SearchCallback const &callback, GCancellable *cancellable) = 0;

    typedef std::function<void(LocalResult const &, ScopeHandledType, glib::HintsMap const &,
                               glib::Error const &)>
        ActivateCallback;
    virtual void Activate(LocalResult const &result, uint activate_type,
                          glib::HintsMap const &hints, ActivateCallback const &callback,
                          GCancellable *cancellable) = 0;

    virtual Results::Ptr GetResultsForCategory(unsigned category) const = 0;
};

} // namespace dash
} // namespace unity

#endif // UNITY_SCOPE_PROXY_INTERFACE_H
