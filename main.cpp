#include "NuxShellHost.h"
#include "UnityBlurRenderer.h"
#include "UnityWindowManager.h"

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <memory>
#include <string>

#include <miral/add_init_callback.h>
#include <miral/append_keyboard_event_filter.h>
#include <miral/custom_renderer.h>
#include <miral/internal_client.h>
#include <miral/runner.h>
#include <miral/set_window_management_policy.h>
#include <miral/toolkit_event.h>
#include <miral/wayland_extensions.h>
#include <xkbcommon/xkbcommon-keysyms.h>

static void configure_nested_wayland()
{
    const char *host_display = std::getenv("WAYLAND_DISPLAY");
    if (!host_display || !*host_display) {
        return;
    }

    setenv("MIR_SERVER_WAYLAND_HOST", host_display, 0);
    setenv("MIR_SERVER_PLATFORM_DISPLAY_LIBS", "mir:wayland", 0);

    const char *runtime_dir = std::getenv("XDG_RUNTIME_DIR");
    if (runtime_dir && *runtime_dir) {
        for (int i = 0; i < 16; ++i) {
            std::string candidate = "wayland-" + std::to_string(i);
            if (candidate == host_display) {
                continue;
            }
            if (!std::filesystem::exists(std::filesystem::path(runtime_dir) / candidate)) {
                setenv("WAYLAND_DISPLAY", candidate.c_str(), 1);
                std::cout << "[Unity-Server] Modo Wayland aninhado: host=" << host_display
                          << " socket=" << candidate << std::endl;
                return;
            }
        }
    }
}

int main(int argc, char const *argv[])
{
    configure_nested_wayland();

    miral::MirRunner runner(argc, argv);
    unity::wm::UnityWindowManagerBridge wm_bridge;
    auto blur_bridge = std::make_shared<unity::compositor::UnityBlurBridge>();
    NuxShellHost shell_host(wm_bridge, blur_bridge);

    miral::CustomRenderer blur_renderer(
        [blur_bridge](std::unique_ptr<mir::graphics::gl::OutputSurface> output,
                      std::shared_ptr<mir::graphics::GLRenderingProvider> gl_provider)
            -> std::unique_ptr<mir::renderer::Renderer> {
            return std::make_unique<unity::compositor::UnityBlurRenderer>(
                std::move(gl_provider), std::move(output), blur_bridge);
        });

    wm_bridge.SetStateChangedCallback([&shell_host] { shell_host.NotifyDesktopStateChanged(); });

    miral::WaylandExtensions wayland_extensions;
    wayland_extensions.enable(miral::WaylandExtensions::zwlr_layer_shell_v1);
    wayland_extensions.enable(miral::WaylandExtensions::zwlr_foreign_toplevel_manager_v1);

    miral::StartupInternalClient unity_internal_client(
        [&shell_host](struct ::wl_display *display) { shell_host.RunOnDisplay(display); },
        [&wm_bridge](std::weak_ptr<mir::scene::Session> const session) {
            wm_bridge.SetShellSession(session);
        },
        [&shell_host]() { shell_host.Stop(); });

    // Classic Unity Super tap toggles the Dash
    bool super_down    = false;
    bool super_chorded = false;
    miral::AppendKeyboardEventFilter super_tap_filter(
        [&shell_host, &super_down, &super_chorded](MirKeyboardEvent const *event) {
            auto const action   = miral::toolkit::mir_keyboard_event_action(event);
            auto const keysym   = miral::toolkit::mir_keyboard_event_keysym(event);
            bool const is_super = (keysym == XKB_KEY_Super_L || keysym == XKB_KEY_Super_R);

            if (is_super) {
                if (action == mir_keyboard_action_down) {
                    super_down    = true;
                    super_chorded = false;
                } else if (action == mir_keyboard_action_up) {
                    if (super_down && !super_chorded) {
                        shell_host.ToggleDash();
                    }
                    super_down    = false;
                    super_chorded = false;
                }
                return false;
            }

            if (super_down && action == mir_keyboard_action_down) {
                super_chorded = true;
            }
            return false;
        });

    int const exit_code = runner.run_with(
        {wayland_extensions, super_tap_filter, blur_renderer,
         miral::set_window_management_policy<unity::wm::UnityWindowManager>(wm_bridge),
         unity_internal_client, miral::AddInitCallback([&runner] {
             std::cout << "===============================================" << std::endl;
             std::cout << "[Unity-Server] Servidor Mir iniciado!" << std::endl;
             if (auto display = runner.wayland_display()) {
                 setenv("WAYLAND_DISPLAY", display->c_str(), 1);
                 std::cout << "[Unity-Server] WAYLAND_DISPLAY=" << *display << std::endl;
             }
             std::cout << "===============================================" << std::endl;
         })});

    shell_host.Stop();
    return exit_code;
}
