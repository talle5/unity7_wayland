#pragma once

#include <atomic>
#include <memory>

struct wl_display;

namespace unity::compositor
{
class UnityBlurBridge;
}

namespace unity::wm
{
class UnityWindowManagerBridge;
}

class NuxShellHost
{
    public:
    explicit NuxShellHost(unity::wm::UnityWindowManagerBridge &bridge,
                          std::shared_ptr<unity::compositor::UnityBlurBridge> blur_bridge
                          = nullptr);
    ~NuxShellHost();

    NuxShellHost(NuxShellHost const &)            = delete;
    NuxShellHost &operator=(NuxShellHost const &) = delete;

    void RunOnDisplay(struct wl_display *display);
    void Stop();
    void ToggleDash();
    void SwitcherStep(bool forward);
    void SwitcherCommit();
    void SwitcherCancel();
    void NotifyDesktopStateChanged();

    private:
    void SignalWakeup();

    unity::wm::UnityWindowManagerBridge &bridge_;
    std::shared_ptr<unity::compositor::UnityBlurBridge> blur_bridge_;
    std::atomic<bool> stop_requested_{false};
    std::atomic<bool> toggle_dash_pending_{false};
    std::atomic<int> switcher_step_pending_{0}; // +1 next, -1 prev
    std::atomic<bool> switcher_commit_pending_{false};
    std::atomic<bool> switcher_cancel_pending_{false};
    std::atomic<bool> desktop_state_dirty_{false};
    std::atomic<int> wakeup_fd_{-1};
};
