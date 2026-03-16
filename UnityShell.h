#pragma once

#include "NuxGraphics/GraphicsEngine.h"
#include "launcher/Launcher.h"
#include "launcher/SimpleLauncherIcon.h"
#include <cstring>
#include <iostream>
#include <memory>
#include <wayland-client.h>

extern "C" {
#include "wlr-layer-shell-unstable-v1-protocol.h"
}

// 1. Declaração antecipada da classe
class UnityShell;

// 2. Ponte entre C e C++ para o loop do Wayland
static void frame_handle_done(void *data, wl_callback *callback, uint32_t time);

static constexpr wl_callback_listener frame_listener = {.done = frame_handle_done};

class UnityShell
{
    private:
    wl_display *display                  = nullptr;
    wl_compositor *compositor            = nullptr;
    zwlr_layer_shell_v1 *layer_shell     = nullptr;
    wl_surface *surface                  = nullptr;
    zwlr_layer_surface_v1 *layer_surface = nullptr;

    int width       = 64;
    int height      = 1080;
    bool configured = false;
    unity::launcher::Launcher launcher;
    nux::GraphicsEngine &engine = nux::GraphicsEngine::GetInstance();

    public:
    UnityShell() = default;

    ~UnityShell()
    {
        if (display) {
            wl_display_disconnect(display);
        }
    }

    bool Initialize()
    {
        display = wl_display_connect(nullptr);
        if (!display)
            return false;

        wl_registry *reg = wl_display_get_registry(display);
        static const wl_registry_listener reg_listener
            = {.global =
                   [](void *data, wl_registry *r, uint32_t n, const char *id, uint32_t v) {
                       auto self = static_cast<UnityShell *>(data);
                       if (strcmp(id, wl_compositor_interface.name) == 0) {
                           self->compositor = static_cast<wl_compositor *>(
                               wl_registry_bind(r, n, &wl_compositor_interface, 4));
                       } else if (strcmp(id, zwlr_layer_shell_v1_interface.name) == 0) {
                           self->layer_shell = static_cast<zwlr_layer_shell_v1 *>(
                               wl_registry_bind(r, n, &zwlr_layer_shell_v1_interface, 1));
                       }
                   },
               .global_remove = [](void *data, wl_registry *r, uint32_t n) {}};

        wl_registry_add_listener(reg, &reg_listener, this);
        wl_display_roundtrip(display);

        if (!compositor || !layer_shell) {
            std::cerr << "Falha: Wayland Compositor ou Layer Shell não suportado." << std::endl;
            return false;
        }

        surface       = wl_compositor_create_surface(compositor);
        layer_surface = zwlr_layer_shell_v1_get_layer_surface(
            layer_shell, surface, nullptr, ZWLR_LAYER_SHELL_V1_LAYER_TOP, "unity-launcher");

        zwlr_layer_surface_v1_set_size(layer_surface, width, height);
        zwlr_layer_surface_v1_set_anchor(layer_surface, ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT
                                                            | ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP
                                                            | ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM);

        static constexpr zwlr_layer_surface_v1_listener layer_surface_listener
            = {.configure =
                   [](void *data, zwlr_layer_surface_v1 *surface, uint32_t serial, uint32_t w,
                      uint32_t h) {
                       auto self = static_cast<UnityShell *>(data);
                       zwlr_layer_surface_v1_ack_configure(surface, serial);

                       if (w > 0 && h > 0) {
                           self->width  = w;
                           self->height = h;
                           nux::GraphicsEngine::GetInstance().ResizeWindow(w, h);
                           self->launcher.SetGeometry(nux::Geometry(0, 0, w, h));
                       }
                       self->configured = true;
                   },
               .closed = [](void *data, zwlr_layer_surface_v1 *surface) {}};

        zwlr_layer_surface_v1_add_listener(layer_surface, &layer_surface_listener, this);

        wl_surface_commit(surface);
        wl_display_roundtrip(display);

        if (!nux::GraphicsEngine::GetInstance().Initialize(display, surface, width, height)) {
            return false;
        }

        // --- A CORREÇÃO CRÍTICA DO C++ ---
        // Dá a geometria AO LAUNCHER antes de ele tentar posicionar os ícones internamente!
        launcher.SetGeometry(nux::Geometry(0, 0, width, height));

        InitIcons();

        return true;
    }

    void InitIcons()
    {
        auto icon1 = std::make_shared<unity::launcher::SimpleLauncherIcon>(
            unity::launcher::AbstractLauncherIcon::IconType::DESKTOP);

        // Pedimos ao Gestor para carregar a matriz embutida e guardar com o nome "bfb"
        icon1->my_texture_id_ = nux::TextureManager::Get().GetTextureFromMemory(
            "bfb_system_icon", launcher_bfb_png, launcher_bfb_png_len);

        icon1->hover_progress_ = 1.0f;
        launcher.Add(icon1);
    }

    void Render()
    {
        if (!configured)
            return;

        // Pega a REFERÊNCIA real do motor (Note o &)
        auto &engine = nux::GraphicsEngine::GetInstance();

        engine.BeginFrame();

        // Liga a Transparência
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        // Desenha o Fundo da Barra
        glClearColor(0.08f, 0.08f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Informa o Launcher do tamanho antes de desenhar!
        launcher.SetGeometry(nux::Geometry(0, 0, width, height));
        launcher.ComputeContentSizeWithDimensions(width, height);
        launcher.Draw(engine, true);

        engine.EndFrame();
    }

    void Run()
    {
        glViewport(0, 0, width, height);
        if (configured) {
            wl_callback *cb = wl_surface_frame(surface);
            wl_callback_add_listener(cb, &frame_listener, this);
            Render(); // O primeiro frame que acorda a janela!
        }

        while (wl_display_dispatch(display) != -1) {}
    }

    void OnFrameDone(wl_callback *callback)
    {
        if (callback) {
            wl_callback_destroy(callback);
        }

        if (configured) {
            wl_callback *cb = wl_surface_frame(surface);
            wl_callback_add_listener(cb, &frame_listener, this);
            Render();
        }
    }
};

// Implementação da ponte C -> C++ no final do ficheiro
inline void frame_handle_done(void *data, wl_callback *callback, uint32_t /*time*/)
{ static_cast<UnityShell *>(data)->OnFrameDone(callback); }
