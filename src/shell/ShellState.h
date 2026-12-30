#pragma once

// clang-format off
#include "nux/graphics/GraphicsEngine.h" // must precede <GLES2/gl2.h> via UnityBlurRenderer.h
#include "UnityBlurRenderer.h"
// clang-format on
#include "UnityWindowManager.h"
#include "dash/DashView.h"
#include "launcher/Launcher.h"
#include "launcher/LauncherModel.h"
#include "launcher/LauncherOptions.h"
#include "launcher/QuicklistMenuItemCheckmark.h"
#include "launcher/QuicklistMenuItemLabel.h"
#include "launcher/QuicklistMenuItemRadio.h"
#include "launcher/QuicklistMenuItemSeparator.h"
#include "launcher/QuicklistView.h"
#include "panel/PanelView.h"
#include "nux/ui/core/BaseWindow.h"
#include "shared/WallpaperView.h"
#include "switcher/SwitcherController.h"
#include "switcher/SwitcherView.h"
#include "xdg-shell-client-protocol.h"
#define namespace wl_namespace
#include "wlr-layer-shell-unstable-v1-client-protocol.h"
#undef namespace

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <wayland-client.h>
#include <wayland-cursor.h>
#include <wayland-egl.h>
#include <xkbcommon/xkbcommon.h>

#include <chrono>
#include <cstdint>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#ifndef UNITY_RESOURCES_DIR
#define UNITY_RESOURCES_DIR "resources"
#endif

namespace unity::shell {

constexpr int kTopPanelHeight = 24;
constexpr int kPanelShadowHeight = 20;
constexpr int kLauncherWidth = 64;
constexpr int kDashDefaultWidth = 920;
constexpr int kDashDefaultHeight = 620;

enum class SurfaceKind { WALLPAPER, PANEL, LAUNCHER, DASH, SWITCHER, CONTEXT_MENU };

struct ShellClientState;

struct NuxLayerSurface {
    ShellClientState* client = nullptr;
    std::string name;
    SurfaceKind kind = SurfaceKind::PANEL;

    struct wl_surface* wl_surface = nullptr;
    struct zwlr_layer_surface_v1* layer_surface = nullptr;
    struct wl_egl_window* egl_window = nullptr;
    EGLSurface egl_surface = EGL_NO_SURFACE;
    struct wl_callback* frame_cb = nullptr;

    std::unique_ptr<nux::BaseWindow> nux_window;
    unity::WallpaperView* wallpaper_view = nullptr;
    unity::panel::PanelView* panel_view = nullptr;
    unity::launcher::Launcher* launcher_view = nullptr;
    unity::dash::DashView* dash_view = nullptr;
    unity::switcher::SwitcherView* switcher_view = nullptr;
    unity::QuicklistView* quicklist_view = nullptr;
    nux::GraphicsEngine engine;

    int logical_width = 1;
    int logical_height = 1;
    int requested_width = 0;
    int requested_height = 0;
    int scale = 1;

    bool mapped = false;
    bool configured = false;
    bool needs_redraw = false;
    bool frame_pending = false;
    bool gl_resources_loaded = false;
    bool first_frame_logged = false;

    ~NuxLayerSurface() {
        delete wallpaper_view;
        wallpaper_view = nullptr;
        delete panel_view;
        panel_view = nullptr;
        delete launcher_view;
        launcher_view = nullptr;
        delete dash_view;
        dash_view = nullptr;
        delete switcher_view;
        switcher_view = nullptr;
        delete quicklist_view;
        quicklist_view = nullptr;
    }
};

struct PinnedFavoriteSpec {
    std::string key;
    unity::launcher::LauncherIcon::Ptr icon;
    std::vector<std::string> match_tokens;
};

struct ShellClientState {
    struct wl_display* display = nullptr;
    struct wl_registry* registry = nullptr;
    struct wl_compositor* compositor = nullptr;
    struct wl_shm* shm = nullptr;
    struct zwlr_layer_shell_v1* layer_shell = nullptr;
    struct wl_seat* seat = nullptr;
    struct wl_pointer* pointer = nullptr;
    struct wl_keyboard* keyboard = nullptr;
    struct wl_output* output = nullptr;

    struct wl_cursor_theme* cursor_theme = nullptr;
    struct wl_cursor* default_cursor = nullptr;
    struct wl_surface* cursor_surface = nullptr;
    int cursor_scale = 0;

    EGLDisplay egl_display = EGL_NO_DISPLAY;
    EGLConfig egl_config = nullptr;
    EGLContext egl_context = EGL_NO_CONTEXT;
    bool using_gles = true;

    struct xkb_context* xkb_ctx = nullptr;
    struct xkb_keymap* xkb_keymap = nullptr;
    struct xkb_state* xkb_state = nullptr;

    int output_width = 1366;
    int output_height = 768;
    int output_scale = 1;

    std::unique_ptr<NuxLayerSurface> wallpaper;
    std::unique_ptr<NuxLayerSurface> panel;
    std::unique_ptr<NuxLayerSurface> launcher;
    std::unique_ptr<NuxLayerSurface> dash;
    std::unique_ptr<NuxLayerSurface> switcher;
    std::unique_ptr<NuxLayerSurface> context_menu;

    NuxLayerSurface* pointer_focus = nullptr;
    NuxLayerSurface* keyboard_focus = nullptr;
    double pointer_x = 0.0;
    double pointer_y = 0.0;

    unity::launcher::LauncherModel::Ptr launcher_model;
    std::vector<PinnedFavoriteSpec> pinned_favorites;
    std::unordered_map<std::string, unity::launcher::LauncherIcon::Ptr> dynamic_icons;

    bool dash_visible = false;
    float dash_anim_progress = 0.0f;
    float dash_anim_from = 0.0f;
    float dash_anim_target = 0.0f;
    bool dash_anim_active = false;
    std::chrono::steady_clock::time_point dash_anim_start{};
    double dash_anim_duration_ms = 220.0;
    int anim_fd = -1;
    unity::switcher::SwitcherController switcher_controller;
    unity::wm::UnityWindowManagerBridge* bridge = nullptr;
    unity::compositor::UnityBlurBridge* blur_bridge = nullptr;

    NuxLayerSurface* FindSurface(struct wl_surface* wl_surf) const {
        if (!wl_surf) {
            return nullptr;
        }
        if (wallpaper && wallpaper->wl_surface == wl_surf)
            return wallpaper.get();
        if (panel && panel->wl_surface == wl_surf)
            return panel.get();
        if (launcher && launcher->wl_surface == wl_surf)
            return launcher.get();
        if (dash && dash->wl_surface == wl_surf)
            return dash.get();
        if (switcher && switcher->wl_surface == wl_surf)
            return switcher.get();
        if (context_menu && context_menu->wl_surface == wl_surf)
            return context_menu.get();
        return nullptr;
    }
};

// Shared helpers (implemented in shell/*.cpp)
void SpawnCommand(std::string const& cmd);
void DrainFd(int fd);

// ShellWayland.cpp
extern struct wl_callback_listener const kFrameListener;
extern struct wl_registry_listener const kRegistryListener;
bool InitEGL(ShellClientState* state);
void MapLayerSurface(NuxLayerSurface* surf);
void UnmapLayerSurface(NuxLayerSurface* surf);

// ShellRender.cpp
void UpdateBlurRegions(ShellClientState* state);
void StepAnimations(ShellClientState* state);
void SetDashVisible(ShellClientState* state, bool visible);
void ShowQuicklist(ShellClientState* state, int x, int y,
                   std::vector<unity::QuicklistMenuItem::Ptr> items, bool left_anchor);
void HideQuicklist(ShellClientState* state);
void RenderSurface(NuxLayerSurface* surf);

// ShellDesktopSync.cpp
void SyncDesktopState(ShellClientState* state);

}  // namespace unity::shell
