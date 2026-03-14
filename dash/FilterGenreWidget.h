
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
 * Authored by: Gordon Allott <gord.allott@canonical.com>
 *
 */

#ifndef UNITYSHELL_FILTERGENREWIDGET_H
#define UNITYSHELL_FILTERGENREWIDGET_H

#include "../Nux/GridHLayout.h"
#include "../Nux/HLayout.h"
#include "../Nux/VLayout.h"

#include <UnityCore/CheckOptionFilter.h>

#include "FilterAllButton.h"
#include "FilterExpanderLabel.h"


namespace unity::dash
{

class FilterBasicButton;
class FilterGenreButton;

class FilterGenre : public FilterExpanderLabel
{

    public:
    FilterGenre(int columns);

    void SetFilter(Filter::Ptr const &filter);
    std::string GetFilterType() override;

    protected:
    void InitTheme();

    void ClearRedirectedRenderChildArea() override;

    private:
    void OnOptionAdded(FilterOption::Ptr const &new_filter);
    void OnOptionRemoved(FilterOption::Ptr const &removed_filter);
    void UpdateSize(int columns);

    nux::GridHLayout *genre_layout_;
    FilterAllButton *all_button_{nullptr};

    std::vector<FilterGenreButton *> buttons_;
    CheckOptionFilter::Ptr filter_;
};

} // namespace unity::dash


#endif // UNITYSHELL_FILTERGENRESWIDGET_H
