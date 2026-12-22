#pragma once

#include <atomic>
#include <string>
#include <thread>

struct _GMainLoop;
typedef struct _GMainLoop GMainLoop;

class NuxShellHost
{
public:
    NuxShellHost() = default;
    ~NuxShellHost();

    NuxShellHost(NuxShellHost const &) = delete;
    NuxShellHost &operator=(NuxShellHost const &) = delete;

    void Start(std::string const &wayland_display);
    void Stop();

private:
    void Run(std::string wayland_display);

    std::thread thread_;
    std::atomic<bool> running_{false};
    std::atomic<bool> stop_requested_{false};
    std::atomic<GMainLoop *> loop_{nullptr};
};
