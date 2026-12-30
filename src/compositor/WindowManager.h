#pragma once

#include <miral/application.h>
#include <miral/floating_window_manager.h>
#include <miral/window.h>
#include <sys/types.h>

#include <chrono>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace mir::scene {
class Session;
}

namespace unity::compositor {
class UnityBlurBridge;
}

namespace unity::wm {

namespace detail {
inline constexpr int kFallbackLauncherWidth = 64;
inline constexpr int kFallbackTopPanelHeight = 24;

struct WindowMeta {
    bool ssd = false;
};

inline bool IsMaximizedState(MirWindowState state) {
    return state == mir_window_state_maximized || state == mir_window_state_horizmaximized ||
           state == mir_window_state_vertmaximized;
}

inline bool IsMinimizedState(MirWindowState state) {
    return state == mir_window_state_minimized || state == mir_window_state_hidden;
}
}  // namespace detail

struct WindowEntry {
    uint64_t id = 0;
    std::string app_id;
    std::string title;
    pid_t pid = 0;
    bool active = false;
    bool minimized = false;
    bool maximized = false;
};

struct DesktopState {
    std::string active_title = "Unity Desktop";
    std::string active_app_id;
    uint64_t active_window_id = 0;
    bool active_window_maximized = false;
    std::vector<WindowEntry> windows;
};

class UnityWindowManagerBridge {
public:
    void SetShellSession(std::weak_ptr<mir::scene::Session> session);
    [[nodiscard]] bool IsShellSession(miral::Application const& app) const;

    void UpdateDesktopState(DesktopState state);
    [[nodiscard]] DesktopState GetDesktopState() const;

    void SetStateChangedCallback(std::function<void()> cb);
    void SetWindowActionCallbacks(
        std::function<void(std::vector<uint64_t> const&)> activate_or_toggle_cb,
        std::function<void(uint64_t)> close_cb, std::function<void(uint64_t)> minimize_cb,
        std::function<void(uint64_t)> toggle_maximize_cb);

    void ActivateOrToggleAppWindows(std::vector<uint64_t> const& window_ids);
    void CloseWindow(uint64_t window_id);
    void MinimizeWindow(uint64_t window_id);
    void ToggleMaximizeWindow(uint64_t window_id);

private:
    mutable std::mutex session_mutex_;
    std::weak_ptr<mir::scene::Session> shell_session_;

    mutable std::mutex state_mutex_;
    DesktopState state_;
    std::function<void()> state_changed_cb_;

    mutable std::mutex action_mutex_;
    std::function<void(std::vector<uint64_t> const&)> activate_or_toggle_cb_;
    std::function<void(uint64_t)> close_cb_;
    std::function<void(uint64_t)> minimize_cb_;
    std::function<void(uint64_t)> toggle_maximize_cb_;
};

class UnityWindowManager : public miral::FloatingWindowManager {
public:
    UnityWindowManager(miral::WindowManagerTools const& tools, UnityWindowManagerBridge& bridge,
                       std::shared_ptr<unity::compositor::UnityBlurBridge> blur_bridge = nullptr);
    ~UnityWindowManager() override;

    auto place_new_window(miral::ApplicationInfo const& app_info,
                          miral::WindowSpecification const& requested_specification)
        -> miral::WindowSpecification override;
    auto confirm_placement_on_display(miral::WindowInfo const& window_info,
                                      MirWindowState new_state,
                                      mir::geometry::Rectangle const& new_placement)
        -> mir::geometry::Rectangle override;
    bool handle_pointer_event(MirPointerEvent const* event) override;

    void handle_window_ready(miral::WindowInfo& window_info) override;
    void handle_modify_window(miral::WindowInfo& window_info,
                              miral::WindowSpecification const& modifications) override;

    void advise_new_window(miral::WindowInfo const& window_info) override;
    void advise_focus_gained(miral::WindowInfo const& window_info) override;
    void advise_focus_lost(miral::WindowInfo const& window_info) override;
    void advise_state_change(miral::WindowInfo const& window_info, MirWindowState state) override;
    void advise_delete_window(miral::WindowInfo const& window_info) override;
    void advise_application_zone_update(miral::Zone const& updated,
                                        miral::Zone const& original) override;

private:
    [[nodiscard]] bool IsUserWindow(miral::WindowInfo const& info) const;
    [[nodiscard]] bool IsSsdWindow(miral::WindowInfo const& info) const;
    void MarkSsdWindow(miral::WindowInfo& info);
    [[nodiscard]] mir::geometry::Rectangle EffectiveWorkArea() const;
    void ClampWindowToWorkArea(miral::Window const& win);
    void EnsureTracked(miral::WindowInfo const& info, bool log_new);
    [[nodiscard]] uint64_t FindTrackedId(miral::Window const& win) const;
    void ApplyClipRecursive(miral::WindowInfo& info,
                            std::optional<mir::geometry::Rectangle> const& clip);
    void FocusNextVisibleWindow(miral::Window const& excluding);
    void MinimizeWindowLocked(miral::WindowInfo& info, uint64_t id);
    void RestoreWindowLocked(miral::WindowInfo& info, uint64_t id);
    void PublishSnapshot();
    void PublishDecorations();
    void ActivateOrToggleWindows(std::vector<uint64_t> const& ids);
    void CloseTrackedWindow(uint64_t id);
    void MinimizeTrackedWindow(uint64_t id);
    void ToggleMaximizeTrackedWindow(uint64_t id);

    UnityWindowManagerBridge& bridge_;
    std::shared_ptr<unity::compositor::UnityBlurBridge> blur_bridge_;
    std::vector<std::pair<uint64_t, miral::Window>> tracked_windows_;
    std::unordered_map<uint64_t, MirWindowState> pre_minimize_states_;
    std::unordered_set<uint64_t> minimized_ids_;
    uint64_t next_id_ = 1;
    int cascade_step_ = 0;

    uint64_t hovered_ssd_id_ = 0;
    int hovered_ssd_btn_ = -1;
    uint64_t pressed_ssd_id_ = 0;
    int pressed_ssd_btn_ = -1;
    uint64_t last_titlebar_click_id_ = 0;
    std::chrono::steady_clock::time_point last_titlebar_click_time_{};
};

}  // namespace unity::wm
