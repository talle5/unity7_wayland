//
// Created by talles on 13/03/2026.
//
#ifndef UNITY_MUTTER_UNITYSHELL_H
#define UNITY_MUTTER_UNITYSHELL_H
#include "NuxGraphics/GraphicsEngine.h"
#include "launcher/Launcher.h"
#include "launcher/LauncherController.h"
#include <EGL/egl.h>
#include <EGL/eglplatform.h>
#include <GLES2/gl2.h>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <memory>
#include <wayland-client-protocol.h>
#include <wayland-client-core.h>
#include <wayland-egl-core.h>
#include <wayland-util.h>

#define STB_IMAGE_IMPLEMENTATION
#include "NuxGraphics/stb_image.h"

extern "C" {
#define namespace protocol_namespace
inline const wl_interface xdg_popup_interface = {};
#include "wlr-layer-shell-unstable-v1-protocol.h"
#include "wlr-layer-shell-unstable-v1-protocol.c"
#undef namespace
}

#include <vector>
#include <string>

struct LauncherIconData
{
    std::string name;
    std::string exec_path;
    GLuint texture_id;
    float x, y, size;
    float hover_progress;
};

class UnityShell;
static void frame_handle_done(void* data, struct wl_callback* callback, uint32_t time);
static const struct wl_callback_listener frame_listener = {
    .done = frame_handle_done
};

class UnityShell
{
public:
    UnityShell() = default;

    ~UnityShell()
    {
        launcher_.reset();

        if (egl_display_ != EGL_NO_DISPLAY)
        {
            eglMakeCurrent(egl_display_, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
            if (egl_context_ != EGL_NO_CONTEXT) eglDestroyContext(egl_display_, egl_context_);
            if (egl_surface_ != EGL_NO_SURFACE) eglDestroySurface(egl_display_, egl_surface_);
            eglTerminate(egl_display_);
        }
        if (egl_window_) wl_egl_window_destroy(egl_window_);
        if (layer_surface_) zwlr_layer_surface_v1_destroy(layer_surface_);
        if (surface_) wl_surface_destroy(surface_);
        if (layer_shell_) zwlr_layer_shell_v1_destroy(layer_shell_);
        if (compositor_) wl_compositor_destroy(compositor_);
        if (display_) wl_display_disconnect(display_);
    }

    bool Initialize()
    {
        // 1. Negocia o tamanho e o espaço com o Compositor
        if (!InitWayland()) return false;

        // 2. Inicializa o contexto Gráfico (O .configure já nos deu o width/height corretos)
        if (!InitEGL()) return false;

        // 3. Inicializa os componentes do Unity7/Nux
        InitNux();
        return true;
    }

    void Run()
    {
        std::cout << "🚀 A entrar no loop principal do Wayland..." << std::endl;
        Render();

        // O Novo Loop Mágico:
        // wl_display_dispatch bloqueia a thread (dorme) até haver eventos do Wayland.
        // Quando o monitor pedir um novo frame, ele acorda, roda o frame_handle_done,
        // que roda o Render(), e volta a dormir. Uso de CPU: ~0% em idle.
        while (wl_display_dispatch(display_) != -1)
        {
            // O loop agora é passivo! Tudo acontece em resposta a eventos.
        }
    }

    void Render()
    {
        if (!configured_) return;

        nux::GraphicsEngine& engine = nux::GraphicsEngine::GetPtr();
        engine.SetViewport(width_, height_);

        if (launcher_) {
            launcher_->SetGeometry(nux::Geometry(0, 0, width_, height_));
            launcher_->ComputeContentSize();

            engine.BeginFrame();
            engine.BeginFrame();
            // Limpa o fundo com um azul escuro semi-transparente (estilo Unity)
            glClearColor(0.15f, 0.05f, 0.15f, 0.8f);
            glClear(GL_COLOR_BUFFER_BIT);
            launcher_->Draw(engine, true);
            engine.EndFrame();
        }

        // --- A MÁGICA DO WAYLAND ---
        // Pede ao Wayland: "Me chame de volta no próximo frame V-Sync"
        struct wl_callback* frame_callback = wl_surface_frame(surface_);
        wl_callback_add_listener(frame_callback, &frame_listener, this);

        // Submete os pixels e o pedido de callback ao compositor
        eglSwapBuffers(egl_display_, egl_surface_);
    }

private:
    wl_display* display_ = nullptr;
    wl_compositor* compositor_ = nullptr;
    zwlr_layer_shell_v1* layer_shell_ = nullptr;
    wl_surface* surface_ = nullptr;
    zwlr_layer_surface_v1* layer_surface_ = nullptr;
    wl_egl_window* egl_window_ = nullptr;

    EGLDisplay egl_display_ = EGL_NO_DISPLAY;
    EGLContext egl_context_ = EGL_NO_CONTEXT;
    EGLSurface egl_surface_ = EGL_NO_SURFACE;
    EGLConfig egl_config_ = nullptr;

    int width_{64};
    int height_{1080};
    bool configured_{false};
    GLuint my_icon_texture{0};

    std::vector<LauncherIconData> launcher_icons_;
    std::shared_ptr<unity::launcher::Launcher> launcher_;

    bool InitWayland()
    {
        display_ = wl_display_connect(nullptr);
        if (!display_)
        {
            std::cerr << "Falha ao conectar ao display Wayland" << std::endl;
            return false;
        }

        wl_registry* registry = wl_display_get_registry(display_);
        static constexpr wl_registry_listener registry_listener = {
            .global = [](void* data, struct wl_registry* registry, uint32_t name, const char* interface, uint32_t version)
            {
                auto self = static_cast<UnityShell*>(data);
                if (strcmp(interface, "wl_compositor") == 0) {
                    self->compositor_ = static_cast<struct wl_compositor*>(wl_registry_bind(registry, name, &wl_compositor_interface, 4));
                } else if (strcmp(interface, "zwlr_layer_shell_v1") == 0) {
                    self->layer_shell_ = static_cast<struct zwlr_layer_shell_v1*>(wl_registry_bind(registry, name, &zwlr_layer_shell_v1_interface, 1));
                }
            },
            .global_remove = [](void*, struct wl_registry*, uint32_t) {}
        };

        wl_registry_add_listener(registry, &registry_listener, this);
        wl_display_roundtrip(display_);

        if (!compositor_ || !layer_shell_) return false;

        surface_ = wl_compositor_create_surface(compositor_);
        layer_surface_ = zwlr_layer_shell_v1_get_layer_surface(layer_shell_, surface_, nullptr, ZWLR_LAYER_SHELL_V1_LAYER_TOP, "unity-launcher");

        static constexpr  zwlr_layer_surface_v1_listener layer_surface_listener = {
            .configure = [](void* data, struct zwlr_layer_surface_v1* surface, uint32_t serial, uint32_t width, uint32_t height)
            {
                auto self = static_cast<UnityShell*>(data);
                zwlr_layer_surface_v1_ack_configure(surface, serial);

                if (width > 0) self->width_ = width;
                if (height > 0) self->height_ = height;

                if (self->egl_window_) {
                    wl_egl_window_resize(self->egl_window_, self->width_, self->height_, 0, 0);
                }

                self->configured_ = true;
                // NOTA: A antiga "linha mágica" foi removida daqui para evitar o crash do EGL!
            },
            .closed = [](void*, struct zwlr_layer_surface_v1*) { exit(0); }
        };

        zwlr_layer_surface_v1_add_listener(layer_surface_, &layer_surface_listener, this);
        zwlr_layer_surface_v1_set_size(layer_surface_, width_, 0);
        zwlr_layer_surface_v1_set_anchor(layer_surface_, ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT | ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP | ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM);

        // Dispara o pedido e bloqueia até o compositor enviar as dimensões reais (.configure)
        wl_surface_commit(surface_);
        wl_display_roundtrip(display_);

        return true;
    }

    bool InitEGL()
    {
        egl_display_ = eglGetDisplay(reinterpret_cast<EGLNativeDisplayType>(display_));
        if (egl_display_ == EGL_NO_DISPLAY) return false;

        if (!eglInitialize(egl_display_, nullptr, nullptr)) return false;

        const EGLint attributes[] = {
            EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
            EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
            EGL_BLUE_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_RED_SIZE, 8,
            EGL_ALPHA_SIZE, 8,
            EGL_NONE
        };

        EGLint num_config;
        eglChooseConfig(egl_display_, attributes, &egl_config_, 1, &num_config);
        eglBindAPI(EGL_OPENGL_ES_API);

        EGLint context_attribs[] = {EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE};
        egl_context_ = eglCreateContext(egl_display_, egl_config_, EGL_NO_CONTEXT, context_attribs);

        egl_window_ = wl_egl_window_create(surface_, width_, height_);
        egl_surface_ = eglCreateWindowSurface(egl_display_, egl_config_, reinterpret_cast<EGLNativeWindowType>(egl_window_), nullptr);
        eglMakeCurrent(egl_display_, egl_surface_, egl_surface_, egl_context_);

        return true;
    }

    void InitNux()
    {
        nux::GraphicsEngine& engine = nux::GraphicsEngine::GetPtr();
        engine.Initialize(egl_display_, egl_context_, width_, height_);

        launcher_ = std::make_shared<unity::launcher::Launcher>();

        // --- FORÇANDO A CRIAÇÃO DE ÍCONES NA BARRA ---
        auto icon_teste = std::make_shared<unity::launcher::SimpleLauncherIcon>(unity::launcher::AbstractLauncherIcon::IconType::DESKTOP);

        // COLOQUE O CAMINHO ABSOLUTO PARA UM .PNG AQUI!
        // Não use SVG neste momento.
        icon_teste->icon_name = "/home/talles/Documentos/code/c++/unity/teste.png";

        // Posição x=8, y=8, tamanho=48x48 (típico do Unity7)
        icon_teste->SetGeometry(nux::Geometry(8, 8, 48, 48));

        // Adiciona ao Launcher.
        // (Use o método correspondente que você tem na sua classe Launcher,
        // pode ser AddChild, AddView, AddIcon...)
        launcher_->Add(icon_teste);

        std::cout << "[Unity-Shell] Nux Inicializado e ícones injetados!" << std::endl;
    }
};

// Implementação do callback de frame fora da classe (C-style link)
static void frame_handle_done(void* data, struct wl_callback* callback, uint32_t /*time*/)
{
    // 1. Destruímos o callback antigo (obrigatório no Wayland)
    if (callback) {
        wl_callback_destroy(callback);
    }

    // 2. Recuperamos nossa instância do shell
    auto self = static_cast<UnityShell*>(data);

    // 3. Desenhamos e enfileiramos o PRÓXIMO frame!
    self->Render();
}
#endif //UNITY_MUTTER_UNITYSHELL_H
