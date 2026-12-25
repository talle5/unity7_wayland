/*
 * Copyright (C) 2010-2012 Canonical Ltd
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
 *              Marco Trevisan
 * <marco.trevisan@canonical.com>
 */

#ifndef QUICKLISTMENUITEM_H
#define QUICKLISTMENUITEM_H

#include <functional>
#include <memory>
#include <string>

#include "nux/core/Rect.h"
#include "nux/ui/core/View.h"

namespace unity {

enum class QuicklistMenuItemType { UNKNOWN = 0, LABEL, SEPARATOR, CHECK, RADIO };

/**
 * Base class for Unity 7 Quicklist menu items.
 *
 * Modernized C++23 port: zero
 * Cairo/Pango/GLib/Dbusmenu/sigc++.
 */
class QuicklistMenuItem : public nux::View {
public:
    using Ptr = std::shared_ptr<QuicklistMenuItem>;

    explicit QuicklistMenuItem(QuicklistMenuItemType type, std::string label = "",
                               bool enabled = true, bool active = false)
        : nux::View(),
          item_type_(type),
          label_(std::move(label)),
          enabled_(enabled),
          active_(active) {}

    ~QuicklistMenuItem() = default;

    QuicklistMenuItem(QuicklistMenuItem const&) = delete;
    QuicklistMenuItem& operator=(QuicklistMenuItem const&) = delete;

    [[nodiscard]] QuicklistMenuItemType GetItemType() const {
        return item_type_;
    }
    [[nodiscard]] virtual std::string const& GetLabel() const {
        return label_;
    }
    [[nodiscard]] virtual bool GetEnabled() const {
        return enabled_;
    }
    [[nodiscard]] virtual bool GetActive() const {
        return active_;
    }
    [[nodiscard]] virtual bool GetVisible() const {
        return visible_;
    }
    [[nodiscard]] virtual bool GetSelectable() const {
        return enabled_ && visible_ && item_type_ != QuicklistMenuItemType::SEPARATOR;
    }

    void SetLabel(std::string label) {
        label_ = std::move(label);
    }
    void SetActive(bool active) {
        active_ = active;
    }
    void SetVisible(bool visible) {
        visible_ = visible;
    }

    void Select(bool select = true) {
        prelight_ = select;
    }

    void Activate() const {
        if (enabled_ && activated) {
            activated();
        }
    }

    virtual void DrawItem(nux::GraphicsEngine& gfx, nux::Geometry const& geo,
                          bool selected) const = 0;

    std::function<void()> activated;

protected:
    static constexpr int ITEM_INDENT_ABS = 16;
    static constexpr int ITEM_CORNER_RADIUS_ABS = 3;
    static constexpr int ITEM_MARGIN = 4;

    void Draw(nux::GraphicsEngine& gfx, bool force_draw) {
        DrawContent(gfx, force_draw);
    }

    void DrawContent(nux::GraphicsEngine& gfx, bool /*force_draw*/) {
        DrawItem(gfx, GetGeometry(), prelight_);
    }

    QuicklistMenuItemType item_type_ = QuicklistMenuItemType::UNKNOWN;
    std::string label_;
    bool enabled_ = true;
    bool active_ = false;
    bool visible_ = true;
    bool prelight_ = false;
};

}  // namespace unity

#endif  // QUICKLISTMENUITEM_H
