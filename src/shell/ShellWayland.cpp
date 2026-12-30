#include <linux/input-event-codes.h>
#include <sys/mman.h>
#include <unistd.h>

#include <algorithm>
#include <cstring>
#include <iostream>

#include "ShellState.h"

namespace unity::shell {

namespace {

void OnFrameDone(void* data, struct wl_callback* cb, uint32_t /*time*/) {
    auto* surf = static_cast<NuxLayerSurface*>(data);
    if (surf && surf->frame_cb == cb) {
        surf->frame_cb = nullptr;
        surf->frame_pending = false;
    }
    wl_callback_destroy(cb);
}

// ============================================================================
// zwlr_layer_surface_v1 listener
// ============================================================================
void OnLayerSurfaceConfigure(void* data, struct zwlr_layer_surface_v1* layer_surface,
                             uint32_t serial, uint32_t width, uint32_t height) {
    auto* surf = static_cast<NuxLayerSurface*>(data);
    zwlr_layer_surface_v1_ack_configure(layer_surface, serial);

    if (!surf || !surf->client || !surf->mapped) {
        return;
    }

    int const new_w = (width > 0) ? static_cast<int>(width)
                                  : (surf->requested_width > 0 ? surf->requested_width : 1);
    int const new_h = (height > 0) ? static_cast<int>(height)
                                   : (surf->requested_height > 0 ? surf->requested_height : 1);

    surf->logical_width = new_w;
    surf->logical_height = new_h;
    surf->scale = std::max(1, surf->client->output_scale);

    int const buf_w = std::max(1, surf->logical_width * surf->scale);
    int const buf_h = std::max(1, surf->logical_height * surf->scale);

    if (!surf->egl_window) {
        surf->egl_window = wl_egl_window_create(surf->wl_surface, buf_w, buf_h);
        if (!surf->egl_window) {
            std::cerr << "[Unity-Nux] "
                         "Falha ao criar "
                         "wl_egl_window "
                         "para "
                      << surf->name << std::endl;
            return;
        }
        surf->egl_surface = eglCreateWindowSurface(
            surf->client->egl_display, surf->client->egl_config,
            reinterpret_cast<EGLNativeWindowType>(surf->egl_window), nullptr);
        if (surf->egl_surface == EGL_NO_SURFACE) {
            std::cerr << "[Unity-Nux] "
                         "Falha ao criar "
                         "EGLSurface "
                         "para "
                      << surf->name << " (err=0x" << std::hex << eglGetError() << std::dec << ")"
                      << std::endl;
            wl_egl_window_destroy(surf->egl_window);
            surf->egl_window = nullptr;
            return;
        }
    } else {
        wl_egl_window_resize(surf->egl_window, buf_w, buf_h, 0, 0);
    }

    // Restrict Top Panel pointer input
    // strictly to the top 24px bar (shadow
    // passes clicks through)
    if (surf->kind == SurfaceKind::PANEL && surf->client->compositor) {
        if (auto* region = wl_compositor_create_region(surf->client->compositor)) {
            wl_region_add(region, 0, 0, surf->logical_width, kTopPanelHeight);
            wl_surface_set_input_region(surf->wl_surface, region);
            wl_region_destroy(region);
        }
    }

    surf->configured = true;
    surf->needs_redraw = true;
    UpdateBlurRegions(surf->client);
}

void OnLayerSurfaceClosed(void* data, struct zwlr_layer_surface_v1* /*layer_surface*/) {
    auto* surf = static_cast<NuxLayerSurface*>(data);
    if (!surf || !surf->client) {
        return;
    }

    if (surf->kind == SurfaceKind::DASH) {
        SetDashVisible(surf->client, false);
    } else if (surf->kind == SurfaceKind::SWITCHER) {
        surf->client->switcher_controller.Hide(false);
    } else if (surf->kind == SurfaceKind::CONTEXT_MENU) {
        HideQuicklist(surf->client);
    } else {
        UnmapLayerSurface(surf);
    }
}

constexpr struct zwlr_layer_surface_v1_listener kLayerSurfaceListener = {
    .configure = OnLayerSurfaceConfigure,
    .closed = OnLayerSurfaceClosed,
};

// ============================================================================
// wl_output listener (bound up to v3)
// ============================================================================
void OnOutputGeometry(void*, struct wl_output*, int32_t, int32_t, int32_t, int32_t, int32_t,
                      char const*, char const*, int32_t) {}

void OnOutputMode(void* data, struct wl_output*, uint32_t flags, int32_t width, int32_t height,
                  int32_t /*refresh*/) {
    auto* state = static_cast<ShellClientState*>(data);
    if ((flags & WL_OUTPUT_MODE_CURRENT) && width > 0 && height > 0) {
        state->output_width = width;
        state->output_height = height;
    }
}

void OnOutputDone(void*, struct wl_output*) {}

void OnOutputScale(void* data, struct wl_output*, int32_t factor) {
    auto* state = static_cast<ShellClientState*>(data);
    if (factor > 0) {
        state->output_scale = factor;
    }
}

constexpr struct wl_output_listener kOutputListener = {
    .geometry = OnOutputGeometry,
    .mode = OnOutputMode,
    .done = OnOutputDone,
    .scale = OnOutputScale,
};

// ============================================================================
// wl_pointer listener (bound up to v5)
// ============================================================================
void ApplyDefaultCursor(ShellClientState* state, struct wl_pointer* pointer, uint32_t serial) {
    if (!pointer || !state->shm || !state->compositor) {
        return;
    }

    int const scale = std::max(1, state->output_scale);
    if (!state->cursor_theme || state->cursor_scale != scale) {
        if (state->cursor_theme) {
            wl_cursor_theme_destroy(state->cursor_theme);
            state->cursor_theme = nullptr;
            state->default_cursor = nullptr;
        }

        int base_size = 24;
        if (char const* env_size = std::getenv("XCURSOR_SIZE"); env_size && *env_size) {
            base_size = std::clamp(std::atoi(env_size), 16, 64);
        }
        int const pixel_size = base_size * scale;

        if (char const* env_theme = std::getenv("XCURSOR_THEME"); env_theme && *env_theme) {
            state->cursor_theme = wl_cursor_theme_load(env_theme, pixel_size, state->shm);
        }
        if (!state->cursor_theme) {
            state->cursor_theme = wl_cursor_theme_load("Adwaita", pixel_size, state->shm);
        }
        if (!state->cursor_theme) {
            state->cursor_theme = wl_cursor_theme_load(nullptr, pixel_size, state->shm);
        }

        if (state->cursor_theme) {
            state->default_cursor = wl_cursor_theme_get_cursor(state->cursor_theme, "left_ptr");
            if (!state->default_cursor) {
                state->default_cursor = wl_cursor_theme_get_cursor(state->cursor_theme, "default");
            }
        }
        state->cursor_scale = scale;
    }

    if (!state->cursor_surface) {
        state->cursor_surface = wl_compositor_create_surface(state->compositor);
    }
    if (!state->default_cursor || state->default_cursor->image_count == 0 ||
        !state->cursor_surface) {
        return;
    }

    auto* image = state->default_cursor->images[0];
    auto* buffer = wl_cursor_image_get_buffer(image);
    if (!buffer) {
        return;
    }

    wl_surface_set_buffer_scale(state->cursor_surface, scale);
    wl_surface_attach(state->cursor_surface, buffer, 0, 0);
    wl_surface_damage(state->cursor_surface, 0, 0, static_cast<int32_t>(image->width),
                      static_cast<int32_t>(image->height));
    wl_surface_commit(state->cursor_surface);
    wl_pointer_set_cursor(pointer, serial, state->cursor_surface,
                          static_cast<int32_t>(image->hotspot_x) / scale,
                          static_cast<int32_t>(image->hotspot_y) / scale);
}

void OnPointerEnter(void* data, struct wl_pointer* pointer, uint32_t serial,
                    struct wl_surface* wl_surf, wl_fixed_t sx, wl_fixed_t sy) {
    auto* state = static_cast<ShellClientState*>(data);
    auto* surf = state->FindSurface(wl_surf);
    state->pointer_focus = surf;
    state->pointer_x = wl_fixed_to_double(sx);
    state->pointer_y = wl_fixed_to_double(sy);

    ApplyDefaultCursor(state, pointer, serial);

    if (!surf) {
        return;
    }

    surf->engine.SetMousePosition(static_cast<float>(state->pointer_x),
                                  static_cast<float>(state->pointer_y));
    if (surf->panel_view &&
        surf->panel_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                          static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->launcher_view &&
        surf->launcher_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                             static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->dash_view && surf->dash_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                                            static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->switcher_view &&
        surf->switcher_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                             static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->quicklist_view &&
        surf->quicklist_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                              static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
}

void OnPointerLeave(void* data, struct wl_pointer*, uint32_t /*serial*/,
                    struct wl_surface* wl_surf) {
    auto* state = static_cast<ShellClientState*>(data);
    auto* surf = state->FindSurface(wl_surf);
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
        if (surf->quicklist_view && surf->quicklist_view->HandleMouseLeave()) {
            surf->needs_redraw = true;
        }
    }
    if (state->pointer_focus == surf) {
        state->pointer_focus = nullptr;
    }
}

void OnPointerMotion(void* data, struct wl_pointer*, uint32_t /*time*/, wl_fixed_t sx,
                     wl_fixed_t sy) {
    auto* state = static_cast<ShellClientState*>(data);
    state->pointer_x = wl_fixed_to_double(sx);
    state->pointer_y = wl_fixed_to_double(sy);

    auto* surf = state->pointer_focus;
    if (!surf) {
        return;
    }

    surf->engine.SetMousePosition(static_cast<float>(state->pointer_x),
                                  static_cast<float>(state->pointer_y));
    if (surf->panel_view &&
        surf->panel_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                          static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->launcher_view &&
        surf->launcher_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                             static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->dash_view && surf->dash_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                                            static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->switcher_view &&
        surf->switcher_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                             static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->quicklist_view &&
        surf->quicklist_view->HandleMouseMove(static_cast<float>(state->pointer_x),
                                              static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
}

void OnPointerButton(void* data, struct wl_pointer*, uint32_t /*serial*/, uint32_t time,
                     uint32_t button, uint32_t btn_state) {
    auto* state = static_cast<ShellClientState*>(data);
    auto* surf = state->pointer_focus;
    if (!surf) {
        return;
    }

    bool const pressed = (btn_state == WL_POINTER_BUTTON_STATE_PRESSED);
    surf->engine.SetMousePosition(static_cast<float>(state->pointer_x),
                                  static_cast<float>(state->pointer_y));

    if (button == BTN_RIGHT) {
        if (!pressed) {
            return;
        }
        if (surf->kind == SurfaceKind::CONTEXT_MENU) {
            HideQuicklist(state);
            return;
        }
        if (surf->kind == SurfaceKind::LAUNCHER && surf->launcher_view) {
            surf->launcher_view->HandleRightClick(static_cast<float>(state->pointer_x),
                                                  static_cast<float>(state->pointer_y));
            return;
        }
        if (surf->kind == SurfaceKind::WALLPAPER) {
            std::vector<unity::QuicklistMenuItem::Ptr> items;
            auto term = std::make_shared<unity::QuicklistMenuItemLabel>("Open Terminal");
            term->activated = []() { SpawnCommand("foot"); };
            items.push_back(term);

            auto files = std::make_shared<unity::QuicklistMenuItemLabel>("Open Files");
            files->activated = []() { SpawnCommand("nautilus"); };
            items.push_back(files);

            items.push_back(std::make_shared<unity::QuicklistMenuItemSeparator>());

            auto dash = std::make_shared<unity::QuicklistMenuItemLabel>("Open Dash");
            dash->activated = [state]() { SetDashVisible(state, true); };
            items.push_back(dash);

            auto settings = std::make_shared<unity::QuicklistMenuItemLabel>(
                "System "
                "Settings");
            settings->activated = []() {
                SpawnCommand(
                    "gnome-"
                    "control-"
                    "center");
            };
            items.push_back(settings);

            ShowQuicklist(state, static_cast<int>(state->pointer_x),
                          static_cast<int>(state->pointer_y), std::move(items), false);
            return;
        }
        return;
    }

    if (button != BTN_LEFT) {
        return;
    }

    if (surf->quicklist_view && pressed) {
        if (surf->quicklist_view->HandleMouseClick(static_cast<float>(state->pointer_x),
                                                   static_cast<float>(state->pointer_y))) {
            surf->needs_redraw = true;
        }
        return;
    }

    if (surf->panel_view &&
        surf->panel_view->HandleMouseButton(static_cast<float>(state->pointer_x),
                                            static_cast<float>(state->pointer_y), pressed, time)) {
        surf->needs_redraw = true;
    }

    if (!pressed) {
        return;
    }

    if (surf->kind == SurfaceKind::WALLPAPER && state->dash_visible) {
        SetDashVisible(state, false);
        return;
    }

    if (surf->launcher_view &&
        surf->launcher_view->HandleMouseClick(static_cast<float>(state->pointer_x),
                                              static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->dash_view &&
        surf->dash_view->HandleMouseClick(static_cast<float>(state->pointer_x),
                                          static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
    if (surf->switcher_view &&
        surf->switcher_view->HandleMouseClick(static_cast<float>(state->pointer_x),
                                              static_cast<float>(state->pointer_y))) {
        surf->needs_redraw = true;
    }
}

void OnPointerAxis(void* data, struct wl_pointer*, uint32_t /*time*/, uint32_t axis,
                   wl_fixed_t value) {
    auto* state = static_cast<ShellClientState*>(data);
    auto* surf = state->pointer_focus;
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

void OnPointerFrame(void*, struct wl_pointer*) {}
void OnPointerAxisSource(void*, struct wl_pointer*, uint32_t) {}
void OnPointerAxisStop(void*, struct wl_pointer*, uint32_t, uint32_t) {}
void OnPointerAxisDiscrete(void*, struct wl_pointer*, uint32_t, int32_t) {}

constexpr struct wl_pointer_listener kPointerListener = {
    .enter = OnPointerEnter,
    .leave = OnPointerLeave,
    .motion = OnPointerMotion,
    .button = OnPointerButton,
    .axis = OnPointerAxis,
    .frame = OnPointerFrame,
    .axis_source = OnPointerAxisSource,
    .axis_stop = OnPointerAxisStop,
    .axis_discrete = OnPointerAxisDiscrete,
};

// ============================================================================
// wl_keyboard listener + xkbcommon
// ============================================================================
void OnKeyboardKeymap(void* data, struct wl_keyboard*, uint32_t format, int32_t fd, uint32_t size) {
    auto* state = static_cast<ShellClientState*>(data);

    if (format != WL_KEYBOARD_KEYMAP_FORMAT_XKB_V1 || size == 0 || !state->xkb_ctx) {
        close(fd);
        return;
    }

    char* map_shm = static_cast<char*>(mmap(nullptr, size, PROT_READ, MAP_PRIVATE, fd, 0));
    if (map_shm == MAP_FAILED) {
        close(fd);
        return;
    }

    struct xkb_keymap* keymap = xkb_keymap_new_from_string(
        state->xkb_ctx, map_shm, XKB_KEYMAP_FORMAT_TEXT_V1, XKB_KEYMAP_COMPILE_NO_FLAGS);
    munmap(map_shm, size);
    close(fd);

    if (!keymap) {
        return;
    }

    struct xkb_state* xstate = xkb_state_new(keymap);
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
    state->xkb_state = xstate;
}

void OnKeyboardEnter(void* data, struct wl_keyboard*, uint32_t /*serial*/,
                     struct wl_surface* wl_surf, struct wl_array* /*keys*/) {
    auto* state = static_cast<ShellClientState*>(data);
    state->keyboard_focus = state->FindSurface(wl_surf);
}

void OnKeyboardLeave(void* data, struct wl_keyboard*, uint32_t /*serial*/,
                     struct wl_surface* wl_surf) {
    auto* state = static_cast<ShellClientState*>(data);
    auto* surf = state->FindSurface(wl_surf);
    if (state->keyboard_focus == surf) {
        state->keyboard_focus = nullptr;
    }
}

void OnKeyboardKey(void* data, struct wl_keyboard*, uint32_t /*serial*/, uint32_t /*time*/,
                   uint32_t key, uint32_t key_state) {
    auto* state = static_cast<ShellClientState*>(data);
    if (key_state != WL_KEYBOARD_KEY_STATE_PRESSED || !state->xkb_state) {
        return;
    }

    auto* surf = state->keyboard_focus;
    if (!surf || !surf->dash_view) {
        if (!surf || surf->kind != SurfaceKind::CONTEXT_MENU) {
            return;
        }
    }

    xkb_keycode_t const kc = key + 8;
    xkb_keysym_t const sym = xkb_state_key_get_one_sym(state->xkb_state, kc);
    uint32_t const uni = xkb_state_key_get_utf32(state->xkb_state, kc);

    if (surf->quicklist_view && surf->quicklist_view->HandleKeyPress(static_cast<uint32_t>(sym))) {
        surf->needs_redraw = true;
        return;
    }

    if (surf->dash_view && surf->dash_view->HandleKeyPress(static_cast<uint32_t>(sym), uni)) {
        surf->needs_redraw = true;
    }
}

void OnKeyboardModifiers(void* data, struct wl_keyboard*, uint32_t /*serial*/,
                         uint32_t mods_depressed, uint32_t mods_latched, uint32_t mods_locked,
                         uint32_t group) {
    auto* state = static_cast<ShellClientState*>(data);
    if (state->xkb_state) {
        xkb_state_update_mask(state->xkb_state, mods_depressed, mods_latched, mods_locked, 0, 0,
                              group);
    }
}

void OnKeyboardRepeatInfo(void*, struct wl_keyboard*, int32_t, int32_t) {}

constexpr struct wl_keyboard_listener kKeyboardListener = {
    .keymap = OnKeyboardKeymap,
    .enter = OnKeyboardEnter,
    .leave = OnKeyboardLeave,
    .key = OnKeyboardKey,
    .modifiers = OnKeyboardModifiers,
    .repeat_info = OnKeyboardRepeatInfo,
};

// ============================================================================
// wl_seat listener
// ============================================================================
void OnSeatCapabilities(void* data, struct wl_seat* seat, uint32_t caps) {
    auto* state = static_cast<ShellClientState*>(data);

    bool const has_pointer = (caps & WL_SEAT_CAPABILITY_POINTER) != 0;
    if (has_pointer && !state->pointer) {
        state->pointer = wl_seat_get_pointer(seat);
        wl_pointer_add_listener(state->pointer, &kPointerListener, state);
    } else if (!has_pointer && state->pointer) {
        wl_pointer_destroy(state->pointer);
        state->pointer = nullptr;
        state->pointer_focus = nullptr;
    }

    bool const has_keyboard = (caps & WL_SEAT_CAPABILITY_KEYBOARD) != 0;
    if (has_keyboard && !state->keyboard) {
        state->keyboard = wl_seat_get_keyboard(seat);
        wl_keyboard_add_listener(state->keyboard, &kKeyboardListener, state);
    } else if (!has_keyboard && state->keyboard) {
        wl_keyboard_destroy(state->keyboard);
        state->keyboard = nullptr;
        state->keyboard_focus = nullptr;
    }
}

void OnSeatName(void*, struct wl_seat*, char const*) {}

constexpr struct wl_seat_listener kSeatListener = {
    .capabilities = OnSeatCapabilities,
    .name = OnSeatName,
};

// ============================================================================
// wl_registry listener
// ============================================================================
void OnRegistryGlobal(void* data, struct wl_registry* registry, uint32_t name,
                      char const* interface, uint32_t version) {
    auto* state = static_cast<ShellClientState*>(data);

    if (std::strcmp(interface, wl_compositor_interface.name) == 0 && !state->compositor) {
        state->compositor = static_cast<struct wl_compositor*>(
            wl_registry_bind(registry, name, &wl_compositor_interface, std::min(version, 4u)));
    } else if (std::strcmp(interface, wl_shm_interface.name) == 0 && !state->shm) {
        state->shm = static_cast<struct wl_shm*>(
            wl_registry_bind(registry, name, &wl_shm_interface, std::min(version, 1u)));
    } else if (std::strcmp(interface, zwlr_layer_shell_v1_interface.name) == 0 &&
               !state->layer_shell) {
        state->layer_shell = static_cast<struct zwlr_layer_shell_v1*>(wl_registry_bind(
            registry, name, &zwlr_layer_shell_v1_interface, std::min(version, 4u)));
    } else if (std::strcmp(interface, wl_seat_interface.name) == 0 && !state->seat) {
        state->seat = static_cast<struct wl_seat*>(
            wl_registry_bind(registry, name, &wl_seat_interface, std::min(version, 5u)));
        wl_seat_add_listener(state->seat, &kSeatListener, state);
    } else if (std::strcmp(interface, wl_output_interface.name) == 0 && !state->output) {
        state->output = static_cast<struct wl_output*>(
            wl_registry_bind(registry, name, &wl_output_interface, std::min(version, 3u)));
        wl_output_add_listener(state->output, &kOutputListener, state);
    }
}

void OnRegistryGlobalRemove(void*, struct wl_registry*, uint32_t) {}

}  // namespace

constexpr struct wl_callback_listener kFrameListener = {
    .done = OnFrameDone,
};

constexpr struct wl_registry_listener kRegistryListener = {
    .global = OnRegistryGlobal,
    .global_remove = OnRegistryGlobalRemove,
};

bool InitEGL(ShellClientState* state) {
    PFNEGLGETPLATFORMDISPLAYEXTPROC
    get_platform_display = nullptr;
    auto* extensions = eglQueryString(EGL_NO_DISPLAY, EGL_EXTENSIONS);
    if (extensions && std::strstr(extensions, "EGL_EXT_platform_wayland")) {
        get_platform_display =
            reinterpret_cast<PFNEGLGETPLATFORMDISPLAYEXTPROC>(eglGetProcAddress("eglGetPlatformDi"
                                                                                "splayEXT"));
    }

    if (get_platform_display) {
        state->egl_display =
            get_platform_display(EGL_PLATFORM_WAYLAND_KHR, state->display, nullptr);
    } else {
        state->egl_display = eglGetDisplay(reinterpret_cast<EGLNativeDisplayType>(state->display));
    }

    if (state->egl_display == EGL_NO_DISPLAY) {
        std::cerr << "[Unity-Nux] eglGetDisplay "
                     "falhou."
                  << std::endl;
        return false;
    }

    EGLint major = 0;
    EGLint minor = 0;
    if (!eglInitialize(state->egl_display, &major, &minor)) {
        std::cerr << "[Unity-Nux] eglInitialize "
                     "falhou (err=0x"
                  << std::hex << eglGetError() << std::dec << ")" << std::endl;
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
        EGLConfig cfg = nullptr;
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

        state->egl_config = cfg;
        state->egl_context = ctx;
        state->using_gles = gles;
        return true;
    };

    if (!try_api(true) && !try_api(false)) {
        std::cerr << "[Unity-Nux] Falha ao criar "
                     "EGLContext (GLES 3.0 / GL "
                     "3.3)."
                  << std::endl;
        eglTerminate(state->egl_display);
        state->egl_display = EGL_NO_DISPLAY;
        return false;
    }

    std::cout << "[Unity-Nux] EGL " << major << "." << minor << " inicializado ("
              << (state->using_gles ? "GLES 3.0"
                                    : "Desktop GL "
                                      "3.3 Core")
              << ")" << std::endl;
    return true;
}

// ============================================================================
// Layer Surface lifecycle
// ============================================================================
void MapLayerSurface(NuxLayerSurface* surf) {
    if (!surf || !surf->client || surf->mapped) {
        return;
    }

    auto* state = surf->client;
    if (!state->compositor || !state->layer_shell) {
        return;
    }

    surf->wl_surface = wl_compositor_create_surface(state->compositor);
    if (!surf->wl_surface) {
        std::cerr << "[Unity-Nux] Falha ao criar "
                     "wl_surface para "
                  << surf->name << std::endl;
        return;
    }

    uint32_t layer = ZWLR_LAYER_SHELL_V1_LAYER_TOP;
    uint32_t anchor = 0;
    int32_t exclusive_zone = 0;
    int32_t margin_top = 0;
    int32_t margin_left = 0;
    uint32_t kb_mode = ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_NONE;

    if (surf->kind == SurfaceKind::WALLPAPER) {
        layer = ZWLR_LAYER_SHELL_V1_LAYER_BACKGROUND;
        anchor = ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP | ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM |
                 ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT | ZWLR_LAYER_SURFACE_V1_ANCHOR_RIGHT;
        surf->requested_width = 0;
        surf->requested_height = 0;
        exclusive_zone = -1;
        kb_mode = ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_NONE;
    } else if (surf->kind == SurfaceKind::PANEL) {
        layer = ZWLR_LAYER_SHELL_V1_LAYER_TOP;
        anchor = ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP | ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT |
                 ZWLR_LAYER_SURFACE_V1_ANCHOR_RIGHT;
        surf->requested_width = 0;
        surf->requested_height = kTopPanelHeight + kPanelShadowHeight;
        exclusive_zone = kTopPanelHeight;
        kb_mode = ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_NONE;
    } else if (surf->kind == SurfaceKind::LAUNCHER) {
        layer = ZWLR_LAYER_SHELL_V1_LAYER_TOP;
        anchor = ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT | ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP |
                 ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM;
        surf->requested_width = kLauncherWidth;
        surf->requested_height = 0;
        exclusive_zone = kLauncherWidth;
        kb_mode = ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_NONE;
    } else if (surf->kind == SurfaceKind::DASH) {
        int const dash_w =
            std::min(kDashDefaultWidth, std::max(320, state->output_width - kLauncherWidth));
        int const dash_h =
            std::min(kDashDefaultHeight, std::max(240, state->output_height - kTopPanelHeight));
        layer = ZWLR_LAYER_SHELL_V1_LAYER_OVERLAY;
        anchor = ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP | ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT;
        surf->requested_width = dash_w;
        surf->requested_height = dash_h;
        surf->logical_width = dash_w;
        surf->logical_height = dash_h;
        exclusive_zone = -1;
        margin_top = kTopPanelHeight;
        margin_left = kLauncherWidth;
        kb_mode = ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_EXCLUSIVE;
    } else {
        layer = ZWLR_LAYER_SHELL_V1_LAYER_OVERLAY;
        anchor = ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP | ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM |
                 ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT | ZWLR_LAYER_SURFACE_V1_ANCHOR_RIGHT;
        surf->requested_width = 0;
        surf->requested_height = 0;
        surf->logical_width = state->output_width;
        surf->logical_height = state->output_height;
        exclusive_zone = -1;
        kb_mode = (surf->kind == SurfaceKind::CONTEXT_MENU)
                      ? ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_ON_DEMAND
                      : ZWLR_LAYER_SURFACE_V1_KEYBOARD_INTERACTIVITY_NONE;
    }

    surf->layer_surface = zwlr_layer_shell_v1_get_layer_surface(
        state->layer_shell, surf->wl_surface, nullptr, layer, surf->name.c_str());
    if (!surf->layer_surface) {
        std::cerr << "[Unity-Nux] Falha ao criar "
                     "zwlr_layer_surface_v1 para "
                  << surf->name << std::endl;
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
    surf->mapped = true;
    surf->configured = false;
    surf->needs_redraw = false;
    surf->frame_pending = false;
}

void UnmapLayerSurface(NuxLayerSurface* surf) {
    if (!surf || !surf->client) {
        return;
    }

    auto* state = surf->client;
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

    surf->mapped = false;
    surf->configured = false;
    surf->needs_redraw = false;
}

}  // namespace unity::shell
