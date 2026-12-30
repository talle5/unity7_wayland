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
#include "nux/ui/core/PaintLayer.h"
#include "nux/ui/layout/Layout.h"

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

void NuxShellHost::ToggleDash() {
    toggle_dash_pending_.store(true);
    SignalWakeup();
}

void NuxShellHost::SwitcherStep(bool forward) {
    switcher_step_pending_.store(forward ? 1 : -1);
    SignalWakeup();
}

void NuxShellHost::SwitcherCommit() {
    switcher_commit_pending_.store(true);
    SignalWakeup();
}

void NuxShellHost::SwitcherCancel() {
    switcher_cancel_pending_.store(true);
    SignalWakeup();
}

void NuxShellHost::NotifyDesktopStateChanged() {
    desktop_state_dirty_.store(true);
    SignalWakeup();
}

void NuxShellHost::RunOnDisplay(struct wl_display* display) {
    if (!display) {
        std::cerr << "[Unity-Nux] wl_display nulo em "
                     "RunOnDisplay."
                  << std::endl;
        return;
    }

    stop_requested_.store(false);
    int const wfd = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
    wakeup_fd_.store(wfd);

    int const clock_fd = timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC);
    if (clock_fd >= 0) {
        struct itimerspec ts{};
        ts.it_value.tv_sec = 1;
        ts.it_interval.tv_sec = 1;
        timerfd_settime(clock_fd, 0, &ts, nullptr);
    }

    ShellClientState state;
    state.display = display;
    state.bridge = &bridge_;
    state.blur_bridge = blur_bridge_.get();
    state.xkb_ctx = xkb_context_new(XKB_CONTEXT_NO_FLAGS);
    state.anim_fd = timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC);

    state.registry = wl_display_get_registry(display);
    wl_registry_add_listener(state.registry, &kRegistryListener, &state);
    wl_display_roundtrip(display);
    wl_display_roundtrip(display);

    std::cout << "[Unity-Nux] Wayland interno conectado ("
              << "wl_compositor=" << (state.compositor ? "OK" : "FALHA")
              << ", zwlr_layer_shell_v1=" << (state.layer_shell ? "OK" : "FALHA")
              << ", wl_seat=" << (state.seat ? "OK" : "FALHA") << ", output=" << state.output_width
              << "x" << state.output_height << "@" << state.output_scale << "x)" << std::endl;

    auto cleanup_wayland = [&]() {
        UnmapLayerSurface(state.context_menu.get());
        UnmapLayerSurface(state.switcher.get());
        UnmapLayerSurface(state.dash.get());
        UnmapLayerSurface(state.launcher.get());
        UnmapLayerSurface(state.panel.get());
        UnmapLayerSurface(state.wallpaper.get());

        if (state.egl_display != EGL_NO_DISPLAY) {
            if (state.egl_context != EGL_NO_CONTEXT) {
                eglDestroyContext(state.egl_display, state.egl_context);
                state.egl_context = EGL_NO_CONTEXT;
            }
            eglTerminate(state.egl_display);
            state.egl_display = EGL_NO_DISPLAY;
        }

        if (state.xkb_state)
            xkb_state_unref(state.xkb_state);
        if (state.xkb_keymap)
            xkb_keymap_unref(state.xkb_keymap);
        if (state.xkb_ctx)
            xkb_context_unref(state.xkb_ctx);

        if (state.pointer)
            wl_pointer_destroy(state.pointer);
        if (state.keyboard)
            wl_keyboard_destroy(state.keyboard);
        if (state.seat)
            wl_seat_destroy(state.seat);
        if (state.output)
            wl_output_destroy(state.output);
        if (state.layer_shell)
            zwlr_layer_shell_v1_destroy(state.layer_shell);
        if (state.cursor_surface)
            wl_surface_destroy(state.cursor_surface);
        if (state.cursor_theme)
            wl_cursor_theme_destroy(state.cursor_theme);
        if (state.shm)
            wl_shm_destroy(state.shm);
        if (state.compositor)
            wl_compositor_destroy(state.compositor);
        if (state.registry)
            wl_registry_destroy(state.registry);

        if (clock_fd >= 0)
            close(clock_fd);
        if (state.anim_fd >= 0)
            close(state.anim_fd);
        wakeup_fd_.store(-1);
        if (wfd >= 0)
            close(wfd);
    };

    if (!state.compositor || !state.layer_shell || !InitEGL(&state)) {
        cleanup_wayland();
        return;
    }

    nux::ColorLayer transparent_bg(nux::RGBA(0.0f, 0.0f, 0.0f, 0.0f), true);

    // 0. Classic Ubuntu Unity 7 Wallpaper background
    // layer
    auto wallpaper_win = std::make_unique<nux::BaseWindow>("UnityWallpaper");
    wallpaper_win->SetBackgroundLayer(&transparent_bg);
    auto* wallpaper_layout = new nux::Layout();
    wallpaper_win->SetLayout(wallpaper_layout);
    auto* wallpaper_view = new unity::WallpaperView(wallpaper_win.get());
    wallpaper_layout->AddView(wallpaper_view);
    wallpaper_win->ShowWindow(true);

    state.wallpaper = std::make_unique<NuxLayerSurface>();
    state.wallpaper->client = &state;
    state.wallpaper->name = "UnityWallpaper";
    state.wallpaper->kind = SurfaceKind::WALLPAPER;
    state.wallpaper->nux_window = std::move(wallpaper_win);
    state.wallpaper->wallpaper_view = wallpaper_view;
    state.wallpaper->logical_width = state.output_width;
    state.wallpaper->logical_height = state.output_height;

    // 1. Real Unity panel::PanelView
    auto panel_win = std::make_unique<nux::BaseWindow>("UnityPanel");
    panel_win->SetBackgroundLayer(&transparent_bg);
    auto* panel_layout = new nux::Layout();
    panel_win->SetLayout(panel_layout);
    auto* panel_view = new unity::panel::PanelView(panel_win.get());
    panel_layout->AddView(panel_view);
    panel_win->ShowWindow(true);

    state.panel = std::make_unique<NuxLayerSurface>();
    state.panel->client = &state;
    state.panel->name = "UnityTopPanel";
    state.panel->kind = SurfaceKind::PANEL;
    state.panel->nux_window = std::move(panel_win);
    state.panel->panel_view = panel_view;
    state.panel->logical_width = state.output_width;
    state.panel->logical_height = kTopPanelHeight + kPanelShadowHeight;

    // 2. Real Unity launcher::Launcher + LauncherModel +
    // Options
    auto launcher_win = std::make_unique<nux::BaseWindow>("UnityLauncher");
    launcher_win->SetBackgroundLayer(&transparent_bg);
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

    auto* launcher_view = new unity::launcher::Launcher(launcher_win.get());
    launcher_view->SetOptions(launcher_options);
    launcher_view->SetModel(state.launcher_model);
    launcher_layout->AddView(launcher_view);
    launcher_win->ShowWindow(true);

    state.launcher = std::make_unique<NuxLayerSurface>();
    state.launcher->client = &state;
    state.launcher->name = "UnityLauncher";
    state.launcher->kind = SurfaceKind::LAUNCHER;
    state.launcher->nux_window = std::move(launcher_win);
    state.launcher->launcher_view = launcher_view;
    state.launcher->logical_width = kLauncherWidth;
    state.launcher->logical_height = std::max(1, state.output_height - kTopPanelHeight);

    // 3. Real Unity dash::DashView
    auto dash_win = std::make_unique<nux::BaseWindow>("UnityDash");
    dash_win->SetBackgroundLayer(&transparent_bg);
    auto* dash_layout = new nux::Layout();
    dash_win->SetLayout(dash_layout);
    auto* dash_view = new unity::dash::DashView(dash_win.get());
    dash_layout->AddView(dash_view);
    dash_win->ShowWindow(true);

    state.dash = std::make_unique<NuxLayerSurface>();
    state.dash->client = &state;
    state.dash->name = "UnityDash";
    state.dash->kind = SurfaceKind::DASH;
    state.dash->nux_window = std::move(dash_win);
    state.dash->dash_view = dash_view;
    state.dash->logical_width =
        std::min(kDashDefaultWidth, std::max(320, state.output_width - kLauncherWidth));
    state.dash->logical_height =
        std::min(kDashDefaultHeight, std::max(240, state.output_height - kTopPanelHeight));

    // 4. Real Unity switcher::SwitcherView +
    // SwitcherController
    auto switcher_win = std::make_unique<nux::BaseWindow>("UnitySwitcher");
    switcher_win->SetBackgroundLayer(&transparent_bg);
    auto* switcher_layout = new nux::Layout();
    switcher_win->SetLayout(switcher_layout);
    auto* switcher_view = new unity::switcher::SwitcherView(switcher_win.get());
    switcher_layout->AddView(switcher_view);
    switcher_win->ShowWindow(true);

    state.switcher = std::make_unique<NuxLayerSurface>();
    state.switcher->client = &state;
    state.switcher->name = "UnitySwitcher";
    state.switcher->kind = SurfaceKind::SWITCHER;
    state.switcher->nux_window = std::move(switcher_win);
    state.switcher->switcher_view = switcher_view;
    state.switcher->logical_width = state.output_width;
    state.switcher->logical_height = state.output_height;

    // 5. Original Unity 7 QuicklistView (modernized
    // C++23)
    auto menu_win = std::make_unique<nux::BaseWindow>("UnityContextMenu");
    menu_win->SetBackgroundLayer(&transparent_bg);
    auto* menu_layout = new nux::Layout();
    menu_win->SetLayout(menu_layout);
    auto* ql_view = new unity::QuicklistView(menu_win.get());
    menu_layout->AddView(ql_view);
    menu_win->ShowWindow(true);

    state.context_menu = std::make_unique<NuxLayerSurface>();
    state.context_menu->client = &state;
    state.context_menu->name = "UnityContextMenu";
    state.context_menu->kind = SurfaceKind::CONTEXT_MENU;
    state.context_menu->nux_window = std::move(menu_win);
    state.context_menu->quicklist_view = ql_view;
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
        std::vector<unity::QuicklistMenuItem::Ptr> items;
        std::string title = icon->GetTooltipText();
        if (title.empty()) {
            title = "Application";
        }

        if (icon->GetIconType() == unity::launcher::IconType::HOME) {
            auto dash = std::make_shared<unity::QuicklistMenuItemLabel>("Open Dash");
            dash->activated = [&state]() { SetDashVisible(&state, true); };
            items.push_back(dash);
        } else {
            if (!icon->GetExecCommand().empty()) {
                std::string const cmd = icon->GetExecCommand();
                std::string const label = icon->IsRunning() ? ("New "
                                                               "Window "
                                                               "- " +
                                                               title)
                                                            : title;
                auto launch = std::make_shared<unity::QuicklistMenuItemLabel>(label);
                launch->activated = [cmd]() { SpawnCommand(cmd); };
                items.push_back(launch);
            } else {
                items.push_back(std::make_shared<unity::QuicklistMenuItemLabel>(title, false));
            }

            if (icon->IsRunning() && !icon->GetWindowIds().empty()) {
                auto const ids = icon->GetWindowIds();
                items.push_back(std::make_shared<unity::QuicklistMenuItemSeparator>());
                auto quit = std::make_shared<unity::QuicklistMenuItemLabel>("Quit");
                quit->activated = [&state, ids]() {
                    if (state.bridge) {
                        for (uint64_t const id : ids) {
                            state.bridge->CloseWindow(id);
                        }
                    }
                };
                items.push_back(quit);
            }
        }

        ShowQuicklist(&state, kLauncherWidth + 4, kTopPanelHeight + static_cast<int>(anchor_y),
                      std::move(items), true);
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
    fds[1].fd = wfd;
    fds[1].events = POLLIN;
    fds[2].fd = clock_fd;
    fds[2].events = POLLIN;
    fds[3].fd = state.anim_fd;
    fds[3].events = POLLIN;

    while (!stop_requested_.load()) {
        if (toggle_dash_pending_.exchange(false)) {
            SetDashVisible(&state, !state.dash_visible);
        }
        if (int const step = switcher_step_pending_.exchange(0); step != 0) {
            bool const forward = (step > 0);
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
        }
        if (switcher_commit_pending_.exchange(false)) {
            state.switcher_controller.Hide(true);
        }
        if (switcher_cancel_pending_.exchange(false)) {
            state.switcher_controller.Hide(false);
        }
        if (desktop_state_dirty_.exchange(false)) {
            SyncDesktopState(&state);
        }

        RenderSurface(state.wallpaper.get());
        RenderSurface(state.panel.get());
        RenderSurface(state.launcher.get());
        RenderSurface(state.dash.get());
        RenderSurface(state.switcher.get());
        RenderSurface(state.context_menu.get());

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
        if (wfd >= 0 && (fds[1].revents & POLLIN)) {
            DrainFd(wfd);
        }
        if (clock_fd >= 0 && (fds[2].revents & POLLIN)) {
            DrainFd(clock_fd);
            if (state.panel) {
                state.panel->needs_redraw = true;
            }
        }
        if (state.anim_fd >= 0 && (fds[3].revents & POLLIN)) {
            DrainFd(state.anim_fd);
            StepAnimations(&state);
        }

        wl_display_dispatch_pending(display);
    }

    // Release GL resources while shared EGLContext can be
    // made current
    NuxLayerSurface* live = nullptr;
    if (state.panel && state.panel->egl_surface != EGL_NO_SURFACE)
        live = state.panel.get();
    else if (state.wallpaper && state.wallpaper->egl_surface != EGL_NO_SURFACE)
        live = state.wallpaper.get();
    else if (state.launcher && state.launcher->egl_surface != EGL_NO_SURFACE)
        live = state.launcher.get();
    else if (state.dash && state.dash->egl_surface != EGL_NO_SURFACE)
        live = state.dash.get();
    else if (state.switcher && state.switcher->egl_surface != EGL_NO_SURFACE)
        live = state.switcher.get();

    if (live && eglMakeCurrent(state.egl_display, live->egl_surface, live->egl_surface,
                               state.egl_context)) {
        if (state.wallpaper && state.wallpaper->wallpaper_view)
            state.wallpaper->wallpaper_view->ReleaseTextures();
        if (state.panel && state.panel->panel_view)
            state.panel->panel_view->ReleaseTextures();
        if (state.launcher && state.launcher->launcher_view)
            state.launcher->launcher_view->ReleaseTextures();
        if (state.dash && state.dash->dash_view)
            state.dash->dash_view->ReleaseTextures();
        if (state.switcher && state.switcher->switcher_view)
            state.switcher->switcher_view->ReleaseTextures();
        auto& tm = nux::TextureManager::Instance();
        std::cout << "[Unity-TexMgr] Stats: textures=" << tm.GetTextureCount()
                  << ", atlas_items=" << tm.GetAtlasItemCount()
                  << ", atlas_pages=" << tm.GetAtlasPageCount()
                  << ", dedicated=" << tm.GetDedicatedTextureCount()
                  << ", cache_hits=" << tm.GetCacheHits() << std::endl;
        tm.ShutdownGL();
        if (state.wallpaper)
            state.wallpaper->engine.ShutdownGL();
        if (state.panel)
            state.panel->engine.ShutdownGL();
        if (state.launcher)
            state.launcher->engine.ShutdownGL();
        if (state.dash)
            state.dash->engine.ShutdownGL();
        if (state.switcher)
            state.switcher->engine.ShutdownGL();
        if (state.context_menu)
            state.context_menu->engine.ShutdownGL();
        eglMakeCurrent(state.egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    }

    cleanup_wayland();
    // Do NOT call wl_display_disconnect(display):
    // miral::StartupInternalClient owns it.
}
