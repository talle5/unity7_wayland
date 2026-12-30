#pragma once

#include <atomic>
#include <functional>
#include <memory>
#include <mutex>
#include <vector>

struct wl_display;

namespace unity::compositor {
class UnityBlurBridge;
}

namespace unity::wm {
class UnityWindowManagerBridge;
}

namespace unity::shell {
struct ShellClientState;
}

class NuxShellHost {
public:
    explicit NuxShellHost(
        unity::wm::UnityWindowManagerBridge& bridge,
        std::shared_ptr<unity::compositor::UnityBlurBridge> blur_bridge = nullptr);
    ~NuxShellHost();

    NuxShellHost(NuxShellHost const&) = delete;
    NuxShellHost& operator=(NuxShellHost const&) = delete;

    void RunOnDisplay(struct wl_display* display);
    void Stop();
    void ToggleDash();
    void SwitcherStep(bool forward);
    void SwitcherCommit();
    void SwitcherCancel();
    void NotifyDesktopStateChanged();

private:
    using Command = std::function<void(unity::shell::ShellClientState&)>;

    void PostCommand(Command cmd);
    void SignalWakeup();

    unity::wm::UnityWindowManagerBridge& bridge_;
    std::shared_ptr<unity::compositor::UnityBlurBridge> blur_bridge_;
    std::atomic<bool> stop_requested_{false};
    std::atomic<int> wakeup_fd_{-1};

    std::mutex cmd_mutex_;
    std::vector<Command> cmd_queue_;
};
