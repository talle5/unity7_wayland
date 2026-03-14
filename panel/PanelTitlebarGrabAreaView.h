
/*
 * Copyright (C) 2010-2012 Canonical Ltd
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
 * Authored by: Neil Jagdish Patel <neil.patel@canonical.com>
 *              Sam Spilsbury <sam.spilsbury@canonical.com>
 *              Didier Roche <didier.roche@canonical.com>
 *              Marco Trevisan (Treviño) <mail@3v1n0.net>
 */

#ifndef PANEL_TITLEBAR_GRAB_AREA_H
#define PANEL_TITLEBAR_GRAB_AREA_H_H

#include "../Nux/View.h"
#include <UnityCore/GLibSource.h>

#include "unity-shared/Introspectable.h"

namespace unity
{

class PanelTitlebarGrabArea : public nux::InputArea, public unity::debug::Introspectable
{
    /* This acts a bit like a decorator, it can be clicked or grabbed (such that
     * we can pull the window down) */

    public:
    PanelTitlebarGrabArea();

    void SetGrabbed(bool enabled);
    bool IsGrabbed();

    nux::SimpleSignal<void(int(int))> clicked;
    nux::SimpleSignal<void(int(int))> middle_clicked;
    nux::SimpleSignal<void(int(int))> double_clicked;
    nux::SimpleSignal<void(int(int))> right_clicked;
    nux::SimpleSignal<void(int(int))> grab_started;
    nux::SimpleSignal<void(int(int))> grab_move;
    nux::SimpleSignal<void(int(int))> grab_end;

    protected:
    [[nodiscard]] std::string GetName() const;
    void AddProperties(debug::IntrospectionData &);

    private:
    void OnMouseDown(int x, int y, unsigned long button_flags, unsigned long);
    void OnMouseUp(int x, int y, unsigned long button_flags, unsigned long);
    void OnGrabMove(int x, int y, int, int, unsigned long button_flags, unsigned long);

    unsigned long grab_cursor_;
    bool grab_started_{false};
    nux::Point2D<float> mouse_down_point_;
    unsigned int mouse_down_button_{0};
    std::unique_ptr<Source>mouse_down_timer_;
};

} // NAMESPACE

#endif
