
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
 * Authored by: Mirco Müller <mirco.mueller@canonical.com>
 */

#ifndef PLACES_VSCROLLBAR_H
#define PLACES_VSCROLLBAR_H

#include "../Nux/VScrollBar.h"

namespace unity::dash
{

class PlacesVScrollBar : public nux::VScrollBar
{
    public:
    PlacesVScrollBar(NUX_FILE_LINE_PROTO);

    nux::Property<double> scale;
    nux::Property<bool> hovering;

    protected:
    void Draw(nux::GraphicsEngine &gfxContext, bool forceDraw);
    void DrawContent(nux::GraphicsEngine &gfxContext, bool forceDraw);

    private:
    void UpdateTexture(nux::Rect const &);
    void OnStyleChanged();

    private:
    std::shared_ptr<nux::IOpenGLBaseTexture> slider_texture_;
};

} // namespace unity::dash

#endif // PLACES_VSCROLLBAR_H
