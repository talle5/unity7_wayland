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

#ifndef QUICKLISTMENUITEMSEPARATOR_H
#define QUICKLISTMENUITEMSEPARATOR_H

#include "QuicklistMenuItem.h"

namespace unity {

class QuicklistMenuItemSeparator : public QuicklistMenuItem {
public:
    QuicklistMenuItemSeparator() : QuicklistMenuItem(QuicklistMenuItemType::SEPARATOR, "", false) {}

    ~QuicklistMenuItemSeparator() = default;

    void DrawItem(nux::GraphicsEngine& gfx, nux::Geometry const& geo, bool /*selected*/) const {
        gfx.QRP_Color(geo.x + 6, geo.y + geo.height / 2, geo.width - 12, 1,
                      nux::RGBA(1.0f, 1.0f, 1.0f, 0.20f));
    }

    [[nodiscard]] bool GetSelectable() const override {
        return false;
    }
};

}  // namespace unity

#endif  // QUICKLISTMENUITEMSEPARATOR_H
