/*
 * Copyright (C) 2010, 2011 Canonical Ltd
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

#include "LauncherOptions.h"



namespace unity::launcher
{
    Options::Options()
    // defaults from XML file
        : hide_mode_(LAUNCHER_HIDE_NEVER)
          , launch_animation_(LAUNCH_ANIMATION_PULSE)
          , urgent_animation_(URGENT_ANIMATION_WIGGLE)
          , auto_hide_animation_(FADE_AND_SLIDE)
          , backlight_mode_(BACKLIGHT_NORMAL)
          , reveal_trigger_(RevealTrigger::EDGE)
          , background_color_(nux::RGBA(95.0f / 255.0f, 18.0f / 255.0f, 45.0f / 255.0f, 1.0f))
          , background_alpha_(0.6667f)
          , icon_size_(48)
          , tile_size_(54)
          , super_tap_duration_(250)
          , edge_decay_rate_(1500)
          , edge_overcome_pressure_(2000)
          , edge_stop_velocity_(6500)
          , edge_reveal_pressure_(2000)
          , edge_responsiveness_(2.0f)
          , edge_passed_disabled_ms_(1000)
          , edge_resist_(true)
          , show_for_all_(false)
          , scroll_inactive_icons_(false)
          , minimize_window_on_click_(false)
    {
    }
}
