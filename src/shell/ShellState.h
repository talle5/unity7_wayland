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
#include "launcher/QuicklistView.h"
#include "nux/core/BaseWindow.h"
#include "panel/PanelView.h"
#include "shared/WallpaperView.h"
#include "switcher/SwitcherController.h"
#include "switcher/SwitcherView.h"
#include "xdg-shell-client-protocol.h"
#define namespace wl_namespace
#include "wlr-layer-shell-unstable-v1-client-protocol.h"
#undef namespace

#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <unistd.h>
#include <wayland-client.h>
#include <wayland-cursor.h>
#include <wayland-egl.h>
#include <xkbcommon/xkbcommon.h>

#include <array>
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

struct CResourceDeleter {
    void operator()(wl_registry* p) const noexcept {
        wl_registry_destroy(p);
    }
    void operator()(wl_compositor* p) const noexcept {
        wl_compositor_destroy(p);
    }
    void operator()(wl_shm* p) const noexcept {
        wl_shm_destroy(p);
    }
    void operator()(zwlr_layer_shell_v1* p) const noexcept {
        zwlr_layer_shell_v1_destroy(p);
    }
    void operator()(wl_output* p) const noexcept {
        wl_output_destroy(p);
    }
    void operator()(wl_seat* p) const noexcept {
        wl_seat_destroy(p);
    }
    void operator()(wl_pointer* p) const noexcept {
        wl_pointer_destroy(p);
    }
    void operator()(wl_keyboard* p) const noexcept {
        wl_keyboard_destroy(p);
    }
    void operator()(wl_cursor_theme* p) const noexcept {
        wl_cursor_theme_destroy(p);
    }
    void operator()(wl_surface* p) const noexcept {
        wl_surface_destroy(p);
    }
    void operator()(::xkb_context* p) const noexcept {
        xkb_context_unref(p);
    }
    void operator()(::xkb_keymap* p) const noexcept {
        xkb_keymap_unref(p);
    }
    void operator()(::xkb_state* p) const noexcept {
        xkb_state_unref(p);
    }
};

template <typename T>
using UniqueHandle = std::unique_ptr<T, CResourceDeleter>;

class UniqueFd {
public:
    UniqueFd() = default;
    explicit UniqueFd(int fd) noexcept : fd_(fd) {}
    ~UniqueFd() {
        Reset();
    }

    UniqueFd(UniqueFd const&) = delete;
    UniqueFd& operator=(UniqueFd const&) = delete;

    UniqueFd(UniqueFd&& other) noexcept : fd_(other.fd_) {
        other.fd_ = -1;
    }

    UniqueFd& operator=(UniqueFd&& other) noexcept {
        if (this != &other) {
            Reset(other.fd_);
            other.fd_ = -1;
        }
        return *this;
    }

    [[nodiscard]] int Get() const noexcept {
        return fd_;
    }

    [[nodiscard]] explicit operator bool() const noexcept {
        return fd_ >= 0;
    }

    void Reset(int new_fd = -1) noexcept {
        if (fd_ >= 0) {
            close(fd_);
        }
        fd_ = new_fd;
    }

private:
    int fd_ = -1;
};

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
    std::unique_ptr<nux::View> view;
    nux::GraphicsEngine engine;

    template <typename T>
    [[nodiscard]] T* ViewAs() const {
        return dynamic_cast<T*>(view.get());
    }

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
};

struct PinnedFavoriteSpec {
    std::string key;
    unity::launcher::LauncherIcon::Ptr icon;
    std::vector<std::string> match_tokens;
};

struct ShellClientState {
    struct wl_display* display = nullptr;
    UniqueHandle<wl_registry> registry;
    UniqueHandle<wl_compositor> compositor;
    UniqueHandle<wl_shm> shm;
    UniqueHandle<zwlr_layer_shell_v1> layer_shell;
    UniqueHandle<wl_output> output;
    UniqueHandle<wl_seat> seat;
    UniqueHandle<wl_pointer> pointer;
    UniqueHandle<wl_keyboard> keyboard;

    UniqueHandle<wl_cursor_theme> cursor_theme;
    struct wl_cursor* default_cursor = nullptr;
    UniqueHandle<wl_surface> cursor_surface;
    int cursor_scale = 0;

    EGLDisplay egl_display = EGL_NO_DISPLAY;
    EGLConfig egl_config = nullptr;
    EGLContext egl_context = EGL_NO_CONTEXT;
    bool using_gles = true;

    UniqueHandle<::xkb_context> xkb_ctx;
    UniqueHandle<::xkb_keymap> xkb_keymap;
    UniqueHandle<::xkb_state> xkb_state;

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
    UniqueFd anim_fd;
    unity::switcher::SwitcherController switcher_controller;
    unity::wm::UnityWindowManagerBridge* bridge = nullptr;
    unity::compositor::UnityBlurBridge* blur_bridge = nullptr;

    std::array<NuxLayerSurface*, 6> AllSurfaces() const {
        return {wallpaper.get(), panel.get(),    launcher.get(),
                dash.get(),      switcher.get(), context_menu.get()};
    }

    NuxLayerSurface* FindSurface(struct wl_surface* wl_surf) const {
        if (!wl_surf) {
            return nullptr;
        }
        for (auto* surf : AllSurfaces()) {
            if (surf && surf->wl_surface == wl_surf) {
                return surf;
            }
        }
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
                   std::vector<unity::QuicklistMenuItem> items, bool left_anchor);
void HideQuicklist(ShellClientState* state);
void RenderSurface(NuxLayerSurface* surf);

// ShellDesktopSync.cpp
void SyncDesktopState(ShellClientState* state);

}  // namespace unity::shell
