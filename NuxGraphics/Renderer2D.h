#ifndef UNITY_SHELL_WAYLAND_RENDER2D_H
#define UNITY_SHELL_WAYLAND_RENDER2D_H

#include <array>
#include <GLES3/gl3.h>
#include "shader.h"

class Renderer2D
{
public:
    std::array<float, 16> ortomatrix;
    GLuint m_vao = 0; // Faltava declarar o VAO!

    Renderer2D(float w, float h) : ortomatrix(GetOrthoMatrix(w, h))
    {
        glGenVertexArrays(1, &m_vao);
    }

    // A JANELA CRESCEU? Recalculamos a lente!
    void Resize(float w, float h)
    {
        ortomatrix = GetOrthoMatrix(w, h);
    }

    static constexpr std::array<float, 16> GetOrthoMatrix(float width, float height)
    {
        float L = 0.0f, R = width, T = 0.0f, B = height;
        std::array<float, 16> m{};
        m[0] = 2.0f / (R - L);
        m[1] = 0;
        m[2] = 0;
        m[3] = 0;
        m[4] = 0;
        m[5] = -2.0f / (B - T);
        m[6] = 0;
        m[7] = 0;
        m[8] = 0;
        m[9] = 0;
        m[10] = -1;
        m[11] = 0;
        m[12] = -1.0f;
        m[13] = 1.0f;
        m[14] = 0;
        m[15] = 1;
        return m;
    }

    static void MakeModel(float* m, float x, float y, float w, float h)
    {
        m[0] = w;
        m[4] = 0;
        m[8] = 0;
        m[12] = x;
        m[1] = 0;
        m[5] = h;
        m[9] = 0;
        m[13] = y;
        m[2] = 0;
        m[6] = 0;
        m[10] = 1;
        m[14] = 0;
        m[3] = 0;
        m[7] = 0;
        m[11] = 0;
        m[15] = 1;
    }

    void DrawRect(float x, float y, float w, float h, float r, float g, float b, float a)
    {
        static Shader rectShader;
        static GLuint vbo = 0;

        if (rectShader.ID == 0)
        {
            const char* vs = R"(#version 300 es
                layout(location=0) in vec2 p;
                uniform mat4 pr;
                uniform mat4 model;
                void main() {
                    gl_Position = pr * model * vec4(p, 0.0, 1.0);
                })";

            const char* fs = R"(#version 300 es
                precision mediump float;
                uniform vec4 color;
                out vec4 f;
                void main() { f = color; })";

            rectShader.Compile(vs, fs);
            glGenBuffers(1, &vbo);
        }

        float quad[] = {0, 0, 0, 1, 1, 0, 1, 1};
        float model[16];
        MakeModel(model, x, y, w, h);

        glBindVertexArray(m_vao);
        rectShader.Use();

        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_DYNAMIC_DRAW);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        rectShader.SetMatrix4("pr", ortomatrix.data());
        rectShader.SetMatrix4("model", model);
        rectShader.SetVector4("color", r, g, b, a);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }

    void DrawTexture(int x, int y, int w, int h, GLuint texture)
    {
        static Shader texShader;
        static GLuint vbo = 0;

        if (texShader.ID == 0)
        {
            const char* vs = R"(#version 300 es
                layout(location=0) in vec2 p;
                layout(location=1) in vec2 uv;
                uniform mat4 pr;
                uniform mat4 model;
                out vec2 f_uv;
                void main() {
                    gl_Position = pr * model * vec4(p, 0.0, 1.0);
                    f_uv = uv;
                })";

            const char* fs = R"(#version 300 es
                precision mediump float;
                in vec2 f_uv;
                uniform sampler2D tex;
                out vec4 f;
                void main() {
                    f = texture(tex, f_uv);
                })";

            texShader.Compile(vs, fs);
            glGenBuffers(1, &vbo);
        }

        float quad[] = {
            0, 0, 0, 1,
            0, 1, 0, 0,
            1, 0, 1, 1,
            1, 1, 1, 0
        };

        float model[16];
        MakeModel(model, x, y, w, h);

        glBindVertexArray(m_vao);
        texShader.Use();

        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_DYNAMIC_DRAW);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), reinterpret_cast<void*>(2 * sizeof(float)));
        glEnableVertexAttribArray(1);

        // Corrigido ortomatrox -> ortomatrix!
        texShader.SetMatrix4("pr", ortomatrix.data());
        texShader.SetMatrix4("model", model);
        texShader.SetInteger("tex", 0);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }
};
#endif //UNITY_SHELL_WAYLAND_RENDER2D_H
