#pragma once

#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <iostream>
#include <string>
#include "stb_image.h"

namespace nux
{
    class GraphicsEngine
    {
    private:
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

        void Initialize(EGLDisplay display, EGLContext context, int width, int height)
        {
            m_egl_display = display;
            m_egl_context = context;
            m_screen_width = width;
            m_screen_height = height;

            // Configura o Viewport inicial
            SetViewport(width, height);

            // Aqui você pode inicializar shaders, carregar texturas do Launcher, etc.
        }

        void UpdateScreenSize(int width, int height)
        {
            m_screen_width = width;
            m_screen_height = height;
            SetViewport(width, height);
        }

        void SetViewport(int w, int h)
        {
            glViewport(0, 0, w, h);
        }

        void BeginFrame()
        {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        }

        void EndFrame()
        {
            // No Wayland, geralmente o EGL faz o swap buffers,
            // mas o Nux pode precisar de limpar estados do OpenGL aqui.
            glDisable(GL_BLEND);
        }

        void DrawTexture(GLuint texture_id, int x, int y, int w, int h)
        {
            if (texture_id == 0) return;

            // Em OpenGL ES 2.0 puro precisamos de compilar shaders.
            // Para mantermos o código simples agora e fazermos a janela aparecer,
            // vamos inicializar um shader super rápido aqui se ele não existir.
            static GLuint shader_program = 0;
            if (shader_program == 0)
            {
                shader_program = CreateBasicShader();
            }

            glUseProgram(shader_program);

            // 1. Configurar a matriz de projeção ortográfica (2D)
            float left = 0.0f, right = m_screen_width;
            float bottom = m_screen_height, top = 0.0f; // Y invertido, 0 no topo (estilo UI)
            float near_z = -1.0f, far_z = 1.0f;
            float ortho[16] = {
                2.0f / (right - left), 0, 0, 0,
                0, 2.0f / (top - bottom), 0, 0,
                0, 0, -2.0f / (far_z - near_z), 0,
                -(right + left) / (right - left), -(top + bottom) / (top - bottom),
                -(far_z + near_z) / (far_z - near_z), 1.0f
            };

            GLint proj_loc = glGetUniformLocation(shader_program, "u_projection");
            glUniformMatrix4fv(proj_loc, 1, GL_FALSE, ortho);

            // 2. Configurar os vértices (um quadrado)
            float vertices[] = {
                (float)x, (float)y, 0.0f, 0.0f, // Canto sup esquerdo
                (float)x, (float)(y + h), 0.0f, 1.0f, // Canto inf esquerdo
                (float)(x + w), (float)y, 1.0f, 0.0f, // Canto sup direito
                (float)(x + w), (float)(y + h), 1.0f, 1.0f // Canto inf direito
            };

            GLint pos_attr = glGetAttribLocation(shader_program, "a_position");
            GLint tex_attr = glGetAttribLocation(shader_program, "a_texcoord");

            glEnableVertexAttribArray(pos_attr);
            glEnableVertexAttribArray(tex_attr);

            glVertexAttribPointer(pos_attr, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), vertices);
            glVertexAttribPointer(tex_attr, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), vertices + 2);

            // 3. Desenhar
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, texture_id);
            glUniform1i(glGetUniformLocation(shader_program, "u_texture"), 0);

            glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

            glDisableVertexAttribArray(pos_attr);
            glDisableVertexAttribArray(tex_attr);
        }

        // Função auxiliar para compilar o shader necessário no Wayland/GLES2
        static GLuint CreateBasicShader()
        {
            const char* vs_source =
                "attribute vec2 a_position;\n"
                "attribute vec2 a_texcoord;\n"
                "uniform mat4 u_projection;\n"
                "varying vec2 v_texcoord;\n"
                "void main() {\n"
                "  gl_Position = u_projection * vec4(a_position, 0.0, 1.0);\n"
                "  v_texcoord = a_texcoord;\n"
                "}\n";

            const char* fs_source =
                "precision mediump float;\n"
                "varying vec2 v_texcoord;\n"
                "uniform sampler2D u_texture;\n"
                "void main() {\n"
                "  gl_FragColor = texture2D(u_texture, v_texcoord);\n"
                "}\n";

            GLuint vs = glCreateShader(GL_VERTEX_SHADER);
            glShaderSource(vs, 1, &vs_source, NULL);
            glCompileShader(vs);

            GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
            glShaderSource(fs, 1, &fs_source, NULL);
            glCompileShader(fs);

            GLuint program = glCreateProgram();
            glAttachShader(program, vs);
            glAttachShader(program, fs);
            glLinkProgram(program);

            glDeleteShader(vs);
            glDeleteShader(fs);
            return program;
        }

        // No mundo Wayland/ARM/Mobile, GLES2 ou 3 é o padrão
        bool IsGLES2() const { return true; }
        bool SupportNPOT() const { return true; } // Non-Power of Two textures
        bool SupportShaders() const { return true; }
    };
}
