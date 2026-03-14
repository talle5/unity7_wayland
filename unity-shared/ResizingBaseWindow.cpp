/*
 * Copyright (C) 2012 Canonical Ltd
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
 */
#include "MockableBaseWindow.h"
#include "/home/talles/Documentos/code/c++/unity/NuxCore/Rect.h"
#include "/home/talles/Documentos/code/c++/unity/Nux/Area.h"
#include "Nux/Nux.h" // must come first because Nux headers are fuxxored
#include "ResizingBaseWindow.h"


namespace unity
{

ResizingBaseWindow::ResizingBaseWindow(char const* window_name,
                                       GeometryAdjuster const& input_adjustment)
: MockableBaseWindow(window_name)
, input_adjustment_(input_adjustment)
{ }


void ResizingBaseWindow::UpdateInputWindowGeometry()
{
}


void ResizingBaseWindow::SetGeometry(const nux::Geometry &geo)
{
   Area::SetGeometry(geo);
   UpdateInputWindowGeometry();
}

}
