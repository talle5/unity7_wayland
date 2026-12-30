#include "WindowManager.h"

namespace unity::wm {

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

}  // namespace unity::wm
