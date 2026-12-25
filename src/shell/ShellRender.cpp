#include <sys/timerfd.h>

#include <algorithm>
#include <iostream>

#include "ShellState.h"

namespace unity::shell {

void UpdateBlurRegions(ShellClientState* state) {
    if (!state || !state->blur_bridge) {
        return;
    }

    if (state->launcher && state->launcher->mapped && state->launcher->configured) {
        state->blur_bridge->SetRegion(unity::compositor::BlurRegion{
            .tag = "UnityLauncher",
            .match_x = 0,
            .match_y = kTopPanelHeight,
            .match_w = state->launcher->logical_width,
            .match_h = state->launcher->logical_height,
            .blur_x = 0,
            .blur_y = kTopPanelHeight,
            .blur_w = state->launcher->logical_width,
            .blur_h = state->launcher->logical_height,
            .overlay_alpha = 0.67f,
            .active = true,
        });
    } else {
        state->blur_bridge->ClearRegion("UnityLauncher");
    }

    if ((state->dash_visible || state->dash_anim_progress > 0.001f) && state->dash &&
        state->dash->mapped && state->dash->configured) {
        constexpr int kDashShadowMargin = 10;
        int const slide_off = static_cast<int>((1.0f - state->dash_anim_progress) * 28.0f);
        state->blur_bridge->SetRegion(unity::compositor::BlurRegion{
            .tag = "UnityDash",
            .match_x = kLauncherWidth,
            .match_y = kTopPanelHeight,
            .match_w = state->dash->logical_width,
            .match_h = state->dash->logical_height,
            .blur_x = kLauncherWidth,
            .blur_y = kTopPanelHeight,
            .blur_w = std::max(0, state->dash->logical_width - kDashShadowMargin - slide_off),
            .blur_h = std::max(0, state->dash->logical_height - kDashShadowMargin),
            .overlay_alpha = 0.22f * state->dash_anim_progress,
            .round_bottom_right = 14.5f,
            .active = true,
        });
    } else {
        state->blur_bridge->ClearRegion("UnityDash");
    }

    if (state->dash_visible && state->panel && state->panel->mapped && state->panel->configured) {
        state->blur_bridge->SetRegion(unity::compositor::BlurRegion{
            .tag = "UnityTopPanel",
            .match_x = 0,
            .match_y = 0,
            .match_w = state->panel->logical_width,
            .match_h = state->panel->logical_height,
            .blur_x = 0,
            .blur_y = 0,
            .blur_w = state->panel->logical_width,
            .blur_h = kTopPanelHeight,
            .overlay_alpha = 0.85f,
            .active = true,
        });
    } else {
        state->blur_bridge->ClearRegion("UnityTopPanel");
    }

    if (state->switcher_controller.Visible() && state->switcher && state->switcher->mapped &&
        state->switcher->configured && state->switcher->switcher_view) {
        auto const bg = state->switcher->switcher_view->GetBackgroundGeometry();
        if (bg.width > 0 && bg.height > 0) {
            state->blur_bridge->SetRegion(unity::compositor::BlurRegion{
                .tag = "UnitySwitcher",
                .match_x = 0,
                .match_y = 0,
                .match_w = state->switcher->logical_width,
                .match_h = state->switcher->logical_height,
                .blur_x = bg.x,
                .blur_y = bg.y,
                .blur_w = bg.width,
                .blur_h = bg.height,
                .overlay_alpha = 0.78f,
                .active = true,
            });
        } else {
            state->blur_bridge->ClearRegion("UnitySwitcher");
        }
    } else {
        state->blur_bridge->ClearRegion("UnitySwitcher");
    }

    if (state->context_menu && state->context_menu->mapped && state->context_menu->configured &&
        state->context_menu->quicklist_view && state->context_menu->quicklist_view->IsOpen()) {
        auto const mg = state->context_menu->quicklist_view->GetMenuGeometry();
        if (mg.width > 0 && mg.height > 0) {
            // Include the 10px left anchor
            // arrow + soft drop shadow so
            // UnityBlurRenderer composites the
            // entire Quicklist instead of
            // clipping the triangle at mg.x.
            constexpr int kArrowPadLeft = 14;
            constexpr int kShadowPad = 6;
            int const bx = std::max(0, mg.x - kArrowPadLeft);
            int const by = std::max(0, mg.y - kShadowPad);
            int const bw = (mg.x + mg.width + kShadowPad) - bx;
            int const bh = (mg.y + mg.height + kShadowPad) - by;
            state->blur_bridge->SetRegion(unity::compositor::BlurRegion{
                .tag = "UnityContextMen"
                       "u",
                .match_x = 0,
                .match_y = 0,
                .match_w = state->context_menu->logical_width,
                .match_h = state->context_menu->logical_height,
                .blur_x = bx,
                .blur_y = by,
                .blur_w = bw,
                .blur_h = bh,
                .overlay_alpha = 0.0f,
                .active = true,
            });
        } else {
            state->blur_bridge->ClearRegion("UnityContextMenu");
        }
    } else {
        state->blur_bridge->ClearRegion("UnityContextMenu");
    }
}

// ============================================================================
// Frame callback
// ============================================================================

void SetAnimTimerArmed(ShellClientState* state, bool armed) {
    if (!state || state->anim_fd < 0) {
        return;
    }
    struct itimerspec ts{};
    if (armed) {
        ts.it_value.tv_nsec = 16000000;  // ~60 Hz
        ts.it_interval.tv_nsec = 16000000;
    }
    timerfd_settime(state->anim_fd, 0, &ts, nullptr);
}

void StepAnimations(ShellClientState* state) {
    if (!state || !state->dash_anim_active) {
        return;
    }

    auto const now = std::chrono::steady_clock::now();
    double const elapsed_ms =
        std::chrono::duration<double, std::milli>(now - state->dash_anim_start).count();
    float const t =
        std::clamp(static_cast<float>(elapsed_ms / state->dash_anim_duration_ms), 0.0f, 1.0f);

    // Cubic ease-out when opening, cubic ease-in
    // when closing (Unity 7 feel)
    bool const opening = (state->dash_anim_target > state->dash_anim_from);
    float const eased = opening ? (1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t)) : (t * t * t);
    state->dash_anim_progress =
        state->dash_anim_from + (state->dash_anim_target - state->dash_anim_from) * eased;

    if (state->dash && state->dash->dash_view) {
        state->dash->dash_view->SetOpenProgress(state->dash_anim_progress);
        state->dash->needs_redraw = true;
    }

    if (t >= 1.0f) {
        state->dash_anim_active = false;
        state->dash_anim_progress = state->dash_anim_target;
        SetAnimTimerArmed(state, false);
        if (state->dash_anim_target <= 0.0f && state->dash) {
            if (state->dash->dash_view) {
                state->dash->dash_view->AboutToHide();
            }
            UnmapLayerSurface(state->dash.get());
        }
    }

    UpdateBlurRegions(state);
}

void SetDashVisible(ShellClientState* state, bool visible) {
    if (!state || !state->dash) {
        return;
    }
    if (state->dash_visible == visible && !state->dash_anim_active) {
        return;
    }

    state->dash_visible = visible;
    state->dash_anim_from = state->dash_anim_progress;
    state->dash_anim_target = visible ? 1.0f : 0.0f;
    state->dash_anim_duration_ms = visible ? 220.0 : 160.0;
    state->dash_anim_start = std::chrono::steady_clock::now();
    state->dash_anim_active = true;

    if (visible) {
        if (state->dash->dash_view) {
            state->dash->dash_view->AboutToShow();
            state->dash->dash_view->SetOpenProgress(state->dash_anim_progress);
        }
        if (!state->dash->mapped) {
            MapLayerSurface(state->dash.get());
        }
        if (state->panel && state->panel->panel_view) {
            state->panel->panel_view->SetOverlayOpen(true, state->dash->logical_width);
            state->panel->needs_redraw = true;
        }
    } else {
        if (state->panel && state->panel->panel_view) {
            state->panel->panel_view->SetOverlayOpen(false, 0);
            state->panel->needs_redraw = true;
        }
    }

    SetAnimTimerArmed(state, true);
    UpdateBlurRegions(state);
}

void ShowQuicklist(ShellClientState* state, int x, int y,
                   std::vector<unity::QuicklistMenuItem::Ptr> items, bool left_anchor) {
    if (!state || !state->context_menu || !state->context_menu->quicklist_view) {
        return;
    }
    auto* ql = state->context_menu->quicklist_view;
    ql->RemoveAllMenuItem();
    for (auto& item : items) {
        ql->AddMenuItem(std::move(item));
    }
    ql->ShowQuicklistWithTipAt(x, y, left_anchor);
    if (!state->context_menu->mapped) {
        MapLayerSurface(state->context_menu.get());
    }
    state->context_menu->needs_redraw = true;
    UpdateBlurRegions(state);
}

void HideQuicklist(ShellClientState* state) {
    if (!state || !state->context_menu) {
        return;
    }
    if (state->context_menu->quicklist_view) {
        state->context_menu->quicklist_view->Hide();
    }
    UnmapLayerSurface(state->context_menu.get());
    UpdateBlurRegions(state);
}

void EnsureGLResources(NuxLayerSurface* surf) {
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
        bool const font_ok = surf->engine.LoadFont(font_path, font_size);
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

void RenderSurface(NuxLayerSurface* surf) {
    if (!surf || !surf->client || !surf->mapped || !surf->configured ||
        surf->egl_surface == EGL_NO_SURFACE || !surf->needs_redraw || surf->frame_pending) {
        return;
    }

    auto* state = surf->client;
    if (!eglMakeCurrent(state->egl_display, surf->egl_surface, surf->egl_surface,
                        state->egl_context)) {
        std::cerr << "[Unity-Nux] eglMakeCurrent "
                     "falhou em "
                  << surf->name << " (err=0x" << std::hex << eglGetError() << std::dec << ")"
                  << std::endl;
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
    if (surf->quicklist_view) {
        surf->quicklist_view->Resize(surf->logical_width, surf->logical_height);
    }

    if (surf->nux_window) {
        surf->nux_window->SetGeometry(
            nux::Geometry(0, 0, surf->logical_width, surf->logical_height));
        surf->engine.BeginFrame();
        surf->nux_window->ProcessDraw(surf->engine, true);
        surf->engine.EndFrame();
    }

    // Request frame callback BEFORE swapping
    // buffers
    surf->frame_cb = wl_surface_frame(surf->wl_surface);
    wl_callback_add_listener(surf->frame_cb, &kFrameListener, surf);
    surf->frame_pending = true;
    surf->needs_redraw = false;

    if (!eglSwapBuffers(state->egl_display, surf->egl_surface)) {
        std::cerr << "[Unity-Nux] eglSwapBuffers "
                     "falhou em "
                  << surf->name << " (err=0x" << std::hex << eglGetError() << std::dec << ")"
                  << std::endl;
        if (surf->frame_cb) {
            wl_callback_destroy(surf->frame_cb);
            surf->frame_cb = nullptr;
            surf->frame_pending = false;
        }
        return;
    }

    if (!surf->first_frame_logged) {
        surf->first_frame_logged = true;
        GLenum const err = glGetError();
        std::cout << "[Unity-Nux] Primeiro frame "
                     "renderizado: "
                  << surf->name << " (" << surf->logical_width << "x" << surf->logical_height
                  << ", scale=" << safe_scale << ", glError=0x" << std::hex << err << std::dec
                  << ")" << std::endl;
    }
}

}  // namespace unity::shell
