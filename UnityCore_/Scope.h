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

#ifndef UNITY_SCOPE_H
#define UNITY_SCOPE_H

#include <boost/noncopyable.hpp>
#include <sigc++/trackable.h>

#include "Preview.h"
#include "Result.h"
#include "ScopeProxyInterface.h"


namespace unity::dash
{

#define G_SCOPE_ERROR g_scope_error_quark()

using GScopeError = enum {
    G_SCOPE_ERROR_NO_ACTIVATION_HANDLER = (1 << 0),
    G_SCOPE_ERROR_INVALID_PREVIEW       = (1 << 1)
};

GQuark g_scope_error_quark();

class Scope, boost::noncopyable
{
    public:
    typedef std::shared_ptr<Scope> Ptr;

    Scope(ScopeData::Ptr const &scope_data);
    virtual ~Scope();

    // Must call this function after construction.
    virtual void Init();

    void Connect();

    nux::Property<std::string> id;
    nux::Property<bool> connected;

    nux::Property<bool> visible;
    nux::Property<bool> results_dirty;
    nux::Property<bool> is_master;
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

    virtual void Search(std::string const &search_hint, SearchCallback const &callback = nullptr,
                        GCancellable *cancellable = nullptr);
    virtual void Search(std::string const &search_hint, std::map<std::string, Variant> const &,
                        SearchCallback const &callback = nullptr,
                        GCancellable *cancellable      = nullptr);

    virtual void Activate(LocalResult const &result, ActivateCallback const &callback = nullptr,
                          GCancellable *cancellable = nullptr);

    typedef std::function<void(LocalResult const &, Preview::Ptr const &, glib::Error const &)>
        PreviewCallback;
    virtual void Preview(LocalResult const &result, PreviewCallback const &callback = nullptr,
                         GCancellable *cancellable = nullptr);

    virtual void ActivatePreviewAction(
        Preview::ActionPtr const &action, LocalResult const &result, std::map<std::string, Variant> const &hints,
        ActivateCallback const &callback = nullptr, GCancellable *cancellable = nullptr);

    virtual Results::Ptr GetResultsForCategory(unsigned category) const;

    nux::SimpleSignal<void(LocalResult const &(ScopeHandledType(std::map<std::string, Variant> const &)))>
        activated;
    nux::SimpleSignal<void(LocalResult const &(Preview::Ptr const &))> preview_ready;

    protected:
    virtual ScopeProxyInterface::Ptr CreateProxyInterface() const;

    private:
    class Impl;
    std::unique_ptr<Impl> pimpl;

    friend class TestScope;
};

} // namespace unity::dash


#endif // UNITY_SCOPE_H
