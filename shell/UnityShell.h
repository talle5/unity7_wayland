#pragma once

#include "../Graphics/GraphicsEngine.h"
#include "../Graphics/Renderer2D.h"
#include "../launcher/SimpleLauncherIcon.h"
#include <cstring>
#include <iostream>
#include <memory>
#include <wayland-client.h>

#include "Dash.h"
#include "Launcher.h"
#include "TopPanel.h"

extern "C" {
#include "../wlr-layer-shell-unstable-v1-protocol.h"
}

class UnityShell;
static void frame_handle_done(void* data, wl_callback* callback, uint32_t time);
static constexpr wl_callback_listener frame_listener = {.done = frame_handle_done};

class UnityShell
{
private:
    wl_display* display = nullptr;
    wl_compositor* compositor = nullptr;
    zwlr_layer_shell_v1* layer_shell = nullptr;
    wl_surface* surface = nullptr;
    zwlr_layer_surface_v1* layer_surface = nullptr;

    int width = 0;
    int height = 0;
    bool configured = false;
    bool frame_started = false;

    unity::launcher::Launcher launcher;
    unity::shell::TopPanel top_panel;
    unity::shell::Dash dash;
    nux::GraphicsEngine& engine = nux::GraphicsEngine::GetInstance();
    Renderer2D renderer;

public:
    UnityShell() = default;

    ~UnityShell()
    {
        if (layer_surface)
            zwlr_layer_surface_v1_destroy(layer_surface);
        if (surface)
            wl_surface_destroy(surface);
        if (layer_shell)
            zwlr_layer_shell_v1_destroy(layer_shell);
        if (compositor)
            wl_compositor_destroy(compositor);
        if (display)
            wl_display_disconnect(display);
    }

    bool Initialize()
    {
        display = wl_display_connect(nullptr);
        if (!display)
            return false;

        wl_registry* reg = wl_display_get_registry(display);
        static constexpr wl_registry_listener reg_listener
            = {
                .global =
                [](void* data, wl_registry* r, uint32_t name, const char* interface,
                   uint32_t version)
                {
                    auto self = static_cast<UnityShell*>(data);
                    if (strcmp(interface, wl_compositor_interface.name) == 0)
                    {
                        self->compositor = static_cast<wl_compositor*>(
                            wl_registry_bind(r, name, &wl_compositor_interface, 4));
                    }
                    else if (strcmp(interface, zwlr_layer_shell_v1_interface.name) == 0)
                    {
                        self->layer_shell = static_cast<zwlr_layer_shell_v1*>(
                            wl_registry_bind(r, name, &zwlr_layer_shell_v1_interface, 1));
                    }
                },
                .global_remove = [](void*, wl_registry*, uint32_t)
                {
                }
            };

        wl_registry_add_listener(reg, &reg_listener, this);
        wl_display_roundtrip(display);

        surface = wl_compositor_create_surface(compositor);

        if (!engine.Initialize(display, surface, 1, 1))
            return false;

        layer_surface = zwlr_layer_shell_v1_get_layer_surface(
            layer_shell, surface, nullptr, ZWLR_LAYER_SHELL_V1_LAYER_TOP, "unity-launcher");

        zwlr_layer_surface_v1_set_anchor(layer_surface, ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT
                                         | ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP
                                         | ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM);
        zwlr_layer_surface_v1_set_size(layer_surface, 0, 0);

        static constexpr zwlr_layer_surface_v1_listener layer_listener
            = {
                .configure =
                [](void* data, zwlr_layer_surface_v1* surface, uint32_t serial, uint32_t w,
                   uint32_t h)
                {
                    const auto self = static_cast<UnityShell*>(data);
                    zwlr_layer_surface_v1_ack_configure(surface, serial);

                    if (w > 0 && h > 0)
                    {
                        self->width = w;
                        self->height = h;
                        // Como o Motor já nasceu ali em cima, o Resize agora funciona!
                        self->engine.ResizeWindow(w, h);
                        self->renderer.SetSize(w, h);
                        // self->launcher.ComputeContentSize();
                    }
                    self->configured = true;
                    wl_surface_commit(self->surface);
                },
                .closed =
                [](void* data, zwlr_layer_surface_v1*)
                {
                    auto self = static_cast<UnityShell*>(data);
                    wl_display_disconnect(self->display);
                    exit(0);
                }
            };

        zwlr_layer_surface_v1_add_listener(layer_surface, &layer_listener, this);

        wl_surface_commit(surface);
        wl_display_roundtrip(display);
        renderer.InitializeGL();
        float panel_height = 24.0f;
        top_panel.SetGeometry(width, panel_height);
        launcher.SetGeometry(nux::Rect(0.0f, panel_height, 64.0f, height - panel_height));
        return true;
    }

    void Run()
    {
        // 🚨 O PONTAPÉ DE SAÍDA (Tiramos de dentro do while!)
        // Lançamos o primeiro quadro à mão para forçar o Wayland a acordar.
        if (configured && !frame_started)
        {
            frame_started = true;
            wl_callback* cb = wl_surface_frame(surface);
            wl_callback_add_listener(cb, &frame_listener, this);
            Render();
        }

        // Agora sim, o dispatch pode dormir descansado.
        // Sempre que o ecrã desenhar o quadro, o "frame_listener" chama o Render() sozinho!
        while (wl_display_dispatch(display) != -1)
        {
            eventLoop();
        }
    }

    void eventLoop()
    {
        // 1. Descobrir onde o utilizador clicou
        // int clicked_icon_index = launcher.HandleClickAndReturnIndex(mouse_x, mouse_y);
        //
        // // 2. O Logótipo do topo é o índice 0!
        // if (clicked_icon_index == 0) {
        //     if (!dash.IsOpen()) {
        //         dash.Open();
        //         // AQUI: Chamar o seu código Wayland para criar a Layer Surface do Dash no modo OVERLAY
        //         // e pedir keyboard_interactivity!
        //     } else {
        //         dash.Close();
        //         // AQUI: Destruir a Layer Surface do Dash, devolvendo o foco ao SO.
        //     }
        // }
    }

    void Render()
    {
        if (!configured)
            return;

        engine.BeginFrame();
        engine.ClearScreen(0.18f, 0.04f, 0.14f, 1.0f); // Limpa com a cor beringela usando o motor
        top_panel.Draw(renderer);
        launcher.ComputeLayoutAndDraw(renderer);
        dash.Draw(renderer);
        engine.EndFrame();
        wl_surface_commit(surface);
    }

    void OnFrameDone(wl_callback* callback)
    {
        wl_callback_destroy(callback);
        wl_callback* cb = wl_surface_frame(surface);
        wl_callback_add_listener(cb, &frame_listener, this);
        Render();
    }
};

inline void frame_handle_done(void* data, wl_callback* callback, uint32_t)
{
    static_cast<UnityShell*>(data)->OnFrameDone(callback);
}
