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

#ifndef QUICKLISTVIEW_H
#define QUICKLISTVIEW_H

#include <functional>
#include <vector>

#include "QuicklistMenuItem.h"
#include "nux/core/Rect.h"
#include "nux/ui/core/View.h"
#include "shared/MockableBaseWindow.h"

namespace unity {

/**
 * Unity 7 Quicklist / right-click context menu
 * overlay.
 *
 * Restored from snapshot-14 and modernized to C++23:
 *   - Uses QuicklistMenuItem / Label / Separator /
 * Checkmark / Radio
 *   - Uses nux::GraphicsEngine directly (zero
 * Cairo/Pango/GLib/Dbusmenu/X11)
 *   - Uses std::function callbacks (zero
 * sigc++/ModernSignals)
 *   - Exact Canonical QuicklistView.cpp metrics and
 * frosted black palette
 */
class QuicklistView : public nux::View {
public:
    explicit QuicklistView(MockableBaseWindow* parent = nullptr);
    ~QuicklistView() override;

    QuicklistView(QuicklistView const&) = delete;
    QuicklistView& operator=(QuicklistView const&) = delete;

    void RemoveAllMenuItem();
    void AddMenuItem(QuicklistMenuItem::Ptr item);

    void ShowQuicklistWithTipAt(int x, int y, bool left_anchor = true);
    void Hide();
    [[nodiscard]] bool IsOpen() const {
        return open_;
    }

    void Resize(int width, int height);
    [[nodiscard]] nux::Geometry const& GetMenuGeometry() const {
        return menu_geo_;
    }

    [[nodiscard]] int GetNumItems() const {
        return static_cast<int>(item_list_.size());
    }
    [[nodiscard]] QuicklistMenuItem* GetNthItems(int index) const;
    [[nodiscard]] std::vector<QuicklistMenuItem::Ptr> const& GetChildren() const {
        return item_list_;
    }

    bool HandleMouseMove(float x, float y);
    bool HandleMouseLeave();
    bool HandleMouseClick(float x, float y);
    bool HandleKeyPress(uint32_t keyval);

    std::function<void()> request_hide;
    std::function<void()> selection_change;

protected:
    void Draw(nux::GraphicsEngine& gfxContext, bool forceDraw) override;
    void DrawContent(nux::GraphicsEngine& gfxContext, bool forceDraw) override;

private:
    void ComputeLayout();
    void SelectItem(int index);
    [[nodiscard]] int HitTestItem(float x, float y) const;
    [[nodiscard]] bool IsMenuItemSelectable(int index) const;

    MockableBaseWindow* parent_ = nullptr;
    std::vector<QuicklistMenuItem::Ptr> item_list_;
    std::vector<nux::Geometry> item_geos_;

    int anchor_x_ = 0;
    int anchor_y_ = 0;
    int view_width_ = 1366;
    int view_height_ = 768;
    int current_item_index_ = -1;
    bool open_ = false;
    bool left_anchor_ = true;

    nux::Geometry menu_geo_{};
};

}  // namespace unity

#endif  // QUICKLISTVIEW_H
