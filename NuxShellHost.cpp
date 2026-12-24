#include "NuxShellHost.h"

#include "Nux/Layout.h"
#include "Nux/PaintLayer.h"
#include "NuxGraphics/GraphicsEngine.h"
#include "UnityBlurRenderer.h"
#include "UnityWindowManager.h"
#include "dash/DashView.h"
#include "launcher/Launcher.h"
#include "launcher/LauncherModel.h"
#include "launcher/LauncherOptions.h"
#include "panel/PanelView.h"
#include "switcher/SwitcherController.h"
#include "switcher/SwitcherView.h"
#include "unity-shared/MockableBaseWindow.h"
#include "unity-shared/WallpaperView.h"

#include "xdg-shell-client-protocol.h"
#define namespace wl_namespace
#include "wlr-layer-shell-unstable-v1-client-protocol.h"
#undef namespace

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <linux/input-event-codes.h>
#include <poll.h>
#include <sys/eventfd.h>
#include <sys/mman.h>
#include <sys/timerfd.h>
#include <unistd.h>
#include <wayland-client.h>
#include <wayland-egl.h>
#include <xkbcommon/xkbcommon.h>

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#ifndef UNITY_RESOURCES_DIR
#define UNITY_RESOURCES_DIR "resources"
#endif

namespace
{

constexpr int kTopPanelHeight    = 24;
constexpr int kPanelShadowHeight = 20;
constexpr int kLauncherWidth     = 64;
constexpr int kDashDefaultWidth  = 920;
constexpr int kDashDefaultHeight = 620;

std::string ToLower(std::string s)
{
    for (char &ch : s) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return s;
}

std::vector<std::string> SplitCommand(std::string const &cmd)
{
    std::vector<std::string> args;
    std::string cur;
    bool in_single = false;
    bool in_double = false;
    bool escaped   = false;

    for (char ch : cmd) {
        if (escaped) {
            cur.push_back(ch);
            escaped = false;
            continue;
        }
        if (ch == '\\' && !in_single) {
            escaped = true;
            continue;
        }
        if (ch == '\'' && !in_double) {
            in_single = !in_single;
            continue;
        }
        if (ch == '"' && !in_single) {
            in_double = !in_double;
            continue;
        }
        if (std::isspace(static_cast<unsigned char>(ch)) && !in_single && !in_double) {
            if (!cur.empty()) {
                args.push_back(std::move(cur));
                cur.clear();
            }
            continue;
        }
        cur.push_back(ch);
    }
    if (!cur.empty()) {
        args.push_back(std::move(cur));
    }
    return args;
}

void SpawnCommand(std::string const &cmd)
{
    auto const args = SplitCommand(cmd);
    if (args.empty()) {
        return;
    }

    std::cout << "[Unity-Launcher] Launching: " << cmd << std::endl;
    pid_t const pid = fork();
    if (pid == 0) {
        setsid();
        std::vector<char *> argv;
        argv.reserve(args.size() + 1);
        for (auto const &arg : args) {
            argv.push_back(const_cast<char *>(arg.c_str()));
        }
        argv.push_back(nullptr);
        execvp(argv[0], argv.data());
        _exit(127);
    }
}

bool MatchesPinnedTokens(std::string const &app_id_l, std::string const &title_l,
                         std::vector<std::string> const &tokens)
{
    for (auto const &tok : tokens) {
        if (!app_id_l.empty() && app_id_l == tok) {
            return true;
        }
    }
    for (auto const &tok : tokens) {
        if (!app_id_l.empty() && app_id_l.find(tok) != std::string::npos) {
            return true;
        }
        if (!title_l.empty() && title_l == tok) {
            return true;
        }
    }
    return false;
}

nux::RGBA ColorForAppKey(std::string const &key)
{
    std::size_t h = 2166136261u;
    for (unsigned char c : key) {
        h ^= c;
        h *= 16777619u;
    }
    static nux::RGBA const kPalette[] = {
        nux::RGBA(0.24f, 0.36f, 0.56f, 0.92f), nux::RGBA(0.56f, 0.28f, 0.20f, 0.92f),
        nux::RGBA(0.22f, 0.45f, 0.36f, 0.92f), nux::RGBA(0.46f, 0.24f, 0.44f, 0.92f),
        nux::RGBA(0.50f, 0.38f, 0.18f, 0.92f),
    };
    return kPalette[h % (sizeof(kPalette) / sizeof(kPalette[0]))];
}

enum class SurfaceKind { WALLPAPER, PANEL, LAUNCHER, DASH, SWITCHER };

struct ShellClientState;

struct NuxLayerSurface {
    ShellClientState *client = nullptr;
    std::string name;
    SurfaceKind kind = SurfaceKind::PANEL;

    struct wl_surface *wl_surface               = nullptr;
    struct zwlr_layer_surface_v1 *layer_surface = nullptr;
    struct wl_egl_window *egl_window            = nullptr;
    EGLSurface egl_surface                      = EGL_NO_SURFACE;
    struct wl_callback *frame_cb                = nullptr;

    std::unique_ptr<nux::BaseWindow> nux_window;
    unity::WallpaperView *wallpaper_view     = nullptr;
    unity::panel::PanelView *panel_view      = nullptr;
    unity::launcher::Launcher *launcher_view = nullptr;
    unity::dash::DashView *dash_view         = nullptr;
    unity::switcher::SwitcherView *switcher_view = nullptr;
    nux::GraphicsEngine engine;

    int logical_width    = 1;
    int logical_height   = 1;
    int requested_width  = 0;
    int requested_height = 0;
    int scale            = 1;

    bool mapped              = false;
    bool configured          = false;
    bool needs_redraw        = false;
    bool frame_pending       = false;
    bool gl_resources_loaded = false;
    bool first_frame_logged  = false;

    ~NuxLayerSurface()
    {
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
    }
};

struct PinnedFavoriteSpec {
    std::string key;
    unity::launcher::LauncherIcon::Ptr icon;
    std::vector<std::string> match_tokens;
};

struct ShellClientState {
    struct wl_display *display              = nullptr;
    struct wl_registry *registry            = nullptr;
    struct wl_compositor *compositor        = nullptr;
    struct zwlr_layer_shell_v1 *layer_shell = nullptr;
    struct wl_seat *seat                    = nullptr;
    struct wl_pointer *pointer              = nullptr;
    struct wl_keyboard *keyboard            = nullptr;
    struct wl_output *output                = nullptr;

    EGLDisplay egl_display = EGL_NO_DISPLAY;
    EGLConfig egl_config   = nullptr;
    EGLContext egl_context = EGL_NO_CONTEXT;
    bool using_gles        = true;

    struct xkb_context *xkb_ctx   = nullptr;
    struct xkb_keymap *xkb_keymap = nullptr;
    struct xkb_state *xkb_state   = nullptr;

    int output_width  = 1366;
    int output_height = 768;
    int output_scale  = 1;

    std::unique_ptr<NuxLayerSurface> wallpaper;
    std::unique_ptr<NuxLayerSurface> panel;
    std::unique_ptr<NuxLayerSurface> launcher;
    std::unique_ptr<NuxLayerSurface> dash;
    std::unique_ptr<NuxLayerSurface> switcher;

    NuxLayerSurface *pointer_focus  = nullptr;
    NuxLayerSurface *keyboard_focus = nullptr;
    double pointer_x                = 0.0;
    double pointer_y                = 0.0;

    unity::launcher::LauncherModel::Ptr launcher_model;
    std::vector<PinnedFavoriteSpec> pinned_favorites;
    std::unordered_map<std::string, unity::launcher::LauncherIcon::Ptr> dynamic_icons;

    bool dash_visible                                 = false;
    unity::switcher::SwitcherController switcher_controller;
    unity::wm::UnityWindowManagerBridge *bridge       = nullptr;
    unity::compositor::UnityBlurBridge *blur_bridge   = nullptr;

    NuxLayerSurface *FindSurface(struct wl_surface *wl_surf) const
    {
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
        return nullptr;
    }
};

void UnmapLayerSurface(NuxLayerSurface *surf);
void MapLayerSurface(NuxLayerSurface *surf);
void SetDashVisible(ShellClientState *state, bool visible);

void UpdateBlurRegions(ShellClientState *state)
{
    if (!state || !state->blur_bridge) {
        return;
    }

    if (state->launcher && state->launcher->mapped && state->launcher->configured) {
        state->blur_bridge->SetRegion(unity::compositor::BlurRegion{
            .tag           = "UnityLauncher",
            .match_x       = 0,
            .match_y       = kTopPanelHeight,
            .match_w       = state->launcher->logical_width,
            .match_h       = state->launcher->logical_height,
            .blur_x        = 0,
            .blur_y        = kTopPanelHeight,
            .blur_w        = state->launcher->logical_width,
            .blur_h        = state->launcher->logical_height,
            .overlay_alpha = 0.67f,
            .active        = true,
        });
    } else {
        state->blur_bridge->ClearRegion("UnityLauncher");
    }

    if (state->dash_visible && state->dash && state->dash->mapped && state->dash->configured) {
        constexpr int kDashShadowMargin = 10;
        state->blur_bridge->SetRegion(unity::compositor::BlurRegion{
            .tag           = "UnityDash",
            .match_x       = kLauncherWidth,
            .match_y       = kTopPanelHeight,
            .match_w       = state->dash->logical_width,
            .match_h       = state->dash->logical_height,
            .blur_x        = kLauncherWidth,
            .blur_y        = kTopPanelHeight,
            .blur_w             = std::max(0, state->dash->logical_width - kDashShadowMargin),
            .blur_h             = std::max(0, state->dash->logical_height - kDashShadowMargin),
            .overlay_alpha      = 0.22f,
            .round_bottom_right = 14.5f,
            .active             = true,
        });
    } else {
        state->blur_bridge->ClearRegion("UnityDash");
    }

    if (state->dash_visible && state->panel && state->panel->mapped && state->panel->configured) {
        state->blur_bridge->SetRegion(unity::compositor::BlurRegion{
            .tag           = "UnityTopPanel",
            .match_x       = 0,
            .match_y       = 0,
            .match_w       = state->panel->logical_width,
            .match_h       = state->panel->logical_height,
            .blur_x        = 0,
            .blur_y        = 0,
            .blur_w        = state->panel->logical_width,
            .blur_h        = kTopPanelHeight,
            .overlay_alpha = 0.85f,
            .active        = true,
        });
    } else {
        state->blur_bridge->ClearRegion("UnityTopPanel");
    }

    if (state->switcher_controller.Visible() && state->switcher && state->switcher->mapped
        && state->switcher->configured && state->switcher->switcher_view) {
        auto const bg = state->switcher->switcher_view->GetBackgroundGeometry();
        if (bg.width > 0 && bg.height > 0) {
            state->blur_bridge->SetRegion(unity::compositor::BlurRegion{
                .tag           = "UnitySwitcher",
                .match_x       = 0,
                .match_y       = 0,
                .match_w       = state->switcher->logical_width,
                .match_h       = state->switcher->logical_height,
                .blur_x        = bg.x,
                .blur_y        = bg.y,
                .blur_w        = bg.width,
                .blur_h        = bg.height,
                .overlay_alpha = 0.78f,
                .active        = true,
            });
        } else {
            state->blur_bridge->ClearRegion("UnitySwitcher");
        }
    } else {
        state->blur_bridge->ClearRegion("UnitySwitcher");
    }
}

// ============================================================================
// Frame callback
// ============================================================================
void OnFrameDone(void *data, struct wl_callback *cb, uint32_t /*time*/)
{
    auto *surf = static_cast<NuxLayerSurface *>(data);
    if (surf && surf->frame_cb == cb) {
        surf->frame_cb      = nullptr;
        surf->frame_pending = false;
    }
    wl_callback_destroy(cb);
}

constexpr struct wl_callback_listener kFrameListener = {
    .done = OnFrameDone,
};

// ============================================================================
// zwlr_layer_surface_v1 listener
// ============================================================================
void OnLayerSurfaceConfigure(void *data, struct zwlr_layer_surface_v1 *layer_surface,
                             uint32_t serial, uint32_t width, uint32_t height)
{
    auto *surf = static_cast<NuxLayerSurface *>(data);
    zwlr_layer_surface_v1_ack_configure(layer_surface, serial);

    if (!surf || !surf->client || !surf->mapped) {
        return;
    }

    int const new_w = (width > 0) ? static_cast<int>(width)
                                  : (surf->requested_width > 0 ? surf->requested_width : 1);
    int const new_h = (height > 0) ? static_cast<int>(height)
                                   : (surf->requested_height > 0 ? surf->requested_height : 1);

    surf->logical_width  = new_w;
    surf->logical_height = new_h;
    surf->scale          = std::max(1, surf->client->output_scale);

    int const buf_w = std::max(1, surf->logical_width * surf->scale);
    int const buf_h = std::max(1, surf->logical_height * surf->scale);

    if (!surf->egl_window) {
        surf->egl_window = wl_egl_window_create(surf->wl_surface, buf_w, buf_h);
        if (!surf->egl_window) {
            std::cerr << "[Unity-Nux] Falha ao criar wl_egl_window para " << surf->name
                      << std::endl;
            return;
        }
        surf->egl_surface = eglCreateWindowSurface(
            surf->client->egl_display, surf->client->egl_config,
            reinterpret_cast<EGLNativeWindowType>(surf->egl_window), nullptr);
        if (surf->egl_surface == EGL_NO_SURFACE) {
            std::cerr << "[Unity-Nux] Falha ao criar EGLSurface para " << surf->name << " (err=0x"
                      << std::hex << eglGetError() << std::dec << ")" << std::endl;
            wl_egl_window_destroy(surf->egl_window);
            surf->egl_window = nullptr;
            return;
        }
    } else {
        wl_egl_window_resize(surf->egl_window, buf_w, buf_h, 0, 0);
    }

    // Restrict Top Panel pointer input strictly to the top 24px bar (shadow passes clicks through)
    if (surf->kind == SurfaceKind::PANEL && surf->client->compositor) {
        if (auto *region = wl_compositor_create_region(surf->client->compositor)) {
            wl_region_add(region, 0, 0, surf->logical_width, kTopPanelHeight);
            wl_surface_set_input_region(surf->wl_surface, region);
            wl_region_destroy(region);
        }
    }

    surf->configured   = true;
    surf->needs_redraw = true;
    UpdateBlurRegions(surf->client);
}

void OnLayerSurfaceClosed(void *data, struct zwlr_layer_surface_v1 * /*layer_surface*/)
{
    auto *surf = static_cast<NuxLayerSurface *>(data);
    if (!surf || !surf->client) {
        return;
    }

    if (surf->kind == SurfaceKind::DASH) {
        SetDashVisible(surf->client, false);
    } else if (surf->kind == SurfaceKind::SWITCHER) {
        surf->client->switcher_controller.Hide(false);
    } else {
        UnmapLayerSurface(surf);
    }
}

constexpr struct zwlr_layer_surface_v1_listener kLayerSurfaceListener = {
    .configure = OnLayerSurfaceConfigure,
    .closed    = OnLayerSurfaceClosed,
};

// ============================================================================
// wl_output listener (bound up to v3)
// ============================================================================
void OnOutputGeometry(void *, struct wl_output *, int32_t, int32_t, int32_t, int32_t, int32_t,
                      char const *, char const *, int32_t)
{
}

void OnOutputMode(void *data, struct wl_output *, uint32_t flags, int32_t width, int32_t height,
                  int32_t /*refresh*/)
{
    auto *state = static_cast<ShellClientState *>(data);
    if ((flags & WL_OUTPUT_MODE_CURRENT) && width > 0 && height > 0) {
        state->output_width  = width;
        state->output_height = height;
    }
}

void OnOutputDone(void *, struct wl_output *) {}

void OnOutputScale(void *data, struct wl_output *, int32_t factor)
{
    auto *state = static_cast<ShellClientState *>(data);
    if (factor > 0) {
        state->output_scale = factor;
    }
}

constexpr struct wl_output_listener kOutputListener = {
    .geometry = OnOutputGeometry,
    .mode     = OnOutputMode,
    .done     = OnOutputDone,
    .scale    = OnOutputScale,
};

// ============================================================================
// wl_pointer listener (bound up to v5)
// ============================================================================
void OnPointerEnter(void *data, struct wl_pointer *, uint32_t /*serial*/,
                    struct wl_surface *wl_surf, wl_fixed_t sx, wl_fixed_t sy)
{
    auto *state          = static_cast<ShellClientState *>(data);
    auto *surf           = state->FindSurface(wl_surf);
    state->pointer_focus = surf;
    state->pointer_x     = wl_fixed_to_double(sx);
    state->pointer_y     = wl_fixed_to_double(sy);

    if (!surf) {
        return;
    }

    surf->engine.SetMousePosition(static_cast<float>(state->pointer_x),
                                  static_cast<float>(state->pointer_y));
    if (surf->panel_view
        && surf->panel_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                             static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->launcher_view
        && surf->launcher_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                                static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->dash_view
        && surf->dash_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                            static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->switcher_view
        && surf->switcher_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                                static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
}

void OnPointerLeave(void *data, struct wl_pointer *, uint32_t /*serial*/,
                    struct wl_surface *wl_surf)
{
    auto *state = static_cast<ShellClientState *>(data);
    auto *surf  = state->FindSurface(wl_surf);
    if (surf) {
        if (surf->panel_view && surf->panel_view->HandleMouseLeave()) {
            surf->needs_redraw = true;
        }
        if (surf->launcher_view && surf->launcher_view->HandleMouseLeave()) {
            surf->needs_redraw = true;
        }
        if (surf->dash_view && surf->dash_view->HandleMouseLeave()) {
            surf->needs_redraw = true;
        }
        if (surf->switcher_view && surf->switcher_view->HandleMouseLeave()) {
            surf->needs_redraw = true;
        }
    }
    if (state->pointer_focus == surf) {
        state->pointer_focus = nullptr;
    }
}

void OnPointerMotion(void *data, struct wl_pointer *, uint32_t /*time*/, wl_fixed_t sx,
                     wl_fixed_t sy)
{
    auto *state      = static_cast<ShellClientState *>(data);
    state->pointer_x = wl_fixed_to_double(sx);
    state->pointer_y = wl_fixed_to_double(sy);

    auto *surf = state->pointer_focus;
    if (!surf) {
        return;
    }

    surf->engine.SetMousePosition(static_cast<float>(state->pointer_x),
                                  static_cast<float>(state->pointer_y));
    if (surf->panel_view
        && surf->panel_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                             static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->launcher_view
        && surf->launcher_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                                static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->dash_view
        && surf->dash_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                            static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->switcher_view
        && surf->switcher_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                                static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
}

void OnPointerButton(void *data, struct wl_pointer *, uint32_t /*serial*/, uint32_t time,
                     uint32_t button, uint32_t btn_state)
{
    auto *state = static_cast<ShellClientState *>(data);
    auto *surf  = state->pointer_focus;
    if (!surf || button != BTN_LEFT) {
        return;
    }

    bool const pressed = (btn_state == WL_POINTER_BUTTON_STATE_PRESSED);
    surf->engine.SetMousePosition(static_cast<float>(state->pointer_x),
                                  static_cast<float>(state->pointer_y));

    if (surf->panel_view
        && surf->panel_view->HandleMouseButton(static_cast<float>(state->pointer_x),
                                               static_cast<float>(state->pointer_y), pressed,
                                               time)) {
        surf->needs_redraw = true;
    }

    if (!pressed) {
        return;
    }

    if (surf->kind == SurfaceKind::WALLPAPER && state->dash_visible) {
        SetDashVisible(state, false);
        return;
    }

    if (surf->launcher_view
        && surf->launcher_view->HandleMouseClick(static_cast<float>(state->pointer_x),
                                                 static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->dash_view
        && surf->dash_view->HandleMouseClick(static_cast<float>(state->pointer_x),
                                             static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->switcher_view
        && surf->switcher_view->HandleMouseClick(static_cast<float>(state->pointer_x),
                                                 static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
}

void OnPointerAxis(void *data, struct wl_pointer *, uint32_t /*time*/, uint32_t axis,
                   wl_fixed_t value)
{
    auto *state = static_cast<ShellClientState *>(data);
    auto *surf  = state->pointer_focus;
    if (!surf || axis != WL_POINTER_AXIS_VERTICAL_SCROLL) {
        return;
    }

    double const dy = wl_fixed_to_double(value) / 15.0;
    if (surf->dash_view && surf->dash_view->HandleScroll(dy)) {
        surf->needs_redraw = true;
    }
    if (surf->switcher_view && surf->switcher_view->HandleScroll(dy)) {
        surf->needs_redraw = true;
    }
}

void OnPointerFrame(void *, struct wl_pointer *) {}
void OnPointerAxisSource(void *, struct wl_pointer *, uint32_t) {}
void OnPointerAxisStop(void *, struct wl_pointer *, uint32_t, uint32_t) {}
void OnPointerAxisDiscrete(void *, struct wl_pointer *, uint32_t, int32_t) {}

constexpr struct wl_pointer_listener kPointerListener = {
    .enter         = OnPointerEnter,
    .leave         = OnPointerLeave,
    .motion        = OnPointerMotion,
    .button        = OnPointerButton,
    .axis          = OnPointerAxis,
    .frame         = OnPointerFrame,
    .axis_source   = OnPointerAxisSource,
    .axis_stop     = OnPointerAxisStop,
    .axis_discrete = OnPointerAxisDiscrete,
};

// ============================================================================
// wl_keyboard listener + xkbcommon
// ============================================================================
void OnKeyboardKeymap(void *data, struct wl_keyboard *, uint32_t format, int32_t fd, uint32_t size)
{
    auto *state = static_cast<ShellClientState *>(data);

    if (format != WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1 || size == 0 || !state->xkb_ctx) {
        close(fd);
        return;
    }

    char *map_shm = static_cast<char *>(mmap(nullptr, size, PROT_READ, MAP_PRIVATE, fd, 0));
    if (map_shm == MAP_FAILED) {
        close(fd);
        return;
    }

    struct xkb_keymap *keymap = xkb_keymap_new_from_string(
        state->xkb_ctx, map_shm, XKB_KEYMAP_FORMAT_TEXT_V1, XKB_KEYMAP_COMPILE_NO_FLAGS);
    munmap(map_shm, size);
    close(fd);

    if (!keymap) {
        return;
    }

    struct xkb_state *xstate = xkb_state_new(keymap);
    if (!xstate) {
        xkb_keymap_unref(keymap);
        return;
    }

    if (state->xkb_state) {
        xkb_state_unref(state->xkb_state);
    }
    if (state->xkb_keymap) {
        xkb_keymap_unref(state->xkb_keymap);
    }
    state->xkb_keymap = keymap;
    state->xkb_state  = xstate;
}

void OnKeyboardEnter(void *data, struct wl_keyboard *, uint32_t /*serial*/,
                     struct wl_surface *wl_surf, struct wl_array * /*keys*/)
{
    auto *state           = static_cast<ShellClientState *>(data);
    state->keyboard_focus = state->FindSurface(wl_surf);
}

void OnKeyboardLeave(void *data, struct wl_keyboard *, uint32_t /*serial*/,
                     struct wl_surface *wl_surf)
{
    auto *state = static_cast<ShellClientState *>(data);
    auto *surf  = state->FindSurface(wl_surf);
    if (state->keyboard_focus == surf) {
        state->keyboard_focus = nullptr;
    }
}

void OnKeyboardKey(void *data, struct wl_keyboard *, uint32_t /*serial*/, uint32_t /*time*/,
                   uint32_t key, uint32_t key_state)
{
    auto *state = static_cast<ShellClientState *>(data);
    if (key_state != WL_KEYBOARD_KEY_STATE_PRESSED || !state->xkb_state) {
        return;
    }

    auto *surf = state->keyboard_focus;
    if (!surf || !surf->dash_view) {
        return;
    }

    xkb_keycode_t const kc = key + 8;
    xkb_keysym_t const sym = xkb_state_key_get_one_sym(state->xkb_state, kc);
    uint32_t const uni     = xkb_state_key_get_utf32(state->xkb_state, kc);

    if (surf->dash_view->HandleKeyPress(static_cast<uint32_t>(sym), uni)) {
        surf->needs_redraw = true;
    }
}

void OnKeyboardModifiers(void *data, struct wl_keyboard *, uint32_t /*serial*/,
                         uint32_t mods_depressed, uint32_t mods_latched, uint32_t mods_locked,
                         uint32_t group)
{
    auto *state = static_cast<ShellClientState *>(data);
    if (state->xkb_state) {
        xkb_state_update_mask(state->xkb_state, mods_depressed, mods_latched, mods_locked, 0, 0,
                              group);
    }
}

void OnKeyboardRepeatInfo(void *, struct wl_keyboard *, int32_t, int32_t) {}

constexpr struct wl_keyboard_listener kKeyboardListener = {
    .keymap      = OnKeyboardKeymap,
    .enter       = OnKeyboardEnter,
    .leave       = OnKeyboardLeave,
    .key         = OnKeyboardKey,
    .modifiers   = OnKeyboardModifiers,
    .repeat_info = OnKeyboardRepeatInfo,
};

// ============================================================================
// wl_seat listener
// ============================================================================
void OnSeatCapabilities(void *data, struct wl_seat *seat, uint32_t caps)
{
    auto *state = static_cast<ShellClientState *>(data);

    bool const has_pointer = (caps & WL_SEAT_CAPABILITY_POINTER) != 0;
    if (has_pointer && !state->pointer) {
        state->pointer = wl_seat_get_pointer(seat);
        wl_pointer_add_listener(state->pointer, &kPointerListener, state);
    } else if (!has_pointer && state->pointer) {
        wl_pointer_destroy(state->pointer);
        state->pointer       = nullptr;
        state->pointer_focus = nullptr;
    }

    bool const has_keyboard = (caps & WL_SEAT_CAPABILITY_KEYBOARD) != 0;
    if (has_keyboard && !state->keyboard) {
        state->keyboard = wl_seat_get_keyboard(seat);
        wl_keyboard_add_listener(state->keyboard, &kKeyboardListener, state);
    } else if (!has_keyboard && state->keyboard) {
        wl_keyboard_destroy(state->keyboard);
        state->keyboard       = nullptr;
        state->keyboard_focus = nullptr;
    }
}

void OnSeatName(void *, struct wl_seat *, char const *) {}

constexpr struct wl_seat_listener kSeatListener = {
    .capabilities = OnSeatCapabilities,
    .name         = OnSeatName,
};

// ============================================================================
// wl_registry listener
// ============================================================================
void OnRegistryGlobal(void *data, struct wl_registry *registry, uint32_t name,
                      char const *interface, uint32_t version)
{
    auto *state = static_cast<ShellClientState *>(data);

    if (std::strcmp(interface, wl_compositor_interface.name) == 0 && !state->compositor) {
        state->compositor = static_cast<struct wl_compositor *>(
            wl_registry_bind(registry, name, &wl_compositor_interface, std::min(version, 4u)));
    } else if (std::strcmp(interface, zwlr_layer_shell_v1_interface.name) == 0
               && !state->layer_shell) {
        state->layer_shell = static_cast<struct zwlr_layer_shell_v1 *>(wl_registry_bind(
            registry, name, &zwlr_layer_shell_v1_interface, std::min(version, 4u)));
    } else if (std::strcmp(interface, wl_seat_interface.name) == 0 && !state->seat) {
        state->seat = static_cast<struct wl_seat *>(
            wl_registry_bind(registry, name, &wl_seat_interface, std::min(version, 5u)));
        wl_seat_add_listener(state->seat, &kSeatListener, state);
    } else if (std::strcmp(interface, wl_output_interface.name) == 0 && !state->output) {
        state->output = static_cast<struct wl_output *>(
            wl_registry_bind(registry, name, &wl_output_interface, std::min(version, 3u)));
        wl_output_add_listener(state->output, &kOutputListener, state);
    }
}

void OnRegistryGlobalRemove(void *, struct wl_registry *, uint32_t) {}

constexpr struct wl_registry_listener kRegistryListener = {
    .global        = OnRegistryGlobal,
    .global_remove = OnRegistryGlobalRemove,
};

// ============================================================================
// EGL initialization (prefers GLES 3.0, falls back to Desktop GL 3.3 Core)
// ============================================================================
bool InitEGL(ShellClientState *state)
{
    PFNEGLGETPLATFORMDISPLAYEXTPROC get_platform_display = nullptr;
    auto *extensions = eglQueryString(EGL_NO_DISPLAY, EGL_EXTENSIONS);
    if (extensions && std::strstr(extensions, "EGL_EXT_platform_wayland")) {
        get_platform_display = reinterpret_cast<PFNEGLGETPLATFORMDISPLAYEXTPROC>(
            eglGetProcAddress("eglGetPlatformDisplayEXT"));
    }

    if (get_platform_display) {
        state->egl_display
            = get_platform_display(EGL_PLATFORM_WAYLAND_KHR, state->display, nullptr);
    } else {
        state->egl_display = eglGetDisplay(reinterpret_cast<EGLNativeDisplayType>(state->display));
    }

    if (state->egl_display == EGL_NO_DISPLAY) {
        std::cerr << "[Unity-Nux] eglGetDisplay falhou." << std::endl;
        return false;
    }

    EGLint major = 0;
    EGLint minor = 0;
    if (!eglInitialize(state->egl_display, &major, &minor)) {
        std::cerr << "[Unity-Nux] eglInitialize falhou (err=0x" << std::hex << eglGetError()
                  << std::dec << ")" << std::endl;
        return false;
    }

    auto try_api = [&](bool gles) -> bool {
        if (!eglBindAPI(gles ? EGL_OPENGL_ES_API : EGL_OPENGL_API)) {
            return false;
        }
        EGLint const cfg_attribs[] = {
            EGL_SURFACE_TYPE,
            EGL_WINDOW_BIT,
            EGL_RENDERABLE_TYPE,
            gles ? EGL_OPENGL_ES3_BIT : EGL_OPENGL_BIT,
            EGL_RED_SIZE,
            8,
            EGL_GREEN_SIZE,
            8,
            EGL_BLUE_SIZE,
            8,
            EGL_ALPHA_SIZE,
            8,
            EGL_NONE,
        };
        EGLConfig cfg  = nullptr;
        EGLint num_cfg = 0;
        if (!eglChooseConfig(state->egl_display, cfg_attribs, &cfg, 1, &num_cfg) || num_cfg < 1) {
            return false;
        }

        EGLContext ctx = EGL_NO_CONTEXT;
        if (gles) {
            EGLint const ctx_attribs[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
            ctx = eglCreateContext(state->egl_display, cfg, EGL_NO_CONTEXT, ctx_attribs);
        } else {
            EGLint const ctx_attribs[] = {
                EGL_CONTEXT_MAJOR_VERSION,
                3,
                EGL_CONTEXT_MINOR_VERSION,
                3,
                EGL_CONTEXT_OPENGL_PROFILE_MASK,
                EGL_CONTEXT_OPENGL_CORE_PROFILE_BIT,
                EGL_NONE,
            };
            ctx = eglCreateContext(state->egl_display, cfg, EGL_NO_CONTEXT, ctx_attribs);
        }

        if (ctx == EGL_NO_CONTEXT) {
            return false;
        }

        state->egl_config  = cfg;
        state->egl_context = ctx;
        state->using_gles  = gles;
        return true;
    };

    if (!try_api(true) && !try_api(false)) {
        std::cerr << "[Unity-Nux] Falha ao criar EGLContext (GLES 3.0 / GL 3.3)." << std::endl;
        eglTerminate(state->egl_display);
        state->egl_display = EGL_NO_DISPLAY;
        return false;
    }

    std::cout << "[Unity-Nux] EGL " << major << "." << minor << " inicializado ("
              << (state->using_gles ? "GLES 3.0" : "Desktop GL 3.3 Core") << ")" << std::endl;
    return true;
}

// ============================================================================
// Layer Surface lifecycle
// ============================================================================
void MapLayerSurface(NuxLayerSurface *surf)
{
    if (!surf || !surf->client || surf->mapped) {
        return;
    }

    auto *state = surf->client;
    if (!state->compositor || !state->layer_shell) {
        return;
    }

    surf->wl_surface = wl_compositor_create_surface(state->compositor);
    if (!surf->wl_surface) {
        std::cerr << "[Unity-Nux] Falha ao criar wl_surface para " << surf->name << std::endl;
        return;
    }

    uint32_t layer         = ZWLR_LAYER_SHELL_V1_LAYER_TOP;
    uint32_t anchor        = 0;
    int32_t exclusive_zone = 0;
    int32_t margin_top     = 0;
    int32_t margin_left    = 0;
    uint32_t kb_mode       = ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_NONE;

    if (surf->kind == SurfaceKind::WALLPAPER) {
        layer  = ZWLR_LAYER_SHELL_V1_LAYER_BACKGROUND;
        anchor = ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP | ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM
                 | ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT | ZWLR_LAYER_SURFACE_V1_ANCHOR_RIGHT;
        surf->requested_width  = 0;
        surf->requested_height = 0;
        exclusive_zone         = -1;
        kb_mode                = ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_NONE;
    } else if (surf->kind == SurfaceKind::PANEL) {
        layer  = ZWLR_LAYER_SHELL_V1_LAYER_TOP;
        anchor = ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP | ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT
                 | ZWLR_LAYER_SURFACE_V1_ANCHOR_RIGHT;
        surf->requested_width  = 0;
        surf->requested_height = kTopPanelHeight + kPanelShadowHeight;
        exclusive_zone         = kTopPanelHeight;
        kb_mode                = ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_NONE;
    } else if (surf->kind == SurfaceKind::LAUNCHER) {
        layer  = ZWLR_LAYER_SHELL_V1_LAYER_TOP;
        anchor = ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT | ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP
                 | ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM;
        surf->requested_width  = kLauncherWidth;
        surf->requested_height = 0;
        exclusive_zone         = kLauncherWidth;
        kb_mode                = ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_NONE;
    } else if (surf->kind == SurfaceKind::DASH) {
        int const dash_w
            = std::min(kDashDefaultWidth, std::max(320, state->output_width - kLauncherWidth));
        int const dash_h
            = std::min(kDashDefaultHeight, std::max(240, state->output_height - kTopPanelHeight));
        layer  = ZWLR_LAYER_SHELL_V1_LAYER_OVERLAY;
        anchor = ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP | ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT;
        surf->requested_width  = dash_w;
        surf->requested_height = dash_h;
        surf->logical_width    = dash_w;
        surf->logical_height   = dash_h;
        exclusive_zone         = -1;
        margin_top             = kTopPanelHeight;
        margin_left            = kLauncherWidth;
        kb_mode                = ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_EXCLUSIVE;
    } else {
        layer  = ZWLR_LAYER_SHELL_V1_LAYER_OVERLAY;
        anchor = ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP | ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM
                 | ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT | ZWLR_LAYER_SURFACE_V1_ANCHOR_RIGHT;
        surf->requested_width  = 0;
        surf->requested_height = 0;
        surf->logical_width    = state->output_width;
        surf->logical_height   = state->output_height;
        exclusive_zone         = -1;
        kb_mode                = ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_NONE;
    }

    surf->layer_surface = zwlr_layer_shell_v1_get_layer_surface(
        state->layer_shell, surf->wl_surface, nullptr, layer, surf->name.c_str());
    if (!surf->layer_surface) {
        std::cerr << "[Unity-Nux] Falha ao criar zwlr_layer_surface_v1 para " << surf->name
                  << std::endl;
        wl_surface_destroy(surf->wl_surface);
        surf->wl_surface = nullptr;
        return;
    }

    zwlr_layer_surface_v1_set_anchor(surf->layer_surface, anchor);
    zwlr_layer_surface_v1_set_size(surf->layer_surface,
                                   static_cast<uint32_t>(surf->requested_width),
                                   static_cast<uint32_t>(surf->requested_height));
    zwlr_layer_surface_v1_set_exclusive_zone(surf->layer_surface, exclusive_zone);
    zwlr_layer_surface_v1_set_margin(surf->layer_surface, margin_top, 0, 0, margin_left);
    zwlr_layer_surface_v1_set_keyboard_interactivity(surf->layer_surface, kb_mode);
    zwlr_layer_surface_v1_add_listener(surf->layer_surface, &kLayerSurfaceListener, surf);

    wl_surface_commit(surf->wl_surface);
    surf->mapped        = true;
    surf->configured    = false;
    surf->needs_redraw  = false;
    surf->frame_pending = false;
}

void UnmapLayerSurface(NuxLayerSurface *surf)
{
    if (!surf || !surf->client) {
        return;
    }

    auto *state = surf->client;
    if (state->pointer_focus == surf) {
        state->pointer_focus = nullptr;
    }
    if (state->keyboard_focus == surf) {
        state->keyboard_focus = nullptr;
    }

    if (surf->frame_cb) {
        wl_callback_destroy(surf->frame_cb);
        surf->frame_cb = nullptr;
    }
    surf->frame_pending = false;

    if (surf->egl_surface != EGL_NO_SURFACE && state->egl_display != EGL_NO_DISPLAY) {
        if (eglGetCurrentSurface(EGL_DRAW) == surf->egl_surface) {
            eglMakeCurrent(state->egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        }
        eglDestroySurface(state->egl_display, surf->egl_surface);
        surf->egl_surface = EGL_NO_SURFACE;
    }

    if (surf->egl_window) {
        wl_egl_window_destroy(surf->egl_window);
        surf->egl_window = nullptr;
    }

    if (surf->layer_surface) {
        zwlr_layer_surface_v1_destroy(surf->layer_surface);
        surf->layer_surface = nullptr;
    }

    if (surf->wl_surface) {
        wl_surface_destroy(surf->wl_surface);
        surf->wl_surface = nullptr;
    }

    surf->mapped       = false;
    surf->configured   = false;
    surf->needs_redraw = false;
}

void SetDashVisible(ShellClientState *state, bool visible)
{
    if (!state || !state->dash) {
        return;
    }
    if (state->dash_visible == visible && (visible == state->dash->mapped)) {
        return;
    }

    state->dash_visible = visible;

    if (visible) {
        if (state->dash->dash_view) {
            state->dash->dash_view->AboutToShow();
        }
        MapLayerSurface(state->dash.get());
        if (state->panel && state->panel->panel_view) {
            state->panel->panel_view->SetOverlayOpen(true, state->dash->logical_width);
            state->panel->needs_redraw = true;
        }
    } else {
        if (state->dash->dash_view) {
            state->dash->dash_view->AboutToHide();
        }
        UnmapLayerSurface(state->dash.get());
        if (state->panel && state->panel->panel_view) {
            state->panel->panel_view->SetOverlayOpen(false, 0);
            state->panel->needs_redraw = true;
        }
    }
    UpdateBlurRegions(state);
}

void EnsureGLResources(NuxLayerSurface *surf)
{
    if (surf->gl_resources_loaded) {
        return;
    }

    bool const ok = surf->engine.InitializeGL();
    std::cout << "[Unity-Nux] " << surf->name << " GL init: " << (ok ? "OK" : "FALHA")
              << " (GLES: " << (surf->engine.IsGLES2() ? "sim" : "nao") << ")" << std::endl;
    if (!ok) {
        return;
    }

    if (surf->kind != SurfaceKind::WALLPAPER) {
        float font_size = 14.0f;
        if (surf->kind == SurfaceKind::LAUNCHER) {
            font_size = 12.0f;
        } else if (surf->kind == SurfaceKind::DASH) {
            font_size = 15.0f;
        }

        std::string const font_path = std::string(UNITY_RESOURCES_DIR) + "/Ubuntu-Regular.ttf";
        bool const font_ok          = surf->engine.LoadFont(font_path, font_size);
        std::cout << "[Unity-Nux] " << surf->name << " Ubuntu-Regular.ttf (" << font_size
                  << "px): " << (font_ok ? "OK" : "FALHA") << std::endl;
    }

    if (surf->wallpaper_view) {
        surf->wallpaper_view->LoadTextures(UNITY_RESOURCES_DIR);
    }
    if (surf->panel_view) {
        surf->panel_view->LoadTextures(UNITY_RESOURCES_DIR);
    }
    if (surf->launcher_view) {
        surf->launcher_view->LoadTextures(UNITY_RESOURCES_DIR);
    }
    if (surf->dash_view) {
        surf->dash_view->LoadTextures(UNITY_RESOURCES_DIR);
    }
    if (surf->switcher_view) {
        surf->switcher_view->LoadTextures(UNITY_RESOURCES_DIR);
    }

    surf->gl_resources_loaded = true;
}

void RenderSurface(NuxLayerSurface *surf)
{
    if (!surf || !surf->client || !surf->mapped || !surf->configured
        || surf->egl_surface == EGL_NO_SURFACE || !surf->needs_redraw || surf->frame_pending) {
        return;
    }

    auto *state = surf->client;
    if (!eglMakeCurrent(state->egl_display, surf->egl_surface, surf->egl_surface,
                        state->egl_context)) {
        std::cerr << "[Unity-Nux] eglMakeCurrent falhou em " << surf->name << " (err=0x"
                  << std::hex << eglGetError() << std::dec << ")" << std::endl;
        return;
    }
    eglSwapInterval(state->egl_display, 0);

    EnsureGLResources(surf);
    if (!surf->gl_resources_loaded) {
        return;
    }

    int const safe_scale = std::max(1, surf->scale);
    wl_surface_set_buffer_scale(surf->wl_surface, safe_scale);

    surf->engine.SetLogicalViewport(surf->logical_width, surf->logical_height, safe_scale);
    surf->engine.Clear(0.0f, 0.0f, 0.0f, 0.0f);

    if (surf->wallpaper_view) {
        surf->wallpaper_view->Resize(surf->logical_width, surf->logical_height);
    }
    if (surf->panel_view) {
        surf->panel_view->Resize(surf->logical_width, surf->logical_height);
    }
    if (surf->launcher_view) {
        surf->launcher_view->Resize(surf->logical_width, surf->logical_height);
    }
    if (surf->dash_view) {
        surf->dash_view->Resize(surf->logical_width, surf->logical_height);
    }
    if (surf->switcher_view) {
        surf->switcher_view->Resize(surf->logical_width, surf->logical_height);
    }

    if (surf->nux_window) {
        surf->nux_window->SetGeometry(
            nux::Geometry(0, 0, surf->logical_width, surf->logical_height));
        surf->engine.BeginFrame();
        surf->nux_window->ProcessDraw(surf->engine, true);
        surf->engine.EndFrame();
    }

    // Request frame callback BEFORE swapping buffers
    surf->frame_cb = wl_surface_frame(surf->wl_surface);
    wl_callback_add_listener(surf->frame_cb, &kFrameListener, surf);
    surf->frame_pending = true;
    surf->needs_redraw  = false;

    if (!eglSwapBuffers(state->egl_display, surf->egl_surface)) {
        std::cerr << "[Unity-Nux] eglSwapBuffers falhou em " << surf->name << " (err=0x"
                  << std::hex << eglGetError() << std::dec << ")" << std::endl;
        if (surf->frame_cb) {
            wl_callback_destroy(surf->frame_cb);
            surf->frame_cb      = nullptr;
            surf->frame_pending = false;
        }
        return;
    }

    if (!surf->first_frame_logged) {
        surf->first_frame_logged = true;
        GLenum const err         = glGetError();
        std::cout << "[Unity-Nux] Primeiro frame renderizado: " << surf->name << " ("
                  << surf->logical_width << "x" << surf->logical_height << ", scale=" << safe_scale
                  << ", glError=0x" << std::hex << err << std::dec << ")" << std::endl;
    }
}

void SyncDesktopState(ShellClientState *state)
{
    if (!state || !state->bridge) {
        return;
    }

    auto const desktop = state->bridge->GetDesktopState();

    // 1. Update Panel active window state (id, title, maximized)
    if (state->panel && state->panel->panel_view) {
        auto *pv = state->panel->panel_view;
        if (pv->GetActiveTitle() != desktop.active_title
            || pv->GetActiveWindowId() != desktop.active_window_id
            || pv->IsActiveWindowMaximized() != desktop.active_window_maximized) {
            pv->SetActiveWindowState(desktop.active_window_id, desktop.active_title,
                                     desktop.active_window_maximized);
            state->panel->needs_redraw = true;
        }
    }

    if (!state->launcher_model) {
        return;
    }

    // 2. Reset all pinned favorites
    struct GroupInfo {
        std::string app_id;
        std::string title;
        bool active = false;
        std::vector<uint64_t> ids;
    };

    std::vector<GroupInfo> pinned_groups(state->pinned_favorites.size());
    std::unordered_map<std::string, GroupInfo> dynamic_groups;

    for (auto const &win : desktop.windows) {
        std::string const app_id_l = ToLower(win.app_id);
        std::string const title_l  = ToLower(win.title);

        bool matched_pinned = false;
        for (std::size_t i = 0; i < state->pinned_favorites.size(); ++i) {
            if (MatchesPinnedTokens(app_id_l, title_l, state->pinned_favorites[i].match_tokens)) {
                auto &g = pinned_groups[i];
                if (g.app_id.empty())
                    g.app_id = win.app_id;
                if (g.title.empty())
                    g.title = win.title;
                g.active = g.active || win.active;
                g.ids.push_back(win.id);
                matched_pinned = true;
                break;
            }
        }

        if (!matched_pinned) {
            std::string key = !app_id_l.empty() ? app_id_l : title_l;
            if (key.empty()) {
                key = "app-" + std::to_string(win.id);
            }
            auto &g = dynamic_groups[key];
            if (g.app_id.empty())
                g.app_id = win.app_id.empty() ? key : win.app_id;
            if (g.title.empty())
                g.title = win.title;
            g.active = g.active || win.active;
            g.ids.push_back(win.id);
        }
    }

    for (std::size_t i = 0; i < state->pinned_favorites.size(); ++i) {
        auto &icon            = state->pinned_favorites[i].icon;
        auto const &g         = pinned_groups[i];
        bool const is_running = !g.ids.empty();
        icon->SetRunning(is_running);
        icon->SetActive(g.active);
        icon->SetWindowIds(g.ids);
        if (is_running && !g.title.empty()) {
            icon->SetTooltipText(g.title);
        }
    }

    // 3. Remove stale dynamic running app icons
    for (auto it = state->dynamic_icons.begin(); it != state->dynamic_icons.end();) {
        if (dynamic_groups.find(it->first) == dynamic_groups.end()) {
            state->launcher_model->RemoveIcon(it->second);
            it = state->dynamic_icons.erase(it);
        } else {
            ++it;
        }
    }

    // 4. Add or update dynamic running app icons
    int dynamic_prio = 50;
    for (auto const &[key, g] : dynamic_groups) {
        auto it = state->dynamic_icons.find(key);
        if (it == state->dynamic_icons.end()) {
            std::string short_label = !g.title.empty() ? g.title.substr(0, 4) : key.substr(0, 4);
            auto icon               = std::make_shared<unity::launcher::LauncherIcon>(
                unity::launcher::IconType::APPLICATION, g.title, short_label, ColorForAppKey(key),
                unity::launcher::LauncherIcon::Position::FLOATING, dynamic_prio++);
            icon->SetPinned(false);
            icon->SetAppId(key);
            icon->SetRunning(true);
            icon->SetActive(g.active);
            icon->SetWindowIds(g.ids);

            if (state->dash && state->dash->dash_view) {
                if (auto const *entry
                    = state->dash->dash_view->FindAppByIdOrTitle(g.app_id, g.title)) {
                    if (!entry->icon_path.empty()) {
                        icon->SetIconPath(entry->icon_path);
                    }
                    if (!entry->name.empty()) {
                        icon->SetTooltipText(entry->name);
                    }
                }
            }

            state->dynamic_icons.emplace(key, icon);
            state->launcher_model->AddIcon(icon);
        } else {
            auto &icon = it->second;
            icon->SetRunning(true);
            icon->SetActive(g.active);
            icon->SetWindowIds(g.ids);
            if (!g.title.empty()) {
                icon->SetTooltipText(g.title);
            }
        }
    }

    if (state->launcher) {
        state->launcher->needs_redraw = true;
    }
}

void DrainFd(int fd)
{
    uint64_t val = 0;
    while (read(fd, &val, sizeof(val)) > 0) {}
}

} // namespace

NuxShellHost::NuxShellHost(unity::wm::UnityWindowManagerBridge &bridge,
                           std::shared_ptr<unity::compositor::UnityBlurBridge> blur_bridge)
    : bridge_(bridge), blur_bridge_(std::move(blur_bridge))
{
}

NuxShellHost::~NuxShellHost() { Stop(); }

void NuxShellHost::SignalWakeup()
{
    int const fd = wakeup_fd_.load();
    if (fd >= 0) {
        uint64_t const one               = 1;
        [[maybe_unused]] ssize_t const r = write(fd, &one, sizeof(one));
    }
}

void NuxShellHost::Stop()
{
    stop_requested_.store(true);
    SignalWakeup();
}

void NuxShellHost::ToggleDash()
{
    toggle_dash_pending_.store(true);
    SignalWakeup();
}

void NuxShellHost::SwitcherStep(bool forward)
{
    switcher_step_pending_.store(forward ? 1 : -1);
    SignalWakeup();
}

void NuxShellHost::SwitcherCommit()
{
    switcher_commit_pending_.store(true);
    SignalWakeup();
}

void NuxShellHost::SwitcherCancel()
{
    switcher_cancel_pending_.store(true);
    SignalWakeup();
}

void NuxShellHost::NotifyDesktopStateChanged()
{
    desktop_state_dirty_.store(true);
    SignalWakeup();
}

void NuxShellHost::RunOnDisplay(struct wl_display *display)
{
    if (!display) {
        std::cerr << "[Unity-Nux] wl_display nulo em RunOnDisplay." << std::endl;
        return;
    }

    stop_requested_.store(false);
    int const wfd = eventfd(0, EFD_NONBLOCK | EFD_CLOEXEC);
    wakeup_fd_.store(wfd);

    int const clock_fd = timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC);
    if (clock_fd >= 0) {
        struct itimerspec ts{};
        ts.it_value.tv_sec    = 1;
        ts.it_interval.tv_sec = 1;
        timerfd_settime(clock_fd, 0, &ts, nullptr);
    }

    ShellClientState state;
    state.display     = display;
    state.bridge      = &bridge_;
    state.blur_bridge = blur_bridge_.get();
    state.xkb_ctx     = xkb_context_new(XKB_CONTEXT_NO_FLAGS);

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
        if (state.compositor)
            wl_compositor_destroy(state.compositor);
        if (state.registry)
            wl_registry_destroy(state.registry);

        if (clock_fd >= 0)
            close(clock_fd);
        wakeup_fd_.store(-1);
        if (wfd >= 0)
            close(wfd);
    };

    if (!state.compositor || !state.layer_shell || !InitEGL(&state)) {
        cleanup_wayland();
        return;
    }

    nux::ColorLayer transparent_bg(nux::RGBA(0.0f, 0.0f, 0.0f, 0.0f), true);

    // 0. Classic Ubuntu Unity 7 Wallpaper background layer
    auto wallpaper_win = std::make_unique<unity::MockableBaseWindow>("UnityWallpaper");
    wallpaper_win->SetBackgroundLayer(&transparent_bg);
    auto *wallpaper_layout = new nux::Layout();
    wallpaper_win->SetLayout(wallpaper_layout);
    auto *wallpaper_view = new unity::WallpaperView(wallpaper_win.get());
    wallpaper_layout->AddView(wallpaper_view);
    wallpaper_win->ShowWindow(true);

    state.wallpaper                 = std::make_unique<NuxLayerSurface>();
    state.wallpaper->client         = &state;
    state.wallpaper->name           = "UnityWallpaper";
    state.wallpaper->kind           = SurfaceKind::WALLPAPER;
    state.wallpaper->nux_window     = std::move(wallpaper_win);
    state.wallpaper->wallpaper_view = wallpaper_view;
    state.wallpaper->logical_width  = state.output_width;
    state.wallpaper->logical_height = state.output_height;

    // 1. Real Unity panel::PanelView
    auto panel_win = std::make_unique<unity::MockableBaseWindow>("UnityPanel");
    panel_win->SetBackgroundLayer(&transparent_bg);
    auto *panel_layout = new nux::Layout();
    panel_win->SetLayout(panel_layout);
    auto *panel_view = new unity::panel::PanelView(panel_win.get());
    panel_layout->AddView(panel_view);
    panel_win->ShowWindow(true);

    state.panel                 = std::make_unique<NuxLayerSurface>();
    state.panel->client         = &state;
    state.panel->name           = "UnityTopPanel";
    state.panel->kind           = SurfaceKind::PANEL;
    state.panel->nux_window     = std::move(panel_win);
    state.panel->panel_view     = panel_view;
    state.panel->logical_width  = state.output_width;
    state.panel->logical_height = kTopPanelHeight + kPanelShadowHeight;

    // 2. Real Unity launcher::Launcher + LauncherModel + Options
    auto launcher_win = std::make_unique<unity::MockableBaseWindow>("UnityLauncher");
    launcher_win->SetBackgroundLayer(&transparent_bg);
    auto *launcher_layout = new nux::Layout();
    launcher_win->SetLayout(launcher_layout);

    auto launcher_options = std::make_shared<unity::launcher::Options>();
    state.launcher_model  = std::make_shared<unity::launcher::LauncherModel>();

    auto bfb_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::HOME, "Dash (BFB)", "", nux::RGBA(0.91f, 0.33f, 0.13f, 1.0f),
        unity::launcher::LauncherIcon::Position::BEGIN, 0);
    bfb_icon->SetPinned(true);
    state.launcher_model->AddIcon(bfb_icon);

    auto files_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::FAVORITE, "Files", "Files",
        nux::RGBA(0.86f, 0.56f, 0.24f, 0.92f), unity::launcher::LauncherIcon::Position::FLOATING,
        1);
    files_icon->SetIconPath("/usr/share/icons/AdwaitaLegacy/48x48/legacy/system-file-manager.png");
    files_icon->SetPinned(true);
    files_icon->SetAppId("files");
    files_icon->SetExecCommand("nautilus");
    state.launcher_model->AddIcon(files_icon);

    auto term_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::FAVORITE, "Terminal", "Term",
        nux::RGBA(0.28f, 0.09f, 0.22f, 0.95f), unity::launcher::LauncherIcon::Position::FLOATING,
        2);
    term_icon->SetIconPath("/usr/share/icons/AdwaitaLegacy/48x48/legacy/utilities-terminal.png");
    term_icon->SetPinned(true);
    term_icon->SetAppId("terminal");
    term_icon->SetExecCommand("foot");
    state.launcher_model->AddIcon(term_icon);

    auto settings_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::FAVORITE, "Settings", "Cfg",
        nux::RGBA(0.42f, 0.45f, 0.50f, 0.92f), unity::launcher::LauncherIcon::Position::FLOATING,
        3);
    settings_icon->SetIconPath(
        "/usr/share/icons/AdwaitaLegacy/48x48/legacy/preferences-system.png");
    settings_icon->SetPinned(true);
    settings_icon->SetAppId("settings");
    settings_icon->SetExecCommand("gnome-control-center");
    state.launcher_model->AddIcon(settings_icon);

    auto trash_icon = std::make_shared<unity::launcher::LauncherIcon>(
        unity::launcher::IconType::TRASH, "Trash", "Trash", nux::RGBA(0.32f, 0.31f, 0.34f, 0.90f),
        unity::launcher::LauncherIcon::Position::END, 100);
    trash_icon->SetIconPath("/usr/share/icons/AdwaitaLegacy/48x48/places/user-trash.png");
    trash_icon->SetPinned(true);
    state.launcher_model->AddIcon(trash_icon);

    state.pinned_favorites = {
        {   "files",files_icon,             {"nautilus", "org.gnome.nautilus", "files", "dolphin", "thunar"}           },
        {"terminal",
         term_icon,                                                {"foot", "ptyxis", "org.gnome.ptyxis", "gnome-terminal", "konsole", "kitty", "alacritty",
                                                "xterm", "terminal"}             },
        {"settings",
         settings_icon, {"gnome-control-center", "org.gnome.settings", "settings", "systemsettings"}},
    };

    auto *launcher_view = new unity::launcher::Launcher(launcher_win.get());
    launcher_view->SetOptions(launcher_options);
    launcher_view->SetModel(state.launcher_model);
    launcher_layout->AddView(launcher_view);
    launcher_win->ShowWindow(true);

    state.launcher                 = std::make_unique<NuxLayerSurface>();
    state.launcher->client         = &state;
    state.launcher->name           = "UnityLauncher";
    state.launcher->kind           = SurfaceKind::LAUNCHER;
    state.launcher->nux_window     = std::move(launcher_win);
    state.launcher->launcher_view  = launcher_view;
    state.launcher->logical_width  = kLauncherWidth;
    state.launcher->logical_height = std::max(1, state.output_height - kTopPanelHeight);

    // 3. Real Unity dash::DashView
    auto dash_win = std::make_unique<unity::MockableBaseWindow>("UnityDash");
    dash_win->SetBackgroundLayer(&transparent_bg);
    auto *dash_layout = new nux::Layout();
    dash_win->SetLayout(dash_layout);
    auto *dash_view = new unity::dash::DashView(dash_win.get());
    dash_layout->AddView(dash_view);
    dash_win->ShowWindow(true);

    state.dash             = std::make_unique<NuxLayerSurface>();
    state.dash->client     = &state;
    state.dash->name       = "UnityDash";
    state.dash->kind       = SurfaceKind::DASH;
    state.dash->nux_window = std::move(dash_win);
    state.dash->dash_view  = dash_view;
    state.dash->logical_width
        = std::min(kDashDefaultWidth, std::max(320, state.output_width - kLauncherWidth));
    state.dash->logical_height
        = std::min(kDashDefaultHeight, std::max(240, state.output_height - kTopPanelHeight));

    // 4. Real Unity switcher::SwitcherView + SwitcherController
    auto switcher_win = std::make_unique<unity::MockableBaseWindow>("UnitySwitcher");
    switcher_win->SetBackgroundLayer(&transparent_bg);
    auto *switcher_layout = new nux::Layout();
    switcher_win->SetLayout(switcher_layout);
    auto *switcher_view = new unity::switcher::SwitcherView(switcher_win.get());
    switcher_layout->AddView(switcher_view);
    switcher_win->ShowWindow(true);

    state.switcher                 = std::make_unique<NuxLayerSurface>();
    state.switcher->client         = &state;
    state.switcher->name           = "UnitySwitcher";
    state.switcher->kind           = SurfaceKind::SWITCHER;
    state.switcher->nux_window     = std::move(switcher_win);
    state.switcher->switcher_view  = switcher_view;
    state.switcher->logical_width  = state.output_width;
    state.switcher->logical_height = state.output_height;

    state.switcher_controller.AttachView(switcher_view);
    state.switcher_controller.show_changed.connect([&state](bool visible) {
        if (visible) {
            if (state.dash_visible) {
                SetDashVisible(&state, false);
            }
            MapLayerSurface(state.switcher.get());
        } else {
            UnmapLayerSurface(state.switcher.get());
        }
        UpdateBlurRegions(&state);
    });
    state.switcher_controller.redraw_requested.connect([&state]() {
        if (state.switcher) {
            state.switcher->needs_redraw = true;
            UpdateBlurRegions(&state);
        }
    });
    state.switcher_controller.activate_requested.connect(
        [&state](std::vector<uint64_t> const &ids) {
            if (state.bridge && !ids.empty()) {
                state.bridge->ActivateOrToggleAppWindows(ids);
            }
        });

    panel_view->close_clicked.connect([&state, panel_view]() {
        if (state.dash_visible) {
            SetDashVisible(&state, false);
        } else if (uint64_t const id = panel_view->GetActiveWindowId(); id != 0) {
            state.bridge->CloseWindow(id);
        }
    });
    panel_view->minimize_clicked.connect([&state, panel_view]() {
        if (!state.dash_visible) {
            if (uint64_t const id = panel_view->GetActiveWindowId(); id != 0) {
                state.bridge->MinimizeWindow(id);
            }
        }
    });
    panel_view->maximize_toggle_clicked.connect([&state, panel_view]() {
        if (!state.dash_visible) {
            if (uint64_t const id = panel_view->GetActiveWindowId(); id != 0) {
                state.bridge->ToggleMaximizeWindow(id);
            }
        }
    });

    launcher_view->bfb_clicked.connect(
        [&state]() { SetDashVisible(&state, !state.dash_visible); });
    launcher_view->icon_activated.connect(
        [&state](unity::launcher::LauncherIcon::Ptr const &icon) {
            if (!icon) {
                return;
            }
            auto const &ids = icon->GetWindowIds();
            if (!ids.empty()) {
                state.bridge->ActivateOrToggleAppWindows(ids);
            } else if (!icon->GetExecCommand().empty()) {
                SpawnCommand(icon->GetExecCommand());
            }
        });
    dash_view->request_hide.connect([&state]() { SetDashVisible(&state, false); });

    char const *show_dash_env      = std::getenv("UNITY_SHOW_DASH");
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
    struct pollfd fds[3]{};
    fds[0].fd     = wl_fd;
    fds[0].events = POLLIN;
    fds[1].fd     = wfd;
    fds[1].events = POLLIN;
    fds[2].fd     = clock_fd;
    fds[2].events = POLLIN;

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
                for (auto const &icon : *state.launcher_model) {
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

        while (wl_display_prepare_read(display) != 0) {
            wl_display_dispatch_pending(display);
        }
        if (wl_display_flush(display) < 0 && errno != EAGAIN) {
            wl_display_cancel_read(display);
            break;
        }

        int const pr = poll(fds, 3, -1);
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

        wl_display_dispatch_pending(display);
    }

    // Release GL resources while shared EGLContext can be made current
    NuxLayerSurface *live = nullptr;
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

    if (live
        && eglMakeCurrent(state.egl_display, live->egl_surface, live->egl_surface,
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
        auto &tm = nux::TextureManager::Instance();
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
        eglMakeCurrent(state.egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    }

    cleanup_wayland();
    // Do NOT call wl_display_disconnect(display): miral::StartupInternalClient owns it.
}
