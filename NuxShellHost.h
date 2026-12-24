#pragma once

#include <atomic>

struct wl_display;

namespace unity::wm
{
class UnityWindowManagerBridge;
}

class NuxShellHost
{
    public:
    explicit NuxShellHost(unity::wm::UnityWindowManagerBridge &bridge);
    ~NuxShellHost();

    NuxShellHost(NuxShellHost const &)            = delete;
    NuxShellHost &operator=(NuxShellHost const &) = delete;

    void RunOnDisplay(struct wl_display *display);
    void Stop();
    void ToggleDash();
    void NotifyDesktopStateChanged();

    private:
    void SignalWakeup();

    unity::wm::UnityWindowManagerBridge &bridge_;
    std::atomic<bool> stop_requested_{false};
    std::atomic<bool> toggle_dash_pending_{false};
    std::atomic<bool> desktop_state_dirty_{false};
    std::atomic<int> wakeup_fd_{-1};
};
