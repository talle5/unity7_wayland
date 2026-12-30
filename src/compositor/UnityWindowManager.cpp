#include "UnityWindowManager.h"

#include <miral/application_info.h>
#include <miral/window_info.h>
#include <miral/window_specification.h>
#include <miral/zone.h>

#include <algorithm>
#include <iostream>

namespace unity::wm {
namespace {

constexpr int kFallbackLauncherWidth = 64;
constexpr int kFallbackTopPanelHeight = 24;

bool IsMaximizedState(MirWindowState state) {
    return state == mir_window_state_maximized || state == mir_window_state_horizmaximized ||
           state == mir_window_state_vertmaximized;
}

bool IsMinimizedState(MirWindowState state) {
    return state == mir_window_state_minimized || state == mir_window_state_hidden;
}

}  // namespace

void UnityWindowManagerBridge::SetShellSession(std::weak_ptr<mir::scene::Session> session) {
    std::lock_guard<std::mutex> lock(session_mutex_);
    shell_session_ = std::move(session);
}

bool UnityWindowManagerBridge::IsShellSession(miral::Application const& app) const {
    if (!app) {
        return false;
    }
    std::lock_guard<std::mutex> lock(session_mutex_);
    auto locked = shell_session_.lock();
    return locked && locked == app;
}

void UnityWindowManagerBridge::UpdateDesktopState(DesktopState state) {
    std::function<void()> cb;
    {
        std::lock_guard<std::mutex> lock(state_mutex_);
        state_ = std::move(state);
        cb = state_changed_cb_;
    }
    if (cb) {
        cb();
    }
}

DesktopState UnityWindowManagerBridge::GetDesktopState() const {
    std::lock_guard<std::mutex> lock(state_mutex_);
    return state_;
}

void UnityWindowManagerBridge::SetStateChangedCallback(std::function<void()> cb) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    state_changed_cb_ = std::move(cb);
}

void UnityWindowManagerBridge::SetWindowActionCallbacks(
    std::function<void(std::vector<uint64_t> const&)> activate_or_toggle_cb,
    std::function<void(uint64_t)> close_cb, std::function<void(uint64_t)> minimize_cb,
    std::function<void(uint64_t)> toggle_maximize_cb) {
    std::lock_guard<std::mutex> lock(action_mutex_);
    activate_or_toggle_cb_ = std::move(activate_or_toggle_cb);
    close_cb_ = std::move(close_cb);
    minimize_cb_ = std::move(minimize_cb);
    toggle_maximize_cb_ = std::move(toggle_maximize_cb);
}

void UnityWindowManagerBridge::ActivateOrToggleAppWindows(std::vector<uint64_t> const& window_ids) {
    std::function<void(std::vector<uint64_t> const&)> cb;
    {
        std::lock_guard<std::mutex> lock(action_mutex_);
        cb = activate_or_toggle_cb_;
    }
    if (cb) {
        cb(window_ids);
    }
}

void UnityWindowManagerBridge::CloseWindow(uint64_t window_id) {
    std::function<void(uint64_t)> cb;
    {
        std::lock_guard<std::mutex> lock(action_mutex_);
        cb = close_cb_;
    }
    if (cb) {
        cb(window_id);
    }
}

void UnityWindowManagerBridge::MinimizeWindow(uint64_t window_id) {
    std::function<void(uint64_t)> cb;
    {
        std::lock_guard<std::mutex> lock(action_mutex_);
        cb = minimize_cb_;
    }
    if (cb) {
        cb(window_id);
    }
}

void UnityWindowManagerBridge::ToggleMaximizeWindow(uint64_t window_id) {
    std::function<void(uint64_t)> cb;
    {
        std::lock_guard<std::mutex> lock(action_mutex_);
        cb = toggle_maximize_cb_;
    }
    if (cb) {
        cb(window_id);
    }
}

UnityWindowManager::UnityWindowManager(miral::WindowManagerTools const& tools,
                                       UnityWindowManagerBridge& bridge)
    : miral::FloatingWindowManager(tools), bridge_(bridge) {
    bridge_.SetWindowActionCallbacks(
        [this](std::vector<uint64_t> const& ids) { ActivateOrToggleWindows(ids); },
        [this](uint64_t id) { CloseTrackedWindow(id); },
        [this](uint64_t id) { MinimizeTrackedWindow(id); },
        [this](uint64_t id) { ToggleMaximizeTrackedWindow(id); });
}

UnityWindowManager::~UnityWindowManager() {
    bridge_.SetWindowActionCallbacks({}, {}, {}, {});
}

bool UnityWindowManager::IsUserWindow(miral::WindowInfo const& info) const {
    miral::Window const& win = info.window();
    if (!static_cast<bool>(win)) {
        return false;
    }

    if (bridge_.IsShellSession(win.application())) {
        return false;
    }

    if (info.state() == mir_window_state_attached) {
        return false;
    }

    MirWindowType const type = info.type();
    if (type != mir_window_type_normal && type != mir_window_type_freestyle) {
        return false;
    }

    if (static_cast<bool>(info.parent())) {
        return false;
    }

    return true;
}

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
    auto const pos = win.top_left();
    int const dx = std::max(0, work.top_left.x.as_int() - pos.x.as_int());
    int const dy = std::max(0, work.top_left.y.as_int() - pos.y.as_int());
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

    auto const work = EffectiveWorkArea();
    int const work_x = work.top_left.x.as_int();
    int const work_y = work.top_left.y.as_int();
    int const work_w = work.size.width.as_int();
    int const work_h = work.size.height.as_int();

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
    int const work_x = work.top_left.x.as_int();
    int const work_y = work.top_left.y.as_int();
    int const work_w = work.size.width.as_int();
    int const work_h = work.size.height.as_int();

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

bool UnityWindowManager::handle_pointer_event(MirPointerEvent const* event) {
    bool const handled = miral::FloatingWindowManager::handle_pointer_event(event);
    if (miral::Window const active = tools.active_window(); static_cast<bool>(active)) {
        ClampWindowToWorkArea(active);
    }
    return handled;
}

void UnityWindowManager::EnsureTracked(miral::WindowInfo const& info, bool log_new) {
    if (!IsUserWindow(info)) {
        return;
    }

    miral::Window const& win = info.window();
    auto it = std::find_if(tracked_windows_.begin(), tracked_windows_.end(),
                           [&win](auto const& entry) { return entry.second == win; });
    if (it != tracked_windows_.end()) {
        return;
    }

    uint64_t const id = next_id_++;
    tracked_windows_.emplace_back(id, win);

    if (log_new) {
        std::string app_id = info.application_id();
        if (app_id.empty()) {
            app_id = miral::name_of(win.application());
        }
        auto const pos = win.top_left();
        std::cout << "[Unity-WM] New window id=" << id << " app_id=\"" << app_id << "\" title=\""
                  << info.name() << "\" pos=(" << pos.x.as_int() << "," << pos.y.as_int() << ")"
                  << std::endl;
    }
}

void UnityWindowManager::advise_new_window(miral::WindowInfo const& window_info) {
    miral::FloatingWindowManager::advise_new_window(window_info);
    EnsureTracked(window_info, true);
    PublishSnapshot();
}

void UnityWindowManager::handle_window_ready(miral::WindowInfo& window_info) {
    if (IsUserWindow(window_info)) {
        uint64_t const id = FindTrackedId(window_info.window());
        if (id != 0 && minimized_ids_.contains(id)) {
            ApplyClipRecursive(window_info, mir::geometry::Rectangle{{0, 0}, {0, 0}});
            return;
        }
    }
    miral::FloatingWindowManager::handle_window_ready(window_info);
    ClampWindowToWorkArea(window_info.window());
    EnsureTracked(window_info, true);
    PublishSnapshot();
}

void UnityWindowManager::handle_modify_window(miral::WindowInfo& window_info,
                                              miral::WindowSpecification const& modifications) {
    if (IsUserWindow(window_info)) {
        if (modifications.state().has_value() && IsMinimizedState(*modifications.state())) {
            EnsureTracked(window_info, false);
            MinimizeWindowLocked(window_info, FindTrackedId(window_info.window()));
            PublishSnapshot();
            return;
        }

        uint64_t const id = FindTrackedId(window_info.window());
        if (id != 0 && minimized_ids_.contains(id)) {
            miral::WindowSpecification clamped = modifications;
            clamped.state() = mir_window_state_hidden;
            clamped.focus_mode() = mir_focus_mode_disabled;
            miral::FloatingWindowManager::handle_modify_window(window_info, clamped);
            ApplyClipRecursive(window_info, mir::geometry::Rectangle{{0, 0}, {0, 0}});
            PublishSnapshot();
            return;
        }
    }

    miral::FloatingWindowManager::handle_modify_window(window_info, modifications);
    if (modifications.name().has_value() || modifications.application_id().has_value() ||
        modifications.state().has_value()) {
        EnsureTracked(window_info, false);
        PublishSnapshot();
    }
}

void UnityWindowManager::advise_focus_gained(miral::WindowInfo const& window_info) {
    if (IsUserWindow(window_info)) {
        uint64_t const id = FindTrackedId(window_info.window());
        if (id != 0 && minimized_ids_.contains(id)) {
            FocusNextVisibleWindow(window_info.window());
            PublishSnapshot();
            return;
        }
    }
    miral::FloatingWindowManager::advise_focus_gained(window_info);
    PublishSnapshot();
}

void UnityWindowManager::advise_focus_lost(miral::WindowInfo const& window_info) {
    miral::FloatingWindowManager::advise_focus_lost(window_info);
    PublishSnapshot();
}

void UnityWindowManager::advise_state_change(miral::WindowInfo const& window_info,
                                             MirWindowState state) {
    miral::FloatingWindowManager::advise_state_change(window_info, state);
    PublishSnapshot();
}

void UnityWindowManager::advise_delete_window(miral::WindowInfo const& window_info) {
    miral::Window const& win = window_info.window();
    auto it = std::find_if(tracked_windows_.begin(), tracked_windows_.end(),
                           [&win](auto const& entry) { return entry.second == win; });
    if (it != tracked_windows_.end()) {
        std::string app_id = window_info.application_id();
        if (app_id.empty()) {
            app_id = miral::name_of(win.application());
        }
        std::cout << "[Unity-WM] Closed window "
                     "id="
                  << it->first << " app_id=\"" << app_id << "\" title=\"" << window_info.name()
                  << "\"" << std::endl;
        pre_minimize_states_.erase(it->first);
        minimized_ids_.erase(it->first);
        tracked_windows_.erase(it);
    }

    miral::FloatingWindowManager::advise_delete_window(window_info);
    PublishSnapshot();
}

void UnityWindowManager::advise_application_zone_update(miral::Zone const& updated,
                                                        miral::Zone const& original) {
    miral::FloatingWindowManager::advise_application_zone_update(updated, original);
    for (auto const& [id, win] : tracked_windows_) {
        (void)id;
        ClampWindowToWorkArea(win);
    }
}

uint64_t UnityWindowManager::FindTrackedId(miral::Window const& win) const {
    auto it = std::find_if(tracked_windows_.begin(), tracked_windows_.end(),
                           [&win](auto const& entry) { return entry.second == win; });
    return (it != tracked_windows_.end()) ? it->first : 0;
}

void UnityWindowManager::ApplyClipRecursive(miral::WindowInfo& info,
                                            std::optional<mir::geometry::Rectangle> const& clip) {
    info.clip_area(clip);
    for (miral::Window const& child : info.children()) {
        if (static_cast<bool>(child)) {
            ApplyClipRecursive(tools.info_for(child), clip);
        }
    }
}

void UnityWindowManager::FocusNextVisibleWindow(miral::Window const& excluding) {
    for (auto it = tracked_windows_.rbegin(); it != tracked_windows_.rend(); ++it) {
        uint64_t const id = it->first;
        miral::Window const& candidate = it->second;
        if (!static_cast<bool>(candidate) || candidate == excluding) {
            continue;
        }
        if (minimized_ids_.contains(id)) {
            continue;
        }
        auto const& cinfo = tools.info_for(candidate);
        if (!IsUserWindow(cinfo) || IsMinimizedState(cinfo.state())) {
            continue;
        }
        tools.select_active_window(candidate);
        tools.raise_tree(candidate);
        return;
    }
    tools.select_active_window({});
}

void UnityWindowManager::MinimizeWindowLocked(miral::WindowInfo& info, uint64_t id) {
    MirWindowState const cur = info.state();
    if (id != 0) {
        if (!minimized_ids_.contains(id) && !IsMinimizedState(cur)) {
            pre_minimize_states_[id] = IsMaximizedState(cur) ? cur : mir_window_state_restored;
        }
        minimized_ids_.insert(id);
    }

    ApplyClipRecursive(info, mir::geometry::Rectangle{{0, 0}, {0, 0}});

    miral::WindowSpecification spec;
    spec.state() = mir_window_state_hidden;
    spec.focus_mode() = mir_focus_mode_disabled;
    tools.modify_window(info, spec);
    tools.send_tree_to_back(info.window());
    FocusNextVisibleWindow(info.window());
}

void UnityWindowManager::RestoreWindowLocked(miral::WindowInfo& info, uint64_t id) {
    minimized_ids_.erase(id);
    MirWindowState target_state = mir_window_state_restored;
    if (auto it = pre_minimize_states_.find(id); it != pre_minimize_states_.end()) {
        target_state = it->second;
        pre_minimize_states_.erase(it);
    }

    ApplyClipRecursive(info, std::nullopt);

    miral::WindowSpecification spec;
    spec.focus_mode() = mir_focus_mode_focusable;
    spec.state() = target_state;
    tools.place_and_size_for_state(spec, info);
    tools.modify_window(info, spec);
    tools.select_active_window(info.window());
    tools.raise_tree(info.window());
}

void UnityWindowManager::PublishSnapshot() {
    std::erase_if(tracked_windows_,
                  [](auto const& entry) { return !static_cast<bool>(entry.second); });

    miral::Window const active_win = tools.active_window();
    DesktopState state;
    state.active_title.clear();

    for (auto const& [id, win] : tracked_windows_) {
        auto const& info = tools.info_for(win);
        if (!IsUserWindow(info)) {
            continue;
        }

        std::string app_id = info.application_id();
        if (app_id.empty()) {
            app_id = miral::name_of(win.application());
        }

        std::string title = info.name();
        if (title.empty()) {
            title = !app_id.empty() ? app_id : "Application";
        }

        MirWindowState const win_state = info.state();
        bool const is_minimized = minimized_ids_.contains(id) || IsMinimizedState(win_state);
        bool const is_active = (win == active_win) && !is_minimized;
        bool const is_maximized = IsMaximizedState(win_state);

        state.windows.push_back(WindowEntry{
            .id = id,
            .app_id = app_id,
            .title = title,
            .pid = miral::pid_of(win.application()),
            .active = is_active,
            .minimized = is_minimized,
            .maximized = is_maximized,
        });

        if (is_active) {
            state.active_title = title;
            state.active_app_id = app_id;
            state.active_window_id = id;
            state.active_window_maximized = is_maximized;
        }
    }

    if (state.active_title.empty()) {
        state.active_title = "Unity Desktop";
    }

    bridge_.UpdateDesktopState(std::move(state));
}

void UnityWindowManager::ActivateOrToggleWindows(std::vector<uint64_t> const& ids) {
    if (ids.empty()) {
        return;
    }

    tools.invoke_under_lock([this, ids]() {
        std::vector<std::pair<uint64_t, miral::Window>> targets;
        targets.reserve(ids.size());

        for (uint64_t id : ids) {
            auto it = std::find_if(tracked_windows_.begin(), tracked_windows_.end(),
                                   [id](auto const& entry) { return entry.first == id; });
            if (it != tracked_windows_.end() && static_cast<bool>(it->second)) {
                targets.emplace_back(it->first, it->second);
            }
        }

        if (targets.empty()) {
            return;
        }

        miral::Window const active_win = tools.active_window();
        int active_idx = -1;
        for (std::size_t i = 0; i < targets.size(); ++i) {
            if (targets[i].second == active_win) {
                active_idx = static_cast<int>(i);
                break;
            }
        }

        if (targets.size() == 1 && active_idx == 0) {
            auto& info = tools.info_for(targets[0].second);
            if (!minimized_ids_.contains(targets[0].first) && !IsMinimizedState(info.state())) {
                MinimizeWindowLocked(info, targets[0].first);
                PublishSnapshot();
                return;
            }
        }

        auto target = targets[0];
        if (targets.size() > 1 && active_idx >= 0) {
            target = targets[(static_cast<std::size_t>(active_idx) + 1) % targets.size()];
        }

        auto& info = tools.info_for(target.second);
        if (minimized_ids_.contains(target.first) || IsMinimizedState(info.state())) {
            RestoreWindowLocked(info, target.first);
        } else {
            tools.select_active_window(target.second);
            tools.raise_tree(target.second);
        }
        PublishSnapshot();
    });
}

void UnityWindowManager::CloseTrackedWindow(uint64_t id) {
    tools.invoke_under_lock([this, id]() {
        auto it = std::find_if(tracked_windows_.begin(), tracked_windows_.end(),
                               [id](auto const& entry) { return entry.first == id; });
        if (it != tracked_windows_.end() && static_cast<bool>(it->second)) {
            tools.ask_client_to_close(it->second);
        }
    });
}

void UnityWindowManager::MinimizeTrackedWindow(uint64_t id) {
    tools.invoke_under_lock([this, id]() {
        auto it = std::find_if(tracked_windows_.begin(), tracked_windows_.end(),
                               [id](auto const& entry) { return entry.first == id; });
        if (it != tracked_windows_.end() && static_cast<bool>(it->second)) {
            auto& info = tools.info_for(it->second);
            MinimizeWindowLocked(info, it->first);
            PublishSnapshot();
        }
    });
}

void UnityWindowManager::ToggleMaximizeTrackedWindow(uint64_t id) {
    tools.invoke_under_lock([this, id]() {
        auto it = std::find_if(tracked_windows_.begin(), tracked_windows_.end(),
                               [id](auto const& entry) { return entry.first == id; });
        if (it != tracked_windows_.end() && static_cast<bool>(it->second)) {
            auto& info = tools.info_for(it->second);
            MirWindowState const next_state = IsMaximizedState(info.state())
                                                  ? mir_window_state_restored
                                                  : mir_window_state_maximized;
            miral::WindowSpecification spec;
            spec.state() = next_state;
            tools.place_and_size_for_state(spec, info);
            tools.modify_window(info, spec);
            tools.select_active_window(it->second);
            tools.raise_tree(it->second);
            PublishSnapshot();
        }
    });
}

}  // namespace unity::wm
