/*
 * Copyright (C) 2010 Canonical Ltd
 *
 * This program is free software: you can redistribute it
 * and/or modify it under the terms of the GNU General
 * Public License version 3 as published by the Free
 * Software Foundation.
 *
 * This program is distributed in the hope that it will be
 * useful, but WITHOUT ANY WARRANTY; without even the
 * implied warranty of MERCHANTABILITY or FITNESS FOR A
 * PARTICULAR PURPOSE.  See the GNU General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program.  If not, see
 * <http://www.gnu.org/licenses/>.
 *
 * Authored by: Mirco Müller <mirco.mueller@canonical.com>
 *              Jay Taoko <jay.taoko@canonical.com>
 */

#ifndef QUICKLISTMENUITEMLABEL_H
#define QUICKLISTMENUITEMLABEL_H

#include "QuicklistMenuItem.h"

namespace unity {

class QuicklistMenuItemLabel : public QuicklistMenuItem {
public:
    explicit QuicklistMenuItemLabel(std::string label, bool enabled = true)
        : QuicklistMenuItem(QuicklistMenuItemType::LABEL, std::move(label), enabled) {}

    ~QuicklistMenuItemLabel() = default;

    void DrawItem(nux::GraphicsEngine& gfx, nux::Geometry const& geo, bool selected) const {
        // Exact Canonical QuicklistMenuItemLabel
        // prelight: solid white pill with
        // knocked-out dark text
        if (selected && enabled_) {
            gfx.QRP_RoundedRect(geo.x, geo.y, geo.width, geo.height,
                                static_cast<float>(ITEM_CORNER_RADIUS_ABS),
                                nux::RGBA(1.0f, 1.0f, 1.0f, 0.96f));
        }

        if (gfx.IsFontLoaded() && !label_.empty()) {
            float const tx = static_cast<float>(geo.x + 14);
            float const ty = static_cast<float>(geo.y) +
                             (static_cast<float>(geo.height) - gfx.GetFontHeight()) * 0.5f;
            if (selected && enabled_) {
                gfx.DrawText(label_, tx, ty, nux::RGBA(0.08f, 0.08f, 0.08f, 0.98f));
            } else {
                gfx.DrawText(label_, tx, ty,
                             enabled_ ? nux::RGBA(1.0f, 1.0f, 1.0f, 0.98f)
                                      : nux::RGBA(1.0f, 1.0f, 1.0f, 0.45f));
            }
        }
    }
};

}  // namespace unity

#endif  // QUICKLISTMENUITEMLABEL_H
