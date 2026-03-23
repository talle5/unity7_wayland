#pragma once

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <wayland-client.h>
#include <wayland-egl.h>

#include <iostream>
#include <array>

namespace nux
{
    class GraphicsEngine
    {
    private:
        EGLDisplay egl_display = EGL_NO_DISPLAY;
        EGLContext egl_context = EGL_NO_CONTEXT;
        EGLSurface egl_surface = EGL_NO_SURFACE;
        EGLConfig egl_config = nullptr;
        wl_egl_window* egl_window = nullptr;

        int width = 0;
        int height = 0;

        GraphicsEngine() = default;

    public:
        // Singleton
        GraphicsEngine(const GraphicsEngine&) = delete;
        GraphicsEngine& operator=(const GraphicsEngine&) = delete;

        static GraphicsEngine& GetInstance()
        {
            static GraphicsEngine instance;
            return instance;
        }

        ~GraphicsEngine()
        {
            Shutdown();
        }

        // --- GETTERS ---
        [[nodiscard]] int GetWidth() const { return width; }
        [[nodiscard]] int GetHeight() const { return height; }

        // --- INICIALIZAÇÃO ---
        bool Initialize(wl_display* display, wl_surface* surface, int w, int h)
        {
            width = w;
            height = h;

            if (!InitDisplay(display)) return false;
            if (!ChooseConfig()) return false;
            if (!CreateContext()) return false;
            if (!CreateSurface(surface)) return false;

            if (!eglMakeCurrent(egl_display, egl_surface, egl_surface, egl_context))
            {
                std::cerr << "EGL: falha eglMakeCurrent\n";
                return false;
            }

            // Define a lente inicial
            glViewport(0, 0, width, height);
            return true;
        }

        // --- CICLO DE VIDA ---
        void ResizeWindow(int w, int h)
        {
            width = w;
            height = h;

            if (!egl_window) return;

            // Avisa o Wayland e o EGL do novo tamanho
            wl_egl_window_resize(egl_window, width, height, 0, 0);

            // Avisa o OpenGL do novo tamanho
            glViewport(0, 0, width, height);
        }

        void BeginFrame() const
        {
            // Garante que este contexto é o atual antes de desenhar
            eglMakeCurrent(egl_display, egl_surface, egl_surface, egl_context);
        }

        void ClearScreen(float r, float g, float b, float a = 1.0f) const
        {
            // Utilitário de hardware para limpar os buffers
            glClearColor(r, g, b, a);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        }

        void EndFrame()
        {
            // Envia o quadro desenhado para o monitor
            eglSwapBuffers(egl_display, egl_surface);
        }

        void Shutdown()
        {
            if (egl_display == EGL_NO_DISPLAY) return;

            eglMakeCurrent(egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);

            if (egl_surface != EGL_NO_SURFACE)
            {
                eglDestroySurface(egl_display, egl_surface);
                egl_surface = EGL_NO_SURFACE;
            }
            if (egl_context != EGL_NO_CONTEXT)
            {
                eglDestroyContext(egl_display, egl_context);
                egl_context = EGL_NO_CONTEXT;
            }
            if (egl_window)
            {
                wl_egl_window_destroy(egl_window);
                egl_window = nullptr;
            }

            eglTerminate(egl_display);
            egl_display = EGL_NO_DISPLAY;
        }

    private:
        bool InitDisplay(wl_display* display)
        {
            egl_display = eglGetDisplay(display);

            if (egl_display == EGL_NO_DISPLAY)
            {
                std::cerr << "EGL: falha eglGetDisplay\n";
                return false;
            }

            EGLint major, minor;

            if (!eglInitialize(egl_display, &major, &minor))
            {
                std::cerr << "EGL: falha eglInitialize\n";
                return false;
            }

            return true;
        }

        bool ChooseConfig()
        {
            const EGLint attribs[] =
            {
                EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
                EGL_RED_SIZE, 8,
                EGL_GREEN_SIZE, 8,
                EGL_BLUE_SIZE, 8,
                EGL_ALPHA_SIZE, 8,
                EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
                EGL_NONE
            };

            EGLint num_configs = 0;

            if (!eglChooseConfig(egl_display, attribs, &egl_config, 1, &num_configs) || num_configs == 0)
            {
                std::cerr << "EGL: falha eglChooseConfig\n";
                return false;
            }

            return true;
        }

        bool CreateContext()
        {
            const EGLint context_attribs[] =
            {
                EGL_CONTEXT_CLIENT_VERSION, 3,
                EGL_NONE
            };

            egl_context = eglCreateContext(
                egl_display,
                egl_config,
                EGL_NO_CONTEXT,
                context_attribs
            );

            if (egl_context == EGL_NO_CONTEXT)
            {
                std::cerr << "EGL: falha eglCreateContext\n";
                return false;
            }

            return true;
        }

        bool CreateSurface(wl_surface* surface)
        {
            egl_window = wl_egl_window_create(surface, width, height);

            if (!egl_window)
            {
                std::cerr << "Wayland: falha wl_egl_window_create\n";
                return false;
            }

            egl_surface = eglCreateWindowSurface(
                egl_display,
                egl_config,
                reinterpret_cast<EGLNativeWindowType>(egl_window),
                nullptr
            );

            if (egl_surface == EGL_NO_SURFACE)
            {
                std::cerr << "EGL: falha eglCreateWindowSurface\n";
                return false;
            }

            return true;
        }
    };
}