
/*
 * Copyright 2011 Canonical Ltd.
 *
 * This program is free software: you can redistribute it and/or modify it
 * under the terms of the GNU Lesser General Public License version 3, as
 * published by the  Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranties of
 * MERCHANTABILITY, SATISFACTORY QUALITY or FITNESS FOR A PARTICULAR
 * PURPOSE.  See the applicable version of the GNU Lesser General Public
 * License for more details.
 *
 * You should have received a copy of both the GNU Lesser General Public
 * License version 3 along with this program.  If not, see
 * <http://www.gnu.org/licenses/>
 *
 * Authored by: Andrea Azzarone <azzaronea@gmail.com>
 *
 */

#include <glib.h>

#include <glib/gi18n-lib.h>

#include "FilterAllButton.h"
#include "/home/talles/Documentos/code/c++/unity/Nux/View.h"


namespace unity::dash
{

FilterAllButton::FilterAllButton(NUX_FILE_LINE_DECL)
    : FilterBasicButton(_("All"), NUX_FILE_LINE_PARAM)
{
    SetActive(true);
    SetInputEventSensitivity(false);

    state_change.connect([this](auto const&...args) {
        FilterAllButton::OnStateChanged(args...);
    })... args)
    { FilterAllButton::OnStateChanged(args...); });
}

void FilterAllButton::SetFilter(Filter::Ptr const &filter)
{
    filter_ = filter;
    OnFilteringChanged(filter_->filtering); // Evil hack ;)

    filtering_connection_
        = filter_->filtering.changed.connect([this](auto const&...args) {
        FilterAllButton::OnFilteringChanged(args...);
          })... args)
    { FilterAllButton::OnFilteringChanged(args...); });
}

void FilterAllButton::OnStateChanged(nux::View *view)
{
    if (filter_ and Active())
        filter_->Clear();
    QueueDraw();
}

void FilterAllButton::OnFilteringChanged(bool filtering)
{
    SetActive(!filtering);
    SetInputEventSensitivity(filtering);
}

} // namespace unity::dash

