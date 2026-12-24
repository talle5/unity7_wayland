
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
#include "NuxCore/color/Color.h"

#include <memory>

namespace unity::launcher
{

enum LauncherHideMode {
    LAUNCHER_HIDE_NEVER,
    LAUNCHER_HIDE_AUTOHIDE,
};

enum LaunchAnimation {
    LAUNCH_ANIMATION_NONE,
    LAUNCH_ANIMATION_PULSE,
    LAUNCH_ANIMATION_BLINK,
};

enum UrgentAnimation {
    URGENT_ANIMATION_NONE,
    URGENT_ANIMATION_PULSE,
    URGENT_ANIMATION_WIGGLE,
};

enum AutoHideAnimation {
    FADE_OR_SLIDE,
    SLIDE_ONLY,
    FADE_ONLY,
    FADE_AND_SLIDE,
};

enum BacklightMode {
    BACKLIGHT_ALWAYS_ON,
    BACKLIGHT_NORMAL,
    BACKLIGHT_ALWAYS_OFF,
    BACKLIGHT_EDGE_TOGGLE,
    BACKLIGHT_NORMAL_EDGE_TOGGLE
};

enum RevealTrigger {
    EDGE,
    CORNER,
};

class Options
{
    public:
    using Ptr = std::shared_ptr<Options>;

    Options();

    [[nodiscard]] LauncherHideMode hide_mode() const { return hide_mode_; }
    void set_hide_mode(LauncherHideMode v) { SetOption(hide_mode_, v); }

    [[nodiscard]] LaunchAnimation launch_animation() const { return launch_animation_; }
    void set_launch_animation(LaunchAnimation v) { SetOption(launch_animation_, v); }

    [[nodiscard]] UrgentAnimation urgent_animation() const { return urgent_animation_; }
    void set_urgent_animation(UrgentAnimation v) { SetOption(urgent_animation_, v); }

    [[nodiscard]] AutoHideAnimation auto_hide_animation() const { return auto_hide_animation_; }
    void set_auto_hide_animation(AutoHideAnimation v) { SetOption(auto_hide_animation_, v); }

    [[nodiscard]] BacklightMode backlight_mode() const { return backlight_mode_; }
    void set_backlight_mode(BacklightMode v) { SetOption(backlight_mode_, v); }

    [[nodiscard]] RevealTrigger reveal_trigger() const { return reveal_trigger_; }
    void set_reveal_trigger(RevealTrigger v) { SetOption(reveal_trigger_, v); }

    [[nodiscard]] nux::RGBA background_color() const { return background_color_; }
    void set_background_color(nux::RGBA const &v) { SetOption(background_color_, v); }

    [[nodiscard]] float background_alpha() const { return background_alpha_; }
    void set_background_alpha(float v) { SetOption(background_alpha_, v); }

    [[nodiscard]] int icon_size() const { return icon_size_; }
    void set_icon_size(int v) { SetOption(icon_size_, v); }

    [[nodiscard]] int tile_size() const { return tile_size_; }
    void set_tile_size(int v) { SetOption(tile_size_, v); }

    [[nodiscard]] int super_tap_duration() const { return super_tap_duration_; }
    void set_super_tap_duration(int v) { SetOption(super_tap_duration_, v); }

    [[nodiscard]] int edge_decay_rate() const { return edge_decay_rate_; }
    void set_edge_decay_rate(int v) { SetOption(edge_decay_rate_, v); }

    [[nodiscard]] int edge_overcome_pressure() const { return edge_overcome_pressure_; }
    void set_edge_overcome_pressure(int v) { SetOption(edge_overcome_pressure_, v); }

    [[nodiscard]] int edge_stop_velocity() const { return edge_stop_velocity_; }
    void set_edge_stop_velocity(int v) { SetOption(edge_stop_velocity_, v); }

    [[nodiscard]] int edge_reveal_pressure() const { return edge_reveal_pressure_; }
    void set_edge_reveal_pressure(int v) { SetOption(edge_reveal_pressure_, v); }

    [[nodiscard]] float edge_responsiveness() const { return edge_responsiveness_; }
    void set_edge_responsiveness(float v) { SetOption(edge_responsiveness_, v); }

    [[nodiscard]] unsigned edge_passed_disabled_ms() const { return edge_passed_disabled_ms_; }
    void set_edge_passed_disabled_ms(unsigned v) { SetOption(edge_passed_disabled_ms_, v); }

    [[nodiscard]] bool edge_resist() const { return edge_resist_; }
    void set_edge_resist(bool v) { SetOption(edge_resist_, v); }

    [[nodiscard]] bool show_for_all() const { return show_for_all_; }
    void set_show_for_all(bool v) { SetOption(show_for_all_, v); }

    [[nodiscard]] bool scroll_inactive_icons() const { return scroll_inactive_icons_; }
    void set_scroll_inactive_icons(bool v) { SetOption(scroll_inactive_icons_, v); }

    [[nodiscard]] bool minimize_window_on_click() const { return minimize_window_on_click_; }
    void set_minimize_window_on_click(bool v) { SetOption(minimize_window_on_click_, v); }

    nux::SimpleSignal<void()> option_changed;

    private:
    template <typename T> void SetOption(T &field, T const &value)
    {
        if (field != value) {
            field = value;
            option_changed.emit();
        }
    }

    LauncherHideMode hide_mode_;
    LaunchAnimation launch_animation_;
    UrgentAnimation urgent_animation_;
    AutoHideAnimation auto_hide_animation_;
    BacklightMode backlight_mode_;
    RevealTrigger reveal_trigger_;
    nux::RGBA background_color_;
    float background_alpha_;
    int icon_size_;
    int tile_size_;
    int super_tap_duration_;
    int edge_decay_rate_;
    int edge_overcome_pressure_;
    int edge_stop_velocity_;
    int edge_reveal_pressure_;
    float edge_responsiveness_;
    unsigned edge_passed_disabled_ms_;
    bool edge_resist_;
    bool show_for_all_;
    bool scroll_inactive_icons_;
    bool minimize_window_on_click_;
};

}

#endif // LAUNCHEROPTIONS_H
