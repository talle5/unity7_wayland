#include "NuxGraphics/GraphicsEngine.h"
#include "launcher/Launcher.h"
#include "launcher/LauncherController.h"
#include "launcher/LauncherIcon.h"
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <cstring>
#include <iostream>
#include <memory>
#include <wayland-client.h>
#include <wayland-egl.h>
#include <glib.h>

extern "C" {
#define namespace protocol_namespace
const struct wl_interface xdg_popup_interface = {};
#include "wlr-layer-shell-unstable-v1-protocol.c"
#include "wlr-layer-shell-unstable-v1-protocol.h"
#undef namespace
}

class UnityShell
{
    public:
    UnityShell() : width_(64), height_(1080) {}

    bool Initialize()
    {
        if (!InitWayland())
            return false;
        if (!InitEGL())
            return false;
        InitNux();
        return true;
    }

    void Run()
    {
        while (wl_display_dispatch(display_) != -1) {
            Render();
        }
    }

    ~UnityShell()
    {
        if (egl_display_ != EGL_NO_DISPLAY) {
            eglMakeCurrent(egl_display_, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
            if (egl_context_ != EGL_NO_CONTEXT)
                eglDestroyContext(egl_display_, egl_context_);
            if (egl_surface_ != EGL_NO_SURFACE)
                eglDestroySurface(egl_display_, egl_surface_);
            eglTerminate(egl_display_);
        }
        if (egl_window_)
            wl_egl_window_destroy(egl_window_);
        if (layer_surface_)
            zwlr_layer_surface_v1_destroy(layer_surface_);
        if (surface_)
            wl_surface_destroy(surface_);
        if (layer_shell_)
            zwlr_layer_shell_v1_destroy(layer_shell_);
        if (compositor_)
            wl_compositor_destroy(compositor_);
        if (display_)
            wl_display_disconnect(display_);
    }

    private:
    // Wayland State
    struct wl_display *display_                  = nullptr;
    struct wl_compositor *compositor_            = nullptr;
    struct zwlr_layer_shell_v1 *layer_shell_     = nullptr;
    struct wl_surface *surface_                  = nullptr;
    struct zwlr_layer_surface_v1 *layer_surface_ = nullptr;
    struct wl_egl_window *egl_window_            = nullptr;

    // EGL State
    EGLDisplay egl_display_ = EGL_NO_DISPLAY;
    EGLContext egl_context_ = EGL_NO_CONTEXT;
    EGLSurface egl_surface_ = EGL_NO_SURFACE;
    EGLConfig egl_config_   = nullptr;

    int width_;
    int height_;
    bool configured_ = false;

    std::shared_ptr<unity::launcher::Launcher> launcher
        = std::make_shared<unity::launcher::Launcher>();

    nux::Area *launcher_view = launcher.get();

    bool InitWayland()
    {
        display_ = wl_display_connect(NULL);
        if (!display_) {
            std::cerr << "Falha ao conectar ao display Wayland" << std::endl;
            return false;
        }

        struct wl_registry *registry = wl_display_get_registry(display_);
        static const struct wl_registry_listener registry_listener
            = {.global =
                   [](void *data, struct wl_registry *registry, uint32_t name,
                      const char *interface, uint32_t version) {
                       auto self = static_cast<UnityShell *>(data);
                       if (strcmp(interface, "wl_compositor") == 0) {
                           self->compositor_ = (struct wl_compositor *)wl_registry_bind(
                               registry, name, &wl_compositor_interface, 4);
                       } else if (strcmp(interface, "zwlr_layer_shell_v1") == 0) {
                           self->layer_shell_ = (struct zwlr_layer_shell_v1 *)wl_registry_bind(
                               registry, name, &zwlr_layer_shell_v1_interface, 1);
                       }
                   },
               .global_remove = [](void *, struct wl_registry *, uint32_t) {}};
        wl_registry_add_listener(registry, &registry_listener, this);
        wl_display_roundtrip(display_);

        if (!compositor_ || !layer_shell_) {
            std::cerr << "Compositor ou Layer Shell não suportados" << std::endl;
            return false;
        }

        surface_       = wl_compositor_create_surface(compositor_);
        layer_surface_ = zwlr_layer_shell_v1_get_layer_surface(
            layer_shell_, surface_, NULL, ZWLR_LAYER_SHELL_V1_LAYER_TOP, "unity-launcher");

        static const struct zwlr_layer_surface_v1_listener layer_surface_listener
            = {.configure =
                   [](void *data, struct zwlr_layer_surface_v1 *surface, uint32_t serial,
                      uint32_t width, uint32_t height) {
                       auto self = static_cast<UnityShell *>(data);
                       zwlr_layer_surface_v1_ack_configure(surface, serial);
                       self->width_      = width;
                       self->height_     = height;
                       self->configured_ = true;
                       if (self->egl_window_) {
                           wl_egl_window_resize(self->egl_window_, width, height, 0, 0);
                       }
                       nux::GraphicsEngine::GetPtr().UpdateScreenSize(width, height);
                   },
               .closed = [](void *, struct zwlr_layer_surface_v1 *) { exit(0); }};
        zwlr_layer_surface_v1_add_listener(layer_surface_, &layer_surface_listener, this);

        zwlr_layer_surface_v1_set_size(layer_surface_, width_, height_);
        zwlr_layer_surface_v1_set_anchor(
            layer_surface_, ZWLR_LAYER_SURFACE_V1_ANCHOR_LEFT | ZWLR_LAYER_SURFACE_V1_ANCHOR_TOP
                                | ZWLR_LAYER_SURFACE_V1_ANCHOR_BOTTOM);
        wl_surface_commit(surface_);
        wl_display_roundtrip(display_);

        return true;
    }

    bool InitEGL()
    {
        egl_display_ = eglGetDisplay((EGLNativeDisplayType)display_);
        if (egl_display_ == EGL_NO_DISPLAY)
            return false;

        if (!eglInitialize(egl_display_, NULL, NULL))
            return false;

        EGLint attributes[] = {EGL_RENDERABLE_TYPE,
                               EGL_OPENGL_ES2_BIT,
                               EGL_SURFACE_TYPE,
                               EGL_WINDOW_BIT,
                               EGL_BLUE_SIZE,
                               8,
                               EGL_GREEN_SIZE,
                               8,
                               EGL_RED_SIZE,
                               8,
                               EGL_NONE};
        EGLint num_config;
        eglChooseConfig(egl_display_, attributes, &egl_config_, 1, &num_config);

        eglBindAPI(EGL_OPENGL_ES_API);
        EGLint context_attribs[] = {EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE};
        egl_context_
            = eglCreateContext(egl_display_, egl_config_, EGL_NO_CONTEXT, context_attribs);

        egl_window_  = wl_egl_window_create(surface_, width_, height_);
        egl_surface_ = eglCreateWindowSurface(egl_display_, egl_config_,
                                              (EGLNativeWindowType)egl_window_, NULL);
        eglMakeCurrent(egl_display_, egl_surface_, egl_surface_, egl_context_);

        return true;
    }

    void InitNux()
    {
        nux::GraphicsEngine &engine = nux::GraphicsEngine::GetPtr();
        engine.Initialize(egl_display_, egl_context_, width_, height_);
        std::cout << "[Unity-Shell] Nux GraphicsEngine inicializado" << std::endl;
    }

    void Render()
    {
        if (!configured_)
            return;

        nux::GraphicsEngine &engine = nux::GraphicsEngine::GetPtr();

        // Simulação do render loop do Nux
        // engine.ComputeLayoutNow(root_view_);
        engine.RenderCompositor(launcher_view); // nullptr por agora (root_view)

        eglSwapBuffers(egl_display_, egl_surface_);
    }
};

int main()
{
    UnityShell shell;
    if (shell.Initialize()) {
        std::cout << "🚀 Unity Shell iniciado com sucesso!" << std::endl;
        shell.Run();
    }
    return 0;
}