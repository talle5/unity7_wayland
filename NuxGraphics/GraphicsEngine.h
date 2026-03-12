#pragma once

#include "../NuxCore/Math/Point.h"

// 1. Saem as bibliotecas legadas, entram as do ecossistema Wayland/Mobile
#include <EGL/egl.h>
#include <GLES3/gl3.h> // Ou GLES2, dependendo de como os shaders do Nux estão escritos

#include <list>

namespace nux
{
    class Area;
    class InputArea;
    class InputAreaProximity;
    class BaseWindow;

    class GraphicsEngine
    {
    private:
        Point2D<float> m_mouse_position;

        // Dados do Motor Gráfico (Entregues pelo MirAL)
        EGLDisplay m_egl_display = EGL_NO_DISPLAY;
        EGLContext m_egl_context = EGL_NO_CONTEXT;
        int m_screen_width = 0;
        int m_screen_height = 0;

        GraphicsEngine() = default;
        ~GraphicsEngine() = default;

    public:
        GraphicsEngine(const GraphicsEngine&) = delete;
        GraphicsEngine& operator=(const GraphicsEngine&) = delete;

        static GraphicsEngine& GetPtr()
        {
            static GraphicsEngine instance;
            return instance;
        }

        // ==========================================================
        // 1. INICIALIZAÇÃO VIA MIR
        // ==========================================================

        // O Mir vai chamar isto assim que a placa de vídeo estiver pronta
        void Initialize(EGLDisplay display, EGLContext context, int width, int height)
        {
            m_egl_display = display;
            m_egl_context = context;
            m_screen_width = width;
            m_screen_height = height;

            // Configura o Viewport inicial
            SetViewport(0, 0, width, height);

            // Aqui você pode inicializar shaders, carregar texturas do Launcher, etc.
        }

        void UpdateScreenSize(int width, int height)
        {
            m_screen_width = width;
            m_screen_height = height;
            SetViewport(0, 0, width, height);
        }

        // ==========================================================
        // 2. INPUT (ALIMENTADO PELO MIR)
        // ==========================================================

        Point2D<float> GetMousePosition() const { return m_mouse_position; }

        // O Mir vai intercetar o rato do Wayland e mandar para aqui
        void UpdateMousePosition(float x, float y)
        {
            m_mouse_position.x = x;
            m_mouse_position.y = y;
        }

        InputArea* keyboard_focus_ = nullptr;
        InputArea* mouse_focus_ = nullptr;
        std::list<InputArea*> keyboard_grab_stack_;
        std::list<InputAreaProximity*> area_proximities_;

        // ==========================================================
        // 3. O CORAÇÃO DA RENDERIZAÇÃO
        // ==========================================================

        void ComputeLayoutNow(Area* area)
        {
            if (area) {
                // Atualiza a matemática do acordeão do Launcher, posições do Dash, etc.
            }
        }

        void RenderCompositor(Area* root_view)
        {
            if (!root_view || m_egl_display == EGL_NO_DISPLAY)
                return;

            BeginFrame();

            // Aqui o Nux vai percorrer a árvore de widgets (Area)
            // e disparar os comandos glDrawArrays, etc.
            // root_view->ProcessDraw();

            EndFrame();
        }

        void SetViewport(int x, int y, int w, int h)
        {
            glViewport(x, y, w, h);
        }

        void BeginFrame()
        {
            // Limpa o ecrã para transparente (já que vamos desenhar por cima das janelas)
            glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            // Ativa blend para sombras e transparências do Unity
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        }

        void EndFrame()
        {
            // No Wayland, geralmente o EGL faz o swap buffers,
            // mas o Nux pode precisar de limpar estados do OpenGL aqui.
            glDisable(GL_BLEND);
        }

        // ==========================================================
        // 4. CAPACIDADES DA GPU
        // ==========================================================

        // No mundo Wayland/ARM/Mobile, GLES2 ou 3 é o padrão
        bool IsGLES2() const { return true; }
        bool SupportNPOT() const { return true; } // Non-Power of Two textures
        bool SupportShaders() const { return true; }
    };
}