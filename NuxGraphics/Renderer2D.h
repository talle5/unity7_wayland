#ifndef UNITY_SHELL_WAYLAND_RENDER2D_H
#define UNITY_SHELL_WAYLAND_RENDER2D_H

#include <array>
#include <GLES3/gl3.h>
#include <cmath>
#include "shader.h"

class Renderer2D
{
private:
    Shader m_texShader;
    Shader m_rectShader;
    Shader m_squircleShader; // O nosso novo Ícone Matemático!

    GLuint m_vao = 0;
    GLuint m_vbo = 0;

public:
    std::array<float, 16> ortomatrix;

    // CONSTRUTOR C++: Apenas matemática, nada de OpenGL aqui!
    Renderer2D(float w, float h) : ortomatrix(GetOrthoMatrix(w, h)) {}

    // INICIALIZADOR OPENGL: Chamar apenas DEPOIS do EGL estar ativo!
    void InitializeGL()
    {
        float quad[] = { 0,0,0,1,  0,1,0,0,  1,0,1,1,  1,1,1,0 };

        glGenVertexArrays(1, &m_vao);
        glGenBuffers(1, &m_vbo);

        glBindVertexArray(m_vao);
        glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(quad), quad, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)nullptr);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
        glEnableVertexAttribArray(1);

        InitShaders();
    }

    void Resize(float w, float h) { ortomatrix = GetOrthoMatrix(w, h); }

private:
    void InitShaders()
    {
        // O caminho absoluto para a nossa nova pasta de shaders
        std::string base_path = "/home/talles/Documentos/code/c++/unity/resources/shaders/";

        // O Motor fica limpo, elegante e focado apenas na arquitetura!
        m_texShader.LoadFromFile(base_path + "basic.vert", base_path + "texture.frag");
        m_rectShader.LoadFromFile(base_path + "basic.vert", base_path + "rect.frag");
        m_squircleShader.LoadFromFile(base_path + "basic.vert", base_path + "squircle.frag");
    }
public:
    static constexpr std::array<float, 16> GetOrthoMatrix(float width, float height)
    {
        float L = 0.0f, R = width, T = 0.0f, B = height;
        std::array<float, 16> m{};
        m[0] = 2.0f / (R - L);   m[1] = 0; m[2] = 0; m[3] = 0;
        m[4] = 0; m[5] = -2.0f / (B - T); m[6] = 0; m[7] = 0;
        m[8] = 0; m[9] = 0;      m[10] = -0.001f; m[11] = 0;
        m[12] = -1.0f; m[13] = 1.0f; m[14] = 0; m[15] = 1;
        return m;
    }

    static void MakeModel(float* m, float x, float y, float w, float h, float z = 0.0f, float rotX = 0.0f)
    {
        float cx = cos(rotX), sx = sin(rotX);
        m[0] = w;     m[4] = 0;          m[8]  = 0;     m[12] = x;
        m[1] = 0;     m[5] = h * cx;     m[9]  = 0;     m[13] = y + h - (h * cx);
        m[2] = 0;     m[6] = h * sx;     m[10] = cx;    m[14] = z - (h * sx);
        m[3] = 0;     m[7] = 0;          m[11] = 0;     m[15] = 1;
    }

    void DrawTexture(float x, float y, float w, float h, GLuint texture, float z = 0.0f, float rotX = 0.0f) {
        float model[16]; MakeModel(model, x, y, w, h, z, rotX);
        m_texShader.Use();
        m_texShader.SetMatrix4("pr", ortomatrix.data());
        m_texShader.SetMatrix4("model", model);
        m_texShader.SetInteger("tex", 0);
        glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, texture);
        glBindVertexArray(m_vao); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }

    void DrawRect(float x, float y, float w, float h, float r, float g, float b, float a, float z = 0.0f, float rotX = 0.0f) {
        float model[16]; MakeModel(model, x, y, w, h, z, rotX);
        m_rectShader.Use();
        m_rectShader.SetMatrix4("pr", ortomatrix.data());
        m_rectShader.SetMatrix4("model", model);
        m_rectShader.SetVector4("color", r, g, b, a);
        glBindVertexArray(m_vao); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }

    void DrawSquircle(float x, float y, float w, float h, float r, float g, float b, float a, float z = 0.0f, float rotX = 0.0f) {
        float model[16]; MakeModel(model, x, y, w, h, z, rotX);
        m_squircleShader.Use();
        m_squircleShader.SetMatrix4("pr", ortomatrix.data());
        m_squircleShader.SetMatrix4("model", model);
        m_squircleShader.SetVector4("color", r, g, b, a);
        glBindVertexArray(m_vao); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }
};
#endif