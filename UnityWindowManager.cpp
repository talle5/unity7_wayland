#include "UnityWindowManager.h"

#include <miral/window_info.h>
#include <miral/window_specification.h>

#include <algorithm>
#include <iostream>

namespace unity::wm
{

void UnityWindowManagerBridge::SetShellSession(std::weak_ptr<mir::scene::Session> session)
{
    std::lock_guard<std::mutex> lock(session_mutex_);
    shell_session_ = std::move(session);
}

bool UnityWindowManagerBridge::IsShellSession(miral::Application const &app) const
{
    if (!app) {
        return false;
    }
    std::lock_guard<std::mutex> lock(session_mutex_);
    auto locked = shell_session_.lock();
    return locked && locked == app;
}

void UnityWindowManagerBridge::UpdateDesktopState(DesktopState state)
{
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

DesktopState UnityWindowManagerBridge::GetDesktopState() const
{
    std::lock_guard<std::mutex> lock(state_mutex_);
    return state_;
}

void UnityWindowManagerBridge::SetStateChangedCallback(std::function<void()> cb)
{
    std::lock_guard<std::mutex> lock(state_mutex_);
    state_changed_cb_ = std::move(cb);
}

void UnityWindowManagerBridge::SetWindowActionCallbacks(
    std::function<void(std::vector<uint64_t> const &)> activate_or_toggle_cb,
    std::function<void(uint64_t)> close_cb)
{
    std::lock_guard<std::mutex> lock(action_mutex_);
    activate_or_toggle_cb_ = std::move(activate_or_toggle_cb);
    close_cb_ = std::move(close_cb);
}

void UnityWindowManagerBridge::ActivateOrToggleAppWindows(std::vector<uint64_t> const &window_ids)
{
    std::function<void(std::vector<uint64_t> const &)> cb;
    {
        std::lock_guard<std::mutex> lock(action_mutex_);
        cb = activate_or_toggle_cb_;
    }
    if (cb) {
        cb(window_ids);
    }
}

void UnityWindowManagerBridge::CloseWindow(uint64_t window_id)
{
    std::function<void(uint64_t)> cb;
    {
        std::lock_guard<std::mutex> lock(action_mutex_);
        cb = close_cb_;
    }
    if (cb) {
        cb(window_id);
    }
}

UnityWindowManager::UnityWindowManager(miral::WindowManagerTools const &tools,
                                       UnityWindowManagerBridge &bridge)
    : miral::FloatingWindowManager(tools),
      bridge_(bridge)
{
    bridge_.SetWindowActionCallbacks(
        [this](std::vector<uint64_t> const &ids) { ActivateOrToggleWindows(ids); },
        [this](uint64_t id) { CloseTrackedWindow(id); });
}

UnityWindowManager::~UnityWindowManager()
{
    bridge_.SetWindowActionCallbacks({}, {});
}

bool UnityWindowManager::IsUserWindow(miral::WindowInfo const &info) const
{
    miral::Window const &win = info.window();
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

void UnityWindowManager::EnsureTracked(miral::WindowInfo const &info, bool log_new)
{
    if (!IsUserWindow(info)) {
        return;
    }

    miral::Window const &win = info.window();
    auto it = std::find_if(tracked_windows_.begin(), tracked_windows_.end(),
                           [&win](auto const &entry) { return entry.second == win; });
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
        std::cout << "[Unity-WM] New window id=" << id << " app_id=\"" << app_id
                  << "\" title=\"" << info.name() << "\"" << std::endl;
    }
}

void UnityWindowManager::advise_new_window(miral::WindowInfo const &window_info)
{
    miral::FloatingWindowManager::advise_new_window(window_info);
    EnsureTracked(window_info, true);
    PublishSnapshot();
}

void UnityWindowManager::handle_window_ready(miral::WindowInfo &window_info)
{
    miral::FloatingWindowManager::handle_window_ready(window_info);
    EnsureTracked(window_info, true);
    PublishSnapshot();
}

void UnityWindowManager::handle_modify_window(miral::WindowInfo &window_info,
                                              miral::WindowSpecification const &modifications)
{
    miral::FloatingWindowManager::handle_modify_window(window_info, modifications);
    if (modifications.name().has_value() || modifications.application_id().has_value()
        || modifications.state().has_value()) {
        EnsureTracked(window_info, false);
        PublishSnapshot();
    }
}

void UnityWindowManager::advise_focus_gained(miral::WindowInfo const &window_info)
{
    miral::FloatingWindowManager::advise_focus_gained(window_info);
    PublishSnapshot();
}

void UnityWindowManager::advise_focus_lost(miral::WindowInfo const &window_info)
{
    miral::FloatingWindowManager::advise_focus_lost(window_info);
    PublishSnapshot();
}

void UnityWindowManager::advise_state_change(miral::WindowInfo const &window_info,
                                             MirWindowState state)
{
    miral::FloatingWindowManager::advise_state_change(window_info, state);
    PublishSnapshot();
}

void UnityWindowManager::advise_delete_window(miral::WindowInfo const &window_info)
{
    miral::Window const &win = window_info.window();
    auto it = std::find_if(tracked_windows_.begin(), tracked_windows_.end(),
                           [&win](auto const &entry) { return entry.second == win; });
    if (it != tracked_windows_.end()) {
        std::string app_id = window_info.application_id();
        if (app_id.empty()) {
            app_id = miral::name_of(win.application());
        }
        std::cout << "[Unity-WM] Closed window id=" << it->first << " app_id=\"" << app_id
                  << "\" title=\"" << window_info.name() << "\"" << std::endl;
        tracked_windows_.erase(it);
    }

    miral::FloatingWindowManager::advise_delete_window(window_info);
    PublishSnapshot();
}

void UnityWindowManager::PublishSnapshot()
{
    std::erase_if(tracked_windows_, [](auto const &entry) {
        return !static_cast<bool>(entry.second);
    });

    miral::Window const active_win = tools.active_window();
    DesktopState state;
    state.active_title.clear();

    for (auto const &[id, win] : tracked_windows_) {
        auto const &info = tools.info_for(win);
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

        bool const is_active = (win == active_win);
        MirWindowState const win_state = info.state();
        bool const is_minimized =
            (win_state == mir_window_state_minimized || win_state == mir_window_state_hidden);

        state.windows.push_back(WindowEntry{
            .id = id,
            .app_id = app_id,
            .title = title,
            .pid = miral::pid_of(win.application()),
            .active = is_active,
            .minimized = is_minimized,
        });

        if (is_active) {
            state.active_title = title;
            state.active_app_id = app_id;
        }
    }

    if (state.active_title.empty()) {
        state.active_title = "Unity Desktop";
    }

    bridge_.UpdateDesktopState(std::move(state));
}

void UnityWindowManager::ActivateOrToggleWindows(std::vector<uint64_t> const &ids)
{
    if (ids.empty()) {
        return;
    }

    tools.invoke_under_lock([this, ids]() {
        std::vector<miral::Window> targets;
        targets.reserve(ids.size());

        for (uint64_t id : ids) {
            auto it = std::find_if(tracked_windows_.begin(), tracked_windows_.end(),
                                   [id](auto const &entry) { return entry.first == id; });
            if (it != tracked_windows_.end() && static_cast<bool>(it->second)) {
                targets.push_back(it->second);
            }
        }

        if (targets.empty()) {
            return;
        }

        miral::Window const active_win = tools.active_window();
        int active_idx = -1;
        for (std::size_t i = 0; i < targets.size(); ++i) {
            if (targets[i] == active_win) {
                active_idx = static_cast<int>(i);
                break;
            }
        }

        if (targets.size() == 1 && active_idx == 0) {
            auto &info = tools.info_for(targets[0]);
            MirWindowState const win_state = info.state();
            if (win_state != mir_window_state_minimized && win_state != mir_window_state_hidden) {
                miral::WindowSpecification spec;
                spec.state() = mir_window_state_minimized;
                tools.modify_window(info, spec);
                tools.focus_next_application();
                PublishSnapshot();
                return;
            }
        }

        miral::Window target = targets[0];
        if (targets.size() > 1 && active_idx >= 0) {
            target = targets[(static_cast<std::size_t>(active_idx) + 1) % targets.size()];
        }

        auto &info = tools.info_for(target);
        MirWindowState const win_state = info.state();
        if (win_state == mir_window_state_minimized || win_state == mir_window_state_hidden) {
            miral::WindowSpecification spec;
            spec.state() = mir_window_state_restored;
            tools.modify_window(info, spec);
        }

        tools.select_active_window(target);
        tools.raise_tree(target);
        PublishSnapshot();
    });
}

void UnityWindowManager::CloseTrackedWindow(uint64_t id)
{
    tools.invoke_under_lock([this, id]() {
        auto it = std::find_if(tracked_windows_.begin(), tracked_windows_.end(),
                               [id](auto const &entry) { return entry.first == id; });
        if (it != tracked_windows_.end() && static_cast<bool>(it->second)) {
            tools.ask_client_to_close(it->second);
        }
    });
}

} // namespace unity::wm
