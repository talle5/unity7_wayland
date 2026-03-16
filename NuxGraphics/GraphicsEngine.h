#pragma once

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <wayland-client.h>
#include <wayland-egl.h>
#include <iostream>
#include "ShaderLoader.h"
namespace nux {

class GraphicsEngine {
private:
    EGLDisplay m_egl_display = EGL_NO_DISPLAY;
    EGLContext m_egl_context = EGL_NO_CONTEXT;
    EGLSurface m_egl_surface = EGL_NO_SURFACE;
    EGLConfig  m_egl_config  = nullptr;
    wl_egl_window *m_egl_window = nullptr;
    GraphicsEngine() = default;

public:
    GraphicsEngine(const GraphicsEngine&) = delete;
    GraphicsEngine& operator=(const GraphicsEngine&) = delete;
    ShaderLoader render;

    static GraphicsEngine& GetInstance() {
        static GraphicsEngine instance;
        return instance;
    }

    bool Initialize(struct wl_display* display, struct wl_surface* surface, int width, int height) {
        m_egl_display = eglGetDisplay(display);
        if (m_egl_display == EGL_NO_DISPLAY) {
            m_egl_display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        }

        EGLint major, minor;
        if (!eglInitialize(m_egl_display, &major, &minor)) return false;

        // Configuração para exigir OpenGL ES 3.0 e canal Alpha (Transparência)
        const EGLint attribs[] = {
            EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
            EGL_RED_SIZE, 8,
            EGL_GREEN_SIZE, 8,
            EGL_BLUE_SIZE, 8,
            EGL_ALPHA_SIZE, 8,
            EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
            EGL_NONE
        };

        EGLint num_configs;
        if (!eglChooseConfig(m_egl_display, attribs, &m_egl_config, 1, &num_configs) || num_configs == 0) {
            std::cerr << "[EGL] Falha ao escolher configuração." << std::endl;
            return false;
        }

        const EGLint context_attribs[] = {
            EGL_CONTEXT_CLIENT_VERSION, 3,
            EGL_NONE
        };

        m_egl_context = eglCreateContext(m_egl_display, m_egl_config, EGL_NO_CONTEXT, context_attribs);
        if (m_egl_context == EGL_NO_CONTEXT) return false;

        // Cria a "Janela" EGL baseada na superfície Wayland usando o tamanho inicial
        m_egl_window = wl_egl_window_create(surface, width, height);
        if (!m_egl_window) return false;

        m_egl_surface = eglCreateWindowSurface(m_egl_display, m_egl_config, (EGLNativeWindowType)m_egl_window, nullptr);
        if (m_egl_surface == EGL_NO_SURFACE) return false;

        if (!eglMakeCurrent(m_egl_display, m_egl_surface, m_egl_surface, m_egl_context)) return false;

        // Configura a área de desenho inicial
        glViewport(0, 0, width, height);

        render.Init(width, height);

        return true;
    }

    // A única vez que o motor precisa saber de tamanhos é quando a janela Wayland muda de tamanho
    void ResizeWindow(int width, int height) {
        if (m_egl_window) {
            wl_egl_window_resize(m_egl_window, width, height, 0, 0);
            glViewport(0, 0, width, height);
            render.Resize(width, height);
        }
    }

    void BeginFrame() {
        // Prepara a tela para o próximo frame
        eglMakeCurrent(m_egl_display, m_egl_surface, m_egl_surface, m_egl_context);
    }

    void EndFrame() {
        // Envia a imagem finalizada para o ecrã do utilizador
        eglSwapBuffers(m_egl_display, m_egl_surface);
    }
    
    // Opcional: Útil para as outras classes saberem a resolução máxima atual do monitor/janela
    void GetSurfaceSize(int& width, int& height) const {
        if (m_egl_window) {
            wl_egl_window_get_attached_size(m_egl_window, &width, &height);
        }
    }
};

} // namespace nux