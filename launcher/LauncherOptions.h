/*
 * Copyright (C) 2010 Canonical Ltd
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
 * Authored by: Jason Smith <jason.smith@canonical.com>
 *              Tim Penhey <tim.penhey@canonical.com>
 */

#ifndef LAUNCHEROPTIONS_H
#define LAUNCHEROPTIONS_H

#include "NuxCore/ModernSignals.h"

#include <memory>

namespace unity::launcher
{

class Options
{
public:
    using Ptr = std::shared_ptr<Options>;

    Options() = default;

    [[nodiscard]] float background_alpha() const { return background_alpha_; }
    [[nodiscard]] int icon_size() const { return icon_size_; }
    [[nodiscard]] int tile_size() const { return tile_size_; }

    nux::SimpleSignal<void()> option_changed;

private:
    float background_alpha_ = 0.6667f;
    int icon_size_          = 48;
    int tile_size_          = 54;
};

} // namespace unity::launcher

#endif // LAUNCHEROPTIONS_H
