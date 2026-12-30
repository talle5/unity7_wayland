#include <miral/toolkit_event.h>
#include <miral/window_info.h>
#include <miral/window_specification.h>

#include <iostream>

#include "BlurRenderer.h"
#include "WindowManager.h"

namespace unity::wm {

using namespace detail;

bool UnityWindowManager::IsSsdWindow(miral::WindowInfo const& info) const {
    if (auto meta = std::static_pointer_cast<WindowMeta>(info.userdata())) {
        return meta->ssd;
    }
    return false;
}

void UnityWindowManager::MarkSsdWindow(miral::WindowInfo& info) {
    if (IsSsdWindow(info)) {
        return;
    }
    info.userdata(std::make_shared<WindowMeta>(WindowMeta{.ssd = true}));
    std::cout << "[Unity-SSD] Enabled Ambiance SSD for window \"" << info.name() << "\" ("
              << info.application_id() << ")" << std::endl;
}

bool UnityWindowManager::handle_pointer_event(MirPointerEvent const* event) {
    using namespace miral::toolkit;
    float const px = mir_pointer_event_axis_value(event, mir_pointer_axis_x);
    float const py = mir_pointer_event_axis_value(event, mir_pointer_axis_y);
    auto const action = mir_pointer_event_action(event);
    bool const left_down = (action == mir_pointer_action_button_down) &&
                           mir_pointer_event_button_state(event, mir_pointer_button_primary);
    bool const left_up = (action == mir_pointer_action_button_up) &&
                         !mir_pointer_event_button_state(event, mir_pointer_button_primary);

    miral::Window const top_win = tools.window_at({static_cast<int>(px), static_cast<int>(py)});
    bool covered_by_shell = false;
    if (static_cast<bool>(top_win)) {
        auto const& top_info = tools.info_for(top_win);
        covered_by_shell =
            !IsUserWindow(top_info) && top_info.depth_layer() != mir_depth_layer_background;
    }

    auto hit_test = [&](uint64_t& out_id, miral::Window& out_win, int& out_btn) -> bool {
        out_id = 0;
        out_win = {};
        out_btn = -1;
        if (covered_by_shell) {
            return false;
        }
        auto const active_win = tools.active_window();

        auto check_one = [&](uint64_t id, miral::Window const& win) -> bool {
            if (!static_cast<bool>(win) || minimized_ids_.contains(id)) {
                return false;
            }
            if (win != active_win && static_cast<bool>(top_win) && top_win == active_win) {
                return false;
            }
            auto const& info = tools.info_for(win);
            if (!IsUserWindow(info) || !IsSsdWindow(info)) {
                return false;
            }
            MirWindowState const st = info.state();
            if (IsMinimizedState(st) || IsMaximizedState(st) || st == mir_window_state_fullscreen) {
                return false;
            }
            auto const pos = win.top_left();
            auto const sz = win.size();
            float const wx = static_cast<float>(pos.x.as_int());
            float const ty =
                static_cast<float>(pos.y.as_int() - unity::compositor::kSsdTitlebarHeight);
            float const ww = static_cast<float>(sz.width.as_int());
            float const th = static_cast<float>(unity::compositor::kSsdTitlebarHeight);
            if (px < wx || px > wx + ww || py < ty || py > ty + th) {
                return false;
            }
            out_id = id;
            out_win = win;
            float const by =
                ty + (th - static_cast<float>(unity::compositor::kSsdButtonSize)) * 0.5f;
            if (py >= by && py <= by + static_cast<float>(unity::compositor::kSsdButtonSize)) {
                for (int i = 0; i < 3; ++i) {
                    float const bx = wx + static_cast<float>(unity::compositor::kSsdButtonLeftPad +
                                                             i * unity::compositor::kSsdButtonStep);
                    if (px >= bx &&
                        px <= bx + static_cast<float>(unity::compositor::kSsdButtonSize)) {
                        out_btn = i;
                        break;
                    }
                }
            }
            return true;
        };

        for (auto const& [id, win] : tracked_windows_) {
            if (win == active_win && check_one(id, win)) {
                return true;
            }
        }
        for (auto it = tracked_windows_.rbegin(); it != tracked_windows_.rend(); ++it) {
            if (it->second != active_win && check_one(it->first, it->second)) {
                return true;
            }
        }
        return false;
    };

    uint64_t hit_id = 0;
    miral::Window hit_win;
    int hit_btn = -1;
    bool const over_titlebar = hit_test(hit_id, hit_win, hit_btn);

    if (hit_id != hovered_ssd_id_ || hit_btn != hovered_ssd_btn_) {
        hovered_ssd_id_ = hit_id;
        hovered_ssd_btn_ = hit_btn;
        PublishDecorations();
    }

    if (left_down && over_titlebar) {
        tools.select_active_window(hit_win);
        tools.raise_tree(hit_win);
        if (hit_btn >= 0) {
            pressed_ssd_id_ = hit_id;
            pressed_ssd_btn_ = hit_btn;
            PublishDecorations();
            return true;
        }

        auto const now = std::chrono::steady_clock::now();
        auto const elapsed =
            std::chrono::duration_cast<std::chrono::milliseconds>(now - last_titlebar_click_time_)
                .count();
        if (last_titlebar_click_id_ == hit_id && elapsed > 0 && elapsed <= 350) {
            last_titlebar_click_id_ = 0;
            auto& info = tools.info_for(hit_win);
            miral::WindowSpecification spec;
            spec.state() = IsMaximizedState(info.state()) ? mir_window_state_restored
                                                          : mir_window_state_maximized;
            tools.place_and_size_for_state(spec, info);
            tools.modify_window(info, spec);
            PublishSnapshot();
            return true;
        }

        last_titlebar_click_id_ = hit_id;
        last_titlebar_click_time_ = now;
        begin_pointer_move(tools.info_for(hit_win), mir_pointer_event_input_event(event));
        PublishDecorations();
        return true;
    }

    if (left_up && pressed_ssd_btn_ >= 0) {
        uint64_t const pid = pressed_ssd_id_;
        int const pbtn = pressed_ssd_btn_;
        pressed_ssd_id_ = 0;
        pressed_ssd_btn_ = -1;

        if (over_titlebar && hit_id == pid && hit_btn == pbtn) {
            if (pbtn == 0) {
                tools.ask_client_to_close(hit_win);
            } else if (pbtn == 1) {
                MinimizeWindowLocked(tools.info_for(hit_win), pid);
                PublishSnapshot();
            } else if (pbtn == 2) {
                auto& info = tools.info_for(hit_win);
                miral::WindowSpecification spec;
                spec.state() = IsMaximizedState(info.state()) ? mir_window_state_restored
                                                              : mir_window_state_maximized;
                tools.place_and_size_for_state(spec, info);
                tools.modify_window(info, spec);
                PublishSnapshot();
            }
        }
        PublishDecorations();
        return true;
    }

    if (over_titlebar && (mir_pointer_event_buttons(event) == 0 || pressed_ssd_btn_ >= 0)) {
        return true;
    }

    bool const handled = miral::FloatingWindowManager::handle_pointer_event(event);
    if (miral::Window const active = tools.active_window(); static_cast<bool>(active)) {
        ClampWindowToWorkArea(active);
    }
    if (mir_pointer_event_buttons(event) != 0) {
        PublishDecorations();
    }
    return handled;
}

void UnityWindowManager::PublishDecorations() {
    if (!blur_bridge_) {
        return;
    }

    miral::Window const active_win = tools.active_window();
    std::vector<unity::compositor::WindowDecoration> decos;
    decos.reserve(tracked_windows_.size());

    for (auto const& [id, win] : tracked_windows_) {
        if (!static_cast<bool>(win) || minimized_ids_.contains(id)) {
            continue;
        }
        auto const& info = tools.info_for(win);
        if (!IsUserWindow(info) || !IsSsdWindow(info)) {
            continue;
        }
        MirWindowState const st = info.state();
        if (IsMinimizedState(st) || IsMaximizedState(st) || st == mir_window_state_fullscreen) {
            continue;
        }
        auto const pos = win.top_left();
        auto const sz = win.size();
        std::string title = info.name();
        if (title.empty()) {
            title = info.application_id();
        }
        decos.push_back(unity::compositor::WindowDecoration{
            .id = id,
            .win_x = pos.x.as_int(),
            .win_y = pos.y.as_int(),
            .win_w = sz.width.as_int(),
            .win_h = sz.height.as_int(),
            .active = (win == active_win),
            .hovered_button = (id == hovered_ssd_id_) ? hovered_ssd_btn_ : -1,
            .pressed_button = (id == pressed_ssd_id_) ? pressed_ssd_btn_ : -1,
            .title = std::move(title),
        });
    }

    blur_bridge_->SetDecorations(std::move(decos));
}

}  // namespace unity::wm
