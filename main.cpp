#include "NuxShellHost.h"

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <miral/runner.h>
#include <miral/minimal_window_manager.h>
#include <miral/set_window_management_policy.h>
#include <miral/add_init_callback.h>
#include <miral/wayland_extensions.h>

static void configure_nested_wayland()
{
    const char* host_display = std::getenv("WAYLAND_DISPLAY");
    if (!host_display || !*host_display)
    {
        return;
    }

    setenv("MIR_SERVER_WAYLAND_HOST", host_display, 0);
    setenv("MIR_SERVER_PLATFORM_DISPLAY_LIBS", "mir:wayland", 0);

    const char* runtime_dir = std::getenv("XDG_RUNTIME_DIR");
    if (runtime_dir && *runtime_dir)
    {
        for (int i = 0; i < 16; ++i)
        {
            std::string candidate = "wayland-" + std::to_string(i);
            if (candidate == host_display)
            {
                continue;
            }
            if (!std::filesystem::exists(std::filesystem::path(runtime_dir) / candidate))
            {
                setenv("WAYLAND_DISPLAY", candidate.c_str(), 1);
                std::cout << "[Unity-Server] Modo Wayland aninhado: host=" << host_display
                          << " socket=" << candidate << std::endl;
                return;
            }
        }
    }
}

int main(int argc, char const* argv[])
{
    configure_nested_wayland();

    miral::MirRunner runner(argc, argv);
    NuxShellHost shell_host;

    runner.add_stop_callback([&shell_host]
    {
        shell_host.Stop();
    });

    miral::WaylandExtensions wayland_extensions;
    wayland_extensions.enable(miral::WaylandExtensions::zwlr_layer_shell_v1);
    wayland_extensions.enable(miral::WaylandExtensions::zwlr_foreign_toplevel_manager_v1);

    int const exit_code = runner.run_with({
        wayland_extensions,
        miral::set_window_management_policy<miral::MinimalWindowManager>(),
        miral::AddInitCallback([&runner, &shell_host]
        {
            std::cout << "===============================================" << std::endl;
            std::cout << "[Unity-Server] Servidor Mir iniciado!" << std::endl;
            std::cout << "===============================================" << std::endl;

            if (auto display = runner.wayland_display())
            {
                shell_host.Start(*display);
            }
            else
            {
                std::cerr << "[Unity-Server] Wayland display indisponivel para o NuxShellHost."
                          << std::endl;
            }
        })
    });

    shell_host.Stop();
    return exit_code;
}
