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
 * Authored by: Jay Taoko <jay.taoko@canonical.com>
 *              Mirco Müller <mirco.mueller@canonical.com>
 */

#include "QuicklistView.h"

#include <xkbcommon/xkbcommon-keysyms.h>

#include <algorithm>
#include <cmath>

#include "nux/graphics/GraphicsEngine.h"

namespace unity {

namespace {

// Exact metrics from Canonical's original
// launcher/QuicklistView.cpp
constexpr int ANCHOR_WIDTH = 10;
constexpr int ANCHOR_HEIGHT = 18;
constexpr int CORNER_RADIUS = 5;
constexpr int MIN_WIDTH = 176;
constexpr int MAX_WIDTH = 320;
constexpr int PAD_X = 14;
constexpr int PAD_Y = 6;
constexpr int ITEM_HEIGHT = 28;
constexpr int SEP_HEIGHT = 9;

}  // namespace

QuicklistView::QuicklistView(MockableBaseWindow* parent) : nux::View(), parent_(parent) {
    SetGeometry(nux::Geometry(0, 0, view_width_, view_height_));
}

QuicklistView::~QuicklistView() = default;

void QuicklistView::RemoveAllMenuItem() {
    item_list_.clear();
    item_geos_.clear();
    current_item_index_ = -1;
}

void QuicklistView::AddMenuItem(QuicklistMenuItem::Ptr item) {
    if (item) {
        item_list_.push_back(std::move(item));
    }
}

void QuicklistView::ShowQuicklistWithTipAt(int x, int y, bool left_anchor) {
    anchor_x_ = x;
    anchor_y_ = y;
    left_anchor_ = left_anchor;
    current_item_index_ = -1;
    open_ = !item_list_.empty();

    if (open_) {
        ComputeLayout();
    }
}

void QuicklistView::Hide() {
    open_ = false;
    current_item_index_ = -1;
    RemoveAllMenuItem();
    menu_geo_ = nux::Geometry(0, 0, 0, 0);
}

void QuicklistView::Resize(int width, int height) {
    view_width_ = std::max(1, width);
    view_height_ = std::max(1, height);
    SetGeometry(nux::Geometry(0, 0, view_width_, view_height_));
    if (open_) {
        ComputeLayout();
    }
}

QuicklistMenuItem* QuicklistView::GetNthItems(int index) const {
    if (index < 0 || static_cast<std::size_t>(index) >= item_list_.size()) {
        return nullptr;
    }
    return item_list_[static_cast<std::size_t>(index)].get();
}

void QuicklistView::ComputeLayout() {
    item_geos_.clear();
    item_geos_.reserve(item_list_.size());

    int max_chars = 0;
    int total_h = PAD_Y * 2;
    for (auto const& item : item_list_) {
        if (!item || !item->GetVisible()) {
            continue;
        }
        if (item->GetItemType() == QuicklistMenuItemType::SEPARATOR) {
            total_h += SEP_HEIGHT;
        } else {
            total_h += ITEM_HEIGHT;
            int const extra = (item->GetItemType() == QuicklistMenuItemType::CHECK ||
                               item->GetItemType() == QuicklistMenuItemType::RADIO)
                                  ? 20
                                  : 0;
            max_chars = std::max(max_chars, static_cast<int>(item->GetLabel().size()) + extra / 8);
        }
    }

    int const est_w = std::clamp(max_chars * 8 + PAD_X * 2 + 12, MIN_WIDTH, MAX_WIDTH);
    int const caret_offset = left_anchor_ ? ANCHOR_WIDTH : 0;

    int x = anchor_x_ + caret_offset;
    int y = left_anchor_ ? (anchor_y_ - total_h / 2) : anchor_y_;

    if (x + est_w > view_width_ - 6) {
        x = std::max(6, view_width_ - est_w - 6);
    }
    if (y + total_h > view_height_ - 6) {
        y = std::max(6, view_height_ - total_h - 6);
    }
    if (y < 28) {
        y = 28;
    }

    menu_geo_ = nux::Geometry(x, y, est_w, total_h);

    int cy = y + PAD_Y;
    for (auto const& item : item_list_) {
        if (!item || !item->GetVisible()) {
            item_geos_.emplace_back(0, 0, 0, 0);
            continue;
        }
        int const h =
            (item->GetItemType() == QuicklistMenuItemType::SEPARATOR) ? SEP_HEIGHT : ITEM_HEIGHT;
        nux::Geometry const g(x + 4, cy, est_w - 8, h);
        item->SetGeometry(g);
        item_geos_.push_back(g);
        cy += h;
    }
}

bool QuicklistView::IsMenuItemSelectable(int index) const {
    auto* item = GetNthItems(index);
    return item && item->GetSelectable();
}

void QuicklistView::SelectItem(int index) {
    if (index == current_item_index_) {
        return;
    }
    if (current_item_index_ >= 0) {
        if (auto* prev = GetNthItems(current_item_index_)) {
            prev->Select(false);
        }
    }
    current_item_index_ = index;
    if (current_item_index_ >= 0) {
        if (auto* cur = GetNthItems(current_item_index_)) {
            cur->Select(true);
        }
    }
    if (selection_change)
        selection_change();
}

int QuicklistView::HitTestItem(float x, float y) const {
    for (std::size_t i = 0; i < item_list_.size() && i < item_geos_.size(); ++i) {
        if (!IsMenuItemSelectable(static_cast<int>(i))) {
            continue;
        }
        auto const& g = item_geos_[i];
        if (x >= static_cast<float>(g.x) && x <= static_cast<float>(g.x + g.width) &&
            y >= static_cast<float>(g.y) && y <= static_cast<float>(g.y + g.height)) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool QuicklistView::HandleMouseMove(float x, float y) {
    if (!open_) {
        return false;
    }
    int const hit = HitTestItem(x, y);
    if (hit == current_item_index_) {
        return false;
    }
    SelectItem(hit);
    return true;
}

bool QuicklistView::HandleMouseLeave() {
    if (current_item_index_ == -1) {
        return false;
    }
    SelectItem(-1);
    return true;
}

bool QuicklistView::HandleMouseClick(float x, float y) {
    if (!open_) {
        return false;
    }

    int const hit = HitTestItem(x, y);
    if (hit >= 0) {
        auto item = item_list_[static_cast<std::size_t>(hit)];
        Hide();
        if (request_hide)
            request_hide();
        if (item)
            item->Activate();
        return true;
    }

    bool const inside_menu = x >= static_cast<float>(menu_geo_.x) &&
                             x <= static_cast<float>(menu_geo_.x + menu_geo_.width) &&
                             y >= static_cast<float>(menu_geo_.y) &&
                             y <= static_cast<float>(menu_geo_.y + menu_geo_.height);
    if (!inside_menu) {
        Hide();
        if (request_hide)
            request_hide();
        return true;
    }
    return false;
}

bool QuicklistView::HandleKeyPress(uint32_t keyval) {
    if (!open_) {
        return false;
    }

    if (keyval == XKB_KEY_Escape) {
        Hide();
        if (request_hide)
            request_hide();
        return true;
    }

    if (keyval == XKB_KEY_Return || keyval == XKB_KEY_KP_Enter) {
        if (current_item_index_ >= 0 && IsMenuItemSelectable(current_item_index_)) {
            auto item = item_list_[static_cast<std::size_t>(current_item_index_)];
            Hide();
            if (request_hide)
                request_hide();
            if (item)
                item->Activate();
            return true;
        }
        return false;
    }

    if (keyval == XKB_KEY_Down || keyval == XKB_KEY_Up) {
        int const n = GetNumItems();
        if (n <= 0) {
            return false;
        }
        int const dir = (keyval == XKB_KEY_Down) ? 1 : -1;
        int idx = current_item_index_;
        for (int step = 0; step < n; ++step) {
            idx = (idx + dir + n) % n;
            if (IsMenuItemSelectable(idx)) {
                SelectItem(idx);
                return true;
            }
        }
    }

    return false;
}

void QuicklistView::Draw(nux::GraphicsEngine& gfxContext, bool forceDraw) {
    DrawContent(gfxContext, forceDraw);
}

void QuicklistView::DrawContent(nux::GraphicsEngine& gfxContext, bool /*forceDraw*/) {
    if (!open_ || item_list_.empty() || menu_geo_.width <= 0 || menu_geo_.height <= 0) {
        return;
    }

    auto const& m = menu_geo_;

    // Exact Canonical QuicklistView.cpp palette:
    //   tint_color(0, 0, 0, 0.56)
    //   hl_color(1, 1, 1, 0.22)
    //   outline_color(1, 1, 1, 0.38)
    nux::RGBA const tint_color(0.06f, 0.03f, 0.04f, 0.58f);
    nux::RGBA const outline_color(1.0f, 1.0f, 1.0f, 0.38f);

    // 1. Multi-layer soft ActiveShadow
    // (approximates Cairo Gaussian drop shadow)
    for (int s = 4; s >= 1; --s) {
        gfxContext.QRP_RoundedRect(m.x - s + 1, m.y - s + 3, m.width + s * 2, m.height + s * 2,
                                   static_cast<float>(CORNER_RADIUS + s),
                                   nux::RGBA(0.0f, 0.0f, 0.0f, 0.09f));
    }

    // 2. Frosted dark Quicklist body + crisp 1px
    // white outline (radius = 5)
    gfxContext.QRP_BorderRect(m.x, m.y, m.width, m.height, static_cast<float>(CORNER_RADIUS), 1.0f,
                              tint_color, outline_color);

    // Subtle top-left glass sheen highlight
    // (approximates original Cairo radial hl_color)
    gfxContext.QRP_ColorGradientV(m.x + 1, m.y + 1, m.width - 2, std::min(48, m.height / 2),
                                  nux::RGBA(1.0f, 1.0f, 1.0f, 0.14f),
                                  nux::RGBA(1.0f, 1.0f, 1.0f, 0.0f));

    // 3. Seamless 10x18 pointed left anchor arrow
    // (no vertical border seam at base)
    if (left_anchor_) {
        int const cy = std::clamp(anchor_y_, m.y + CORNER_RADIUS + ANCHOR_HEIGHT / 2,
                                  m.y + m.height - CORNER_RADIUS - ANCHOR_HEIGHT / 2);
        int const half_h = ANCHOR_HEIGHT / 2;
        for (int row = -half_h; row <= half_h; ++row) {
            float const t = 1.0f - (static_cast<float>(std::abs(row)) / static_cast<float>(half_h));
            int const w = std::max(1, static_cast<int>(std::round(t * ANCHOR_WIDTH)));
            int const ax = m.x - w;
            // Fill arrow seamlessly across the
            // body's left border (m.x .. m.x+1)
            gfxContext.QRP_Color(ax, cy + row, w + 2, 1, tint_color);
            // Crisp diagonal outer border pixel
            gfxContext.QRP_Color(ax, cy + row, 1, 1, outline_color);
        }
    }

    // 4. Draw each QuicklistMenuItem
    for (std::size_t i = 0; i < item_list_.size() && i < item_geos_.size(); ++i) {
        auto const& item = item_list_[i];
        if (item && item->GetVisible()) {
            item->DrawItem(gfxContext, item_geos_[i], static_cast<int>(i) == current_item_index_);
        }
    }
}

}  // namespace unity
