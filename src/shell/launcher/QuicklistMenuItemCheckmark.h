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

#ifndef QUICKLISTMENUITEMCHECKMARK_H
#define QUICKLISTMENUITEMCHECKMARK_H

#include "QuicklistMenuItem.h"

namespace unity {

class QuicklistMenuItemCheckmark : public QuicklistMenuItem {
public:
    explicit QuicklistMenuItemCheckmark(std::string label, bool checked = false,
                                        bool enabled = true)
        : QuicklistMenuItem(QuicklistMenuItemType::CHECK, std::move(label), enabled, checked) {}

    ~QuicklistMenuItemCheckmark() = default;

    void DrawItem(nux::GraphicsEngine& gfx, nux::Geometry const& geo, bool selected) const {
        if (selected && enabled_) {
            gfx.QRP_RoundedRect(geo.x, geo.y, geo.width, geo.height,
                                static_cast<float>(ITEM_CORNER_RADIUS_ABS),
                                nux::RGBA(1.0f, 1.0f, 1.0f, 0.96f));
        }

        nux::RGBA const fg = (selected && enabled_)
                                 ? nux::RGBA(0.08f, 0.08f, 0.08f, 0.98f)
                                 : (enabled_ ? nux::RGBA(1.0f, 1.0f, 1.0f, 0.98f)
                                             : nux::RGBA(1.0f, 1.0f, 1.0f, 0.42f));

        if (active_) {
            int const cx = geo.x + 8;
            int const cy = geo.y + geo.height / 2;
            gfx.QRP_Color(cx - 2, cy, 2, 2, fg);
            gfx.QRP_Color(cx, cy + 1, 2, 2, fg);
            gfx.QRP_Color(cx + 2, cy - 2, 2, 4, fg);
        }

        if (gfx.IsFontLoaded() && !label_.empty()) {
            float const tx = static_cast<float>(geo.x + ITEM_INDENT_ABS + 4);
            float const ty = static_cast<float>(geo.y) +
                             (static_cast<float>(geo.height) - gfx.GetFontHeight()) * 0.5f;
            gfx.DrawText(label_, tx, ty, fg);
        }
    }
};

}  // namespace unity

#endif  // QUICKLISTMENUITEMCHECKMARK_H
