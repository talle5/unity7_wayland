/*
 * Copyright (C) 2011 Canonical Ltd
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
 * Authored by: Gordon Allott <gord.alott@canonical.com>
 */

#ifndef BGHASH_H
#define BGHASH_H

#include "../NuxCore/Animation.h"

namespace unity
{
namespace colors
{
const nux::RGBA Aubergine(0x3E, 0x20, 0x60);
};
};

namespace unity
{
class BGHash
{
    public:
    BGHash();

    [[nodiscard]] nux::RGBA CurrentColor() const;
    void UpdateColor(const unsigned short *compiz_color, nux::animation::Animation::State);
    void OverrideColor(nux::RGBA const &color);

    private:
    void TransitionToNewColor(nux::RGBA const &new_color, nux::animation::Animation::State);
    [[nodiscard]] nux::RGBA MatchColor(nux::RGBA const &base_color) const;
    void OnTransitionUpdated(nux::RGBA const &new_color);

    private:
    nux::animation::AnimateValue<nux::RGBA> transition_animator_;
    nux::RGBA override_color_;
};
};

#endif // BGHASH_H
