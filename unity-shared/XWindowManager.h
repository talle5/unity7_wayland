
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
 */

#ifndef UNITYSHARED_XWINDOW_MANAGER_H
#define UNITYSHARED_XWINDOW_MANAGER_H

#include "unity-shared/WindowManager.h"

namespace unity
{

class XWindowManager : public WindowManager
{
    public:
    XWindowManager();

    void StartMove(unsigned long window_id, int x, int y);
    void UnGrabMousePointer(unsigned long, int button, int x, int y);

    [[nodiscard]] std::string GetWindowName(unsigned long window_id) const;
    [[nodiscard]] bool IsOnscreenKeyboard(unsigned long window_id) const;
    [[nodiscard]] std::string GetStringProperty(unsigned long window_id, unsigned long atom) const;
    void SetCardinalProperty(unsigned long, unsigned long, std::vector<long> const &);
    [[nodiscard]] std::vector<long> GetCardinalProperty(unsigned long, unsigned long) const;
};

}

#endif // WINDOW_MANAGER_H
