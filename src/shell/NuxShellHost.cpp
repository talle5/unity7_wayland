#include "NuxShellHost.h"

#include <poll.h>
#include <sys/eventfd.h>
#include <sys/timerfd.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>
#include <cstdlib>
#include <iostream>
#include <memory>

#include "ShellState.h"
#include "nux/layout/Layout.h"

using namespace unity::shell;

NuxShellHost::NuxShellHost(unity::wm::UnityWindowManagerBridge& bridge,
                           std::shared_ptr<unity::compositor::UnityBlurBridge> blur_bridge)
    : bridge_(bridge), blur_bridge_(std::move(blur_bridge)) {}

NuxShellHost::~NuxShellHost() {
    Stop();
}

void NuxShellHost::SignalWakeup() {
    int const fd = wakeup_fd_.load();
    if (fd >= 0) {
        uint64_t const one = 1;
        [[maybe_unused]] ssize_t const r = write(fd, &one, sizeof(one));
    }
}

void NuxShellHost::Stop() {
    stop_requested_.store(true);
    SignalWakeup();
}

void NuxShellHost::PostCommand(Command cmd) {
    {
        std::lock_guard lock(cmd_mutex_);
        cmd_queue_.push_back(std::move(cmd));
    }
    SignalWakeup();
}

void NuxShellHost::ToggleDash() {
    PostCommand([](ShellClientState& state) { SetDashVisible(&state, !state.dash_visible); });
}

void NuxShellHost::SwitcherStep(bool forward) {
    PostCommand([forward](ShellClientState& state) {
        if (state.switcher_controller.Visible()) {
            if (forward) {
                state.switcher_controller.Next();
            } else {
                state.switcher_controller.Prev();
            }
        } else if (state.launcher_model) {
            unity::switcher::SwitcherModel::Applications running_apps;
            for (auto const& icon : *state.launcher_model) {
                if (icon && icon->IsRunning() && !icon->GetWindowIds().empty()) {
                    running_apps.push_back(icon);
                }
            }
            if (!running_apps.empty()) {
                state.switcher_controller.Show(forward, std::move(running_apps));
            }
        }
    });
}

void NuxShellHost::SwitcherCommit() {
    PostCommand([](ShellClientState& state) { state.switcher_controller.Hide(true); });
}

void NuxShellHost::SwitcherCancel() {
    PostCommand([](ShellClientState& state) { state.switcher_controller.Hide(false); });
}

void NuxShellHost::NotifyDesktopStateChanged() {
    PostCommand([](ShellClientState& state) { SyncDesktopState(&state); });
}

void NuxShellHost::RunOnDisplay(struct wl_display* display) {
    if (!display) {
        std::cerr << "[Unity-Nux] wl_display nulo em "
                     "RunOnDisplay."
                  << std::endl;
        return;
    }

    stop_requested_.store(false);
    UniqueFd wfd(eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC));
    wakeup_fd_.store(wfd.Get());
    struct WakeupReset {
        std::atomic<int>& fd;
        ~WakeupReset() {
            fd.store(-1);
        }
    } wakeup_reset{wakeup_fd_};

    UniqueFd clock_fd(timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC));
    if (clock_fd) {
        struct itimerspec ts{};
        ts.it_value.tv_sec = 1;
        ts.it_interval.tv_sec = 1;
        timerfd_settime(clock_fd.Get(), 0, &ts, nullptr);
    }

    ShellClientState state;
    state.display = display;
    state.bridge = &bridge_;
    state.blur_bridge = blur_bridge_.get();
    state.xkb_ctx.reset(xkb_context_new(XKB_CONTEXT_NO_FLAGS));
    state.anim_fd.Reset(timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC));

    state.registry.reset(wl_display_get_registry(display));
    wl_registry_add_listener(state.registry.get(), &kRegistryListener, &state);
    wl_display_roundtrip(display);
    wl_display_roundtrip(display);

    std::cout << "[Unity-Nux] Wayland interno conectado ("
              << "wl_compositor=" << (state.compositor ? "OK" : "FALHA")
              << ", zwlr_layer_shell_v1=" << (state.layer_shell ? "OK" : "FALHA")
              << ", wl_seat=" << (state.seat ? "OK" : "FALHA") << ", output=" << state.output_width
              << "x" << state.output_height << "@" << state.output_scale << "x)" << std::endl;

    auto cleanup_egl_and_surfaces = [&]() {
        for (auto* surf : {state.context_menu.get(), state.switcher.get(), state.dash.get(),
                           state.launcher.get(), state.panel.get(), state.wallpaper.get()}) {
            UnmapLayerSurface(surf);
        }

        if (state.egl_display != EGL_NO_DISPLAY) {
            if (state.egl_context != EGL_NO_CONTEXT) {
                eglDestroyContext(state.egl_display, state.egl_context);
                state.egl_context = EGL_NO_CONTEXT;
            }
            eglTerminate(state.egl_display);
            state.egl_display = EGL_NO_DISPLAY;
        }
    };

    if (!state.compositor || !state.layer_shell || !InitEGL(&state)) {
        cleanup_egl_and_surfaces();
        return;
    }

    // 0. Classic Ubuntu Unity 7 Wallpaper background
    // layer
    auto wallpaper_win = std::make_unique<nux::BaseWindow>("UnityWallpaper");
    auto* wallpaper_layout = new nux::Layout();
    wallpaper_win->SetLayout(wallpaper_layout);
    auto wallpaper_view = std::make_unique<unity::WallpaperView>(wallpaper_win.get());
    wallpaper_layout->AddView(wallpaper_view.get());
    wallpaper_win->ShowWindow(true);

    state.wallpaper = std::make_unique<NuxLayerSurface>();
    state.wallpaper->client = &state;
    state.wallpaper->name = "UnityWallpaper";
    state.wallpaper->kind = SurfaceKind::WALLPAPER;
    state.wallpaper->nux_window = std::move(wallpaper_win);
    state.wallpaper->view = std::move(wallpaper_view);
    state.wallpaper->logical_width = state.output_width;
    state.wallpaper->logical_height = state.output_height;

    // 1. Real Unity panel::PanelView
    auto panel_win = std::make_unique<nux::BaseWindow>("UnityPanel");
    auto* panel_layout = new nux::Layout();
    panel_win->SetLayout(panel_layout);
    auto panel_view_owner = std::make_unique<unity::panel::PanelView>(panel_win.get());
    auto* panel_view = panel_view_owner.get();
    panel_layout->AddView(panel_view);
    panel_win->ShowWindow(true);

    state.panel = std::make_unique<NuxLayerSurface>();
    state.panel->client = &state;
    state.panel->name = "UnityTopPanel";
    state.panel->kind = SurfaceKind::PANEL;
    state.panel->nux_window = std::move(panel_win);
    state.panel->view = std::move(panel_view_owner);
    state.panel->logical_width = state.output_width;
    state.panel->logical_height = kTopPanelHeight + kPanelShadowHeight;

    // 2. Real Unity launcher::Launcher + LauncherModel +
    // Options
    auto launcher_win = std::make_unique<nux::BaseWindow>("UnityLauncher");
    auto* launcher_layout = new nux::Layout();
    launcher_win->SetLayout(launcher_layout);

    auto launcher_options = std::make_shared<unity::launcher::Options>();
    state.launcher_model = std::make_shared<unity::launcher::LauncherModel>();

    auto bfb_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::HOME, "Dash (BFB)", "", nux::RGBA(0.91f, 0.33f, 0.13f, 1.0f),
        unity::launcher::LauncherIcon::Position::BEGIN, 0);
    bfb_icon->SetPinned(true);
    state.launcher_model->AddIcon(bfb_icon);

    auto files_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::FAVORITE, "Files", "Files",
        nux::RGBA(0.86f, 0.56f, 0.24f, 0.92f), unity::launcher::LauncherIcon::Position::FLOATING,
        1);
    files_icon->SetIconPath(
        "/usr/share/icons/AdwaitaLegacy/48x48/"
        "legacy/system-file-manager.png");
    files_icon->SetPinned(true);
    files_icon->SetAppId("files");
    files_icon->SetExecCommand("nautilus");
    state.launcher_model->AddIcon(files_icon);

    auto term_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::FAVORITE, "Terminal", "Term",
        nux::RGBA(0.28f, 0.09f, 0.22f, 0.95f), unity::launcher::LauncherIcon::Position::FLOATING,
        2);
    term_icon->SetIconPath(
        "/usr/share/icons/AdwaitaLegacy/48x48/"
        "legacy/utilities-terminal.png");
    term_icon->SetPinned(true);
    term_icon->SetAppId("terminal");
    term_icon->SetExecCommand("foot");
    state.launcher_model->AddIcon(term_icon);

    auto settings_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::FAVORITE, "Settings", "Cfg",
        nux::RGBA(0.42f, 0.45f, 0.50f, 0.92f), unity::launcher::LauncherIcon::Position::FLOATING,
        3);
    settings_icon->SetIconPath(
        "/usr/share/icons/AdwaitaLegacy/48x48/"
        "legacy/preferences-system.png");
    settings_icon->SetPinned(true);
    settings_icon->SetAppId("settings");
    settings_icon->SetExecCommand("gnome-control-center");
    state.launcher_model->AddIcon(settings_icon);

    auto trash_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::TRASH, "Trash", "Trash", nux::RGBA(0.32f, 0.31f, 0.34f, 0.90f),
        unity::launcher::LauncherIcon::Position::END, 100);
    trash_icon->SetIconPath(
        "/usr/share/icons/AdwaitaLegacy/48x48/"
        "places/user-trash.png");
    trash_icon->SetPinned(true);
    state.launcher_model->AddIcon(trash_icon);

    state.pinned_favorites = {
        {"files", files_icon, {"nautilus", "org.gnome.nautilus", "files", "dolphin", "thunar"}},
        {"terminal",
         term_icon,
         {"foot", "ptyxis", "org.gnome.ptyxis", "gnome-terminal", "konsole", "kitty", "alacritty",
          "xterm", "terminal"}},
        {"settings",
         settings_icon,
         {"gnome-control-center", "org.gnome.settings", "settings", "systemsettings"}},
    };

    auto launcher_view_owner = std::make_unique<unity::launcher::Launcher>(launcher_win.get());
    auto* launcher_view = launcher_view_owner.get();
    launcher_view->SetOptions(launcher_options);
    launcher_view->SetModel(state.launcher_model);
    launcher_layout->AddView(launcher_view);
    launcher_win->ShowWindow(true);

    state.launcher = std::make_unique<NuxLayerSurface>();
    state.launcher->client = &state;
    state.launcher->name = "UnityLauncher";
    state.launcher->kind = SurfaceKind::LAUNCHER;
    state.launcher->nux_window = std::move(launcher_win);
    state.launcher->view = std::move(launcher_view_owner);
    state.launcher->logical_width = kLauncherWidth;
    state.launcher->logical_height = std::max(1, state.output_height - kTopPanelHeight);

    // 3. Real Unity dash::DashView
    auto dash_win = std::make_unique<nux::BaseWindow>("UnityDash");
    auto* dash_layout = new nux::Layout();
    dash_win->SetLayout(dash_layout);
    auto dash_view_owner = std::make_unique<unity::dash::DashView>(dash_win.get());
    auto* dash_view = dash_view_owner.get();
    dash_layout->AddView(dash_view);
    dash_win->ShowWindow(true);

    state.dash = std::make_unique<NuxLayerSurface>();
    state.dash->client = &state;
    state.dash->name = "UnityDash";
    state.dash->kind = SurfaceKind::DASH;
    state.dash->nux_window = std::move(dash_win);
    state.dash->view = std::move(dash_view_owner);
    state.dash->logical_width =
        std::min(kDashDefaultWidth, std::max(320, state.output_width - kLauncherWidth));
    state.dash->logical_height =
        std::min(kDashDefaultHeight, std::max(240, state.output_height - kTopPanelHeight));

    // 4. Real Unity switcher::SwitcherView +
    // SwitcherController
    auto switcher_win = std::make_unique<nux::BaseWindow>("UnitySwitcher");
    auto* switcher_layout = new nux::Layout();
    switcher_win->SetLayout(switcher_layout);
    auto switcher_view_owner = std::make_unique<unity::switcher::SwitcherView>(switcher_win.get());
    auto* switcher_view = switcher_view_owner.get();
    switcher_layout->AddView(switcher_view);
    switcher_win->ShowWindow(true);

    state.switcher = std::make_unique<NuxLayerSurface>();
    state.switcher->client = &state;
    state.switcher->name = "UnitySwitcher";
    state.switcher->kind = SurfaceKind::SWITCHER;
    state.switcher->nux_window = std::move(switcher_win);
    state.switcher->view = std::move(switcher_view_owner);
    state.switcher->logical_width = state.output_width;
    state.switcher->logical_height = state.output_height;

    // 5. Original Unity 7 QuicklistView (modernized
    // C++23)
    auto menu_win = std::make_unique<nux::BaseWindow>("UnityContextMenu");
    auto* menu_layout = new nux::Layout();
    menu_win->SetLayout(menu_layout);
    auto ql_view_owner = std::make_unique<unity::QuicklistView>(menu_win.get());
    auto* ql_view = ql_view_owner.get();
    menu_layout->AddView(ql_view);
    menu_win->ShowWindow(true);

    state.context_menu = std::make_unique<NuxLayerSurface>();
    state.context_menu->client = &state;
    state.context_menu->name = "UnityContextMenu";
    state.context_menu->kind = SurfaceKind::CONTEXT_MENU;
    state.context_menu->nux_window = std::move(menu_win);
    state.context_menu->view = std::move(ql_view_owner);
    state.context_menu->logical_width = state.output_width;
    state.context_menu->logical_height = state.output_height;
    ql_view->request_hide = [&state]() { HideQuicklist(&state); };

    state.switcher_controller.AttachView(switcher_view);
    state.switcher_controller.show_changed = [&state](bool visible) {
        if (visible) {
            if (state.dash_visible) {
                SetDashVisible(&state, false);
            }
            MapLayerSurface(state.switcher.get());
        } else {
            UnmapLayerSurface(state.switcher.get());
        }
        UpdateBlurRegions(&state);
    };
    state.switcher_controller.redraw_requested = [&state]() {
        if (state.switcher) {
            state.switcher->needs_redraw = true;
            UpdateBlurRegions(&state);
        }
    };
    state.switcher_controller.activate_requested = [&state](std::vector<uint64_t> const& ids) {
        if (state.bridge && !ids.empty()) {
            state.bridge->ActivateOrToggleAppWindows(ids);
        }
    };

    panel_view->close_clicked = [&state, panel_view]() {
        if (state.dash_visible) {
            SetDashVisible(&state, false);
        } else if (uint64_t const id = panel_view->GetActiveWindowId(); id != 0) {
            state.bridge->CloseWindow(id);
        }
    };
    panel_view->minimize_clicked = [&state, panel_view]() {
        if (!state.dash_visible) {
            if (uint64_t const id = panel_view->GetActiveWindowId(); id != 0) {
                state.bridge->MinimizeWindow(id);
            }
        }
    };
    panel_view->maximize_toggle_clicked = [&state, panel_view]() {
        if (!state.dash_visible) {
            if (uint64_t const id = panel_view->GetActiveWindowId(); id != 0) {
                state.bridge->ToggleMaximizeWindow(id);
            }
        }
    };

    launcher_view->bfb_clicked = [&state]() { SetDashVisible(&state, !state.dash_visible); };
    launcher_view->icon_activated = [&state](unity::launcher::LauncherIcon::Ptr const& icon) {
        if (!icon) {
            return;
        }
        auto const& ids = icon->GetWindowIds();
        if (!ids.empty()) {
            state.bridge->ActivateOrToggleAppWindows(ids);
        } else if (!icon->GetExecCommand().empty()) {
            SpawnCommand(icon->GetExecCommand());
        }
    };
    launcher_view->icon_right_clicked = [&state](unity::launcher::LauncherIcon::Ptr const& icon,
                                                 float anchor_y) {
        if (!icon) {
            return;
        }
        unity::QuicklistBuilder builder;
        std::string title = icon->GetTooltipText();
        if (title.empty()) {
            title = "Application";
        }

        if (icon->GetIconType() == unity::launcher::IconType::HOME) {
            builder.Label("Open Dash", [&state] { SetDashVisible(&state, true); });
        } else {
            if (!icon->GetExecCommand().empty()) {
                std::string const cmd = icon->GetExecCommand();
                std::string const label = icon->IsRunning() ? ("New Window - " + title) : title;
                builder.Label(label, [cmd] { SpawnCommand(cmd); });
            } else {
                builder.Label(title, {}, false);
            }

            if (icon->IsRunning() && !icon->GetWindowIds().empty()) {
                auto const ids = icon->GetWindowIds();
                builder.Separator();
                if (icon->IsActive()) {
                    builder.Label("Minimize", [&state, ids] {
                        if (state.bridge && !ids.empty()) {
                            state.bridge->MinimizeWindow(ids.front());
                        }
                    });
                } else {
                    builder.Label("Restore", [&state, ids] {
                        if (state.bridge) {
                            state.bridge->ActivateOrToggleAppWindows(ids);
                        }
                    });
                }
                builder.Label("Quit", [&state, ids] {
                    if (state.bridge) {
                        for (uint64_t const id : ids) {
                            state.bridge->CloseWindow(id);
                        }
                    }
                });
            }
        }

        ShowQuicklist(&state, kLauncherWidth + 4, kTopPanelHeight + static_cast<int>(anchor_y),
                      builder.Build(), true);
    };
    dash_view->request_hide = [&state]() { SetDashVisible(&state, false); };

    char const* show_dash_env = std::getenv("UNITY_SHOW_DASH");
    bool const show_dash_initially = (show_dash_env && show_dash_env[0] == '1');

    MapLayerSurface(state.wallpaper.get());
    MapLayerSurface(state.panel.get());
    MapLayerSurface(state.launcher.get());
    if (show_dash_initially) {
        SetDashVisible(&state, true);
    }

    SyncDesktopState(&state);
    wl_display_flush(display);

    int const wl_fd = wl_display_get_fd(display);
    struct pollfd fds[4]{};
    fds[0].fd = wl_fd;
    fds[0].events = POLLIN;
    fds[1].fd = wfd.Get();
    fds[1].events = POLLIN;
    fds[2].fd = clock_fd.Get();
    fds[2].events = POLLIN;
    fds[3].fd = state.anim_fd.Get();
    fds[3].events = POLLIN;

    while (!stop_requested_.load()) {
        std::vector<Command> pending;
        {
            std::lock_guard lock(cmd_mutex_);
            pending.swap(cmd_queue_);
        }
        for (auto& cmd : pending) {
            cmd(state);
        }

        for (auto* surf : state.AllSurfaces()) {
            RenderSurface(surf);
        }

        while (wl_display_prepare_read(display) != 0) {
            wl_display_dispatch_pending(display);
        }
        if (wl_display_flush(display) < 0 && errno != EAGAIN) {
            wl_display_cancel_read(display);
            break;
        }

        int const pr = poll(fds, 4, -1);
        if (pr < 0) {
            wl_display_cancel_read(display);
            if (errno == EINTR) {
                continue;
            }
            break;
        }

        if (fds[0].revents & POLLIN) {
            if (wl_display_read_events(display) < 0) {
                break;
            }
        } else {
            wl_display_cancel_read(display);
        }

        if (fds[0].revents & (POLLERR | POLLHUP)) {
            break;
        }
        if (wfd && (fds[1].revents & POLLIN)) {
            DrainFd(wfd.Get());
        }
        if (clock_fd && (fds[2].revents & POLLIN)) {
            DrainFd(clock_fd.Get());
            if (state.panel) {
                state.panel->needs_redraw = true;
            }
        }
        if (state.anim_fd && (fds[3].revents & POLLIN)) {
            DrainFd(state.anim_fd.Get());
            StepAnimations(&state);
        }

        wl_display_dispatch_pending(display);
    }

    // Release GL resources while shared EGLContext can be
    // made current
    NuxLayerSurface* live = nullptr;
    for (auto* surf : state.AllSurfaces()) {
        if (surf && surf->egl_surface != EGL_NO_SURFACE) {
            live = surf;
            break;
        }
    }

    if (live && eglMakeCurrent(state.egl_display, live->egl_surface, live->egl_surface,
                               state.egl_context)) {
        for (auto* surf : state.AllSurfaces()) {
            if (surf && surf->view) {
                surf->view->ReleaseTextures();
            }
        }
        auto& tm = nux::TextureManager::Instance();
        std::cout << "[Unity-TexMgr] Stats: textures=" << tm.GetTextureCount()
                  << ", atlas_items=" << tm.GetAtlasItemCount()
                  << ", atlas_pages=" << tm.GetAtlasPageCount()
                  << ", dedicated=" << tm.GetDedicatedTextureCount()
                  << ", cache_hits=" << tm.GetCacheHits() << std::endl;
        tm.ShutdownGL();
        for (auto* surf : state.AllSurfaces()) {
            if (surf) {
                surf->engine.ShutdownGL();
            }
        }
        eglMakeCurrent(state.egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    }

    cleanup_egl_and_surfaces();
    // Wayland/XKB/FDs are cleaned up automatically by RAII.
    // Do NOT call wl_display_disconnect(display):
    // miral::StartupInternalClient owns it.
}
