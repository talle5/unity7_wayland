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

#include "SwitcherController.h"

namespace unity::switcher {

SwitcherController::SwitcherController() : model_(std::make_shared<SwitcherModel>()) {}

void SwitcherController::AttachView(SwitcherView* view) {
    view_ = view;
    if (!view_) {
        return;
    }

    view_->SetModel(model_);

    view_->icon_hovered = [this](int idx) {
        if (visible_ && idx >= 0) {
            Select(idx);
        }
    };

    view_->icon_clicked = [this](int idx) {
        if (visible_ && idx >= 0) {
            Select(idx);
            Hide(true);
        }
    };

    view_->request_next = [this]() {
        if (visible_) {
            Next();
        }
    };

    view_->request_prev = [this]() {
        if (visible_) {
            Prev();
        }
    };

    view_->request_cancel = [this]() {
        if (visible_) {
            Hide(false);
        }
    };
}

void SwitcherController::Show(bool select_next, SwitcherModel::Applications apps) {
    model_->SetApplications(std::move(apps), true);
    if (model_->Empty()) {
        return;
    }

    if (view_) {
        view_->SetModel(model_);
    }

    if (model_->Size() > 1) {
        if (select_next) {
            model_->Next();
        } else {
            model_->Prev();
        }
    }

    if (!visible_) {
        visible_ = true;
        if (show_changed)
            show_changed(true);
    }
    if (redraw_requested)
        redraw_requested();
}

void SwitcherController::Hide(bool accept_selection) {
    if (!visible_) {
        return;
    }

    std::vector<uint64_t> to_activate;
    if (accept_selection) {
        to_activate = model_->SelectionWindows();
    }

    visible_ = false;
    if (show_changed)
        show_changed(false);

    if (accept_selection && !to_activate.empty() && activate_requested) {
        activate_requested(to_activate);
    }
}

void SwitcherController::Next() {
    if (!visible_ || model_->Empty()) {
        return;
    }
    model_->Next();
    if (redraw_requested)
        redraw_requested();
}

void SwitcherController::Prev() {
    if (!visible_ || model_->Empty()) {
        return;
    }
    model_->Prev();
    if (redraw_requested)
        redraw_requested();
}

void SwitcherController::Select(int index) {
    if (!visible_ || index < 0 || static_cast<std::size_t>(index) >= model_->Size()) {
        return;
    }
    model_->Select(static_cast<std::size_t>(index));
    if (redraw_requested)
        redraw_requested();
}

}  // namespace unity::switcher
