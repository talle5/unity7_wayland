#include <miral/application_info.h>
#include <miral/window_info.h>
#include <miral/window_specification.h>
#include <miral/zone.h>

#include <algorithm>

#include "BlurRenderer.h"
#include "WindowManager.h"

namespace unity::wm {

using namespace detail;

mir::geometry::Rectangle UnityWindowManager::EffectiveWorkArea() const {
    auto const zone = tools.active_application_zone().extents();
    auto const out = const_cast<miral::WindowManagerTools&>(tools).active_output();

    int const left =
        std::max(zone.top_left.x.as_int(), out.top_left.x.as_int() + kFallbackLauncherWidth);
    int const top =
        std::max(zone.top_left.y.as_int(), out.top_left.y.as_int() + kFallbackTopPanelHeight);
    int const right = (zone.size.width.as_int() > 0)
                          ? (zone.top_left.x.as_int() + zone.size.width.as_int())
                          : (out.top_left.x.as_int() + out.size.width.as_int());
    int const bottom = (zone.size.height.as_int() > 0)
                           ? (zone.top_left.y.as_int() + zone.size.height.as_int())
                           : (out.top_left.y.as_int() + out.size.height.as_int());

    return mir::geometry::Rectangle{
        mir::geometry::Point{mir::geometry::X{left}, mir::geometry::Y{top}},
        mir::geometry::Size{mir::geometry::Width{std::max(1, right - left)},
                            mir::geometry::Height{std::max(1, bottom - top)}}};
}

void UnityWindowManager::ClampWindowToWorkArea(miral::Window const& win) {
    if (!static_cast<bool>(win)) {
        return;
    }

    auto const& info = tools.info_for(win);
    if (!IsUserWindow(info)) {
        return;
    }

    MirWindowState const win_state = info.state();
    if (win_state == mir_window_state_fullscreen || win_state == mir_window_state_minimized ||
        win_state == mir_window_state_hidden) {
        return;
    }

    auto const work = EffectiveWorkArea();
    int const top_pad = IsSsdWindow(info) && !IsMaximizedState(win_state)
                            ? unity::compositor::kSsdTitlebarHeight
                            : 0;
    auto const pos = win.top_left();
    int const dx = std::max(0, work.top_left.x.as_int() - pos.x.as_int());
    int const dy = std::max(0, work.top_left.y.as_int() + top_pad - pos.y.as_int());
    if (dx > 0 || dy > 0) {
        tools.drag_window(
            win, mir::geometry::Displacement{mir::geometry::DeltaX{dx}, mir::geometry::DeltaY{dy}});
    }
}

auto UnityWindowManager::place_new_window(miral::ApplicationInfo const& app_info,
                                          miral::WindowSpecification const& requested_specification)
    -> miral::WindowSpecification {
    auto spec = miral::FloatingWindowManager::place_new_window(app_info, requested_specification);

    if (bridge_.IsShellSession(app_info.application())) {
        return spec;
    }
    if (spec.state().has_value() && (*spec.state() == mir_window_state_attached ||
                                     *spec.state() == mir_window_state_fullscreen)) {
        return spec;
    }
    if (spec.type().has_value() && *spec.type() != mir_window_type_normal &&
        *spec.type() != mir_window_type_freestyle) {
        return spec;
    }
    if (spec.parent().has_value() && !spec.parent()->expired()) {
        return spec;
    }

    bool const wants_ssd = spec.server_side_decorated().value_or(false);
    if (wants_ssd) {
        spec.server_side_decorated() = false;
        spec.userdata() = std::make_shared<WindowMeta>(WindowMeta{.ssd = true});
    }

    auto const work = EffectiveWorkArea();
    int const top_pad = wants_ssd ? unity::compositor::kSsdTitlebarHeight : 0;
    int const work_x = work.top_left.x.as_int();
    int const work_y = work.top_left.y.as_int() + top_pad;
    int const work_w = work.size.width.as_int();
    int const work_h = std::max(1, work.size.height.as_int() - top_pad);

    int win_w = 640;
    int win_h = 480;
    if (spec.size().has_value()) {
        win_w = std::min(spec.size()->width.as_int(), work_w);
        win_h = std::min(spec.size()->height.as_int(), work_h);
        if (win_w != spec.size()->width.as_int() || win_h != spec.size()->height.as_int()) {
            spec.size() = mir::geometry::Size{mir::geometry::Width{std::max(1, win_w)},
                                              mir::geometry::Height{std::max(1, win_h)}};
        }
    }

    int const max_x = std::max(work_x, work_x + work_w - win_w);
    int const max_y = std::max(work_y, work_y + work_h - win_h);

    if (spec.top_left().has_value()) {
        int const clamped_x = std::clamp(spec.top_left()->x.as_int(), work_x, max_x);
        int const clamped_y = std::clamp(spec.top_left()->y.as_int(), work_y, max_y);
        spec.top_left() =
            mir::geometry::Point{mir::geometry::X{clamped_x}, mir::geometry::Y{clamped_y}};
    } else {
        int const step = cascade_step_;
        cascade_step_ = (cascade_step_ + 1) % 8;
        int const cx = std::clamp(work_x + 32 + step * 24, work_x, max_x);
        int const cy = std::clamp(work_y + 28 + step * 24, work_y, max_y);
        spec.top_left() = mir::geometry::Point{mir::geometry::X{cx}, mir::geometry::Y{cy}};
    }

    return spec;
}

auto UnityWindowManager::confirm_placement_on_display(miral::WindowInfo const& window_info,
                                                      MirWindowState new_state,
                                                      mir::geometry::Rectangle const& new_placement)
    -> mir::geometry::Rectangle {
    auto rect = miral::FloatingWindowManager::confirm_placement_on_display(window_info, new_state,
                                                                           new_placement);
    if (!IsUserWindow(window_info) || new_state == mir_window_state_fullscreen) {
        return rect;
    }

    auto const work = EffectiveWorkArea();
    int const top_pad = IsSsdWindow(window_info) && !IsMaximizedState(new_state)
                            ? unity::compositor::kSsdTitlebarHeight
                            : 0;
    int const work_x = work.top_left.x.as_int();
    int const work_y = work.top_left.y.as_int() + top_pad;
    int const work_w = work.size.width.as_int();
    int const work_h = std::max(1, work.size.height.as_int() - top_pad);

    int const w = std::min(rect.size.width.as_int(), work_w);
    int const h = std::min(rect.size.height.as_int(), work_h);
    int const max_x = std::max(work_x, work_x + work_w - w);
    int const max_y = std::max(work_y, work_y + work_h - h);
    int const x = std::clamp(rect.top_left.x.as_int(), work_x, max_x);
    int const y = std::clamp(rect.top_left.y.as_int(), work_y, max_y);

    return mir::geometry::Rectangle{
        mir::geometry::Point{mir::geometry::X{x}, mir::geometry::Y{y}},
        mir::geometry::Size{mir::geometry::Width{w}, mir::geometry::Height{h}}};
}

void UnityWindowManager::advise_application_zone_update(miral::Zone const& updated,
                                                        miral::Zone const& original) {
    miral::FloatingWindowManager::advise_application_zone_update(updated, original);
    for (auto const& [id, win] : tracked_windows_) {
        (void)id;
        ClampWindowToWorkArea(win);
    }
}

}  // namespace unity::wm
