/*
 * Copyright (C) 2011 Canonical Ltd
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
 * Authored by: Jason Smith <jason.smith@canonical.com>
 */

#ifndef SWITCHERCONTROLLER_H
#define SWITCHERCONTROLLER_H

#include <cstdint>
#include <functional>
#include <memory>
#include <vector>

#include "SwitcherModel.h"
#include "SwitcherView.h"

namespace unity::switcher {

/**
 * Coordinates the Alt+Tab Switcher lifecycle, model
 * selection, and window activation on top of Mir /
 * Wayland.
 *
 * Modernized C++23 port: zero Compiz, zero X11 grabs,
 * zero sigc++.
 */
class SwitcherController {
public:
    using Ptr = std::shared_ptr<SwitcherController>;

    SwitcherController();
    ~SwitcherController() = default;

    SwitcherController(SwitcherController const&) = delete;
    SwitcherController& operator=(SwitcherController const&) = delete;

    void AttachView(SwitcherView* view);

    void Show(bool select_next, SwitcherModel::Applications apps);
    void Hide(bool accept_selection);

    void Next();
    void Prev();
    void Select(int index);

    [[nodiscard]] bool Visible() const {
        return visible_;
    }
    [[nodiscard]] SwitcherModel::Ptr GetModel() const {
        return model_;
    }

    std::function<void(bool)> show_changed;
    std::function<void(std::vector<uint64_t> const&)> activate_requested;
    std::function<void()> redraw_requested;

private:
    bool visible_ = false;
    SwitcherModel::Ptr model_;
    SwitcherView* view_ = nullptr;
};

}  // namespace unity::switcher

#endif  // SWITCHERCONTROLLER_H
