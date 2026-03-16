#pragma once

#include <GLES3/gl3.h>
#include <iostream>
class ShaderLoader
{
private:
    int m_width = 0;
    int m_height = 0;
    GLuint m_vao = 0;

public:
    void Init(int width, int height)
    {
        m_width = width;
        m_height = height;
        if (m_vao == 0) {
            glGenVertexArrays(1, &m_vao);
        }
    }

    void Resize(int width, int height)
    {
        m_width = width;
        m_height = height;
    }

    void GetOrthoMatrix(float *m)
    {
        float left = 0, right = (float)m_width, bottom = (float)m_height, top = 0;
        for (int i = 0; i < 16; i++)
            m[i] = 0;
        m[0]  = 2.0f / (right - left);
        m[5]  = 2.0f / (top - bottom);
        m[10] = -1.0f;
        m[12] = -(right + left) / (right - left);
        m[13] = -(top + bottom) / (top - bottom);
        m[15] = 1.0f;
    }

    void DrawRect(int x, int y, int w, int h, float r, float g, float b, float a)
    {
        static GLuint shader = 0, vbo = 0;
        if (shader == 0) {
            const char *vs = "#version 300 es\nlayout(location=0) in vec2 p; uniform mat4 pr; "
                             "void main(){gl_Position=pr*vec4(p,0,1);}";
            const char *fs = "#version 300 es\nprecision mediump float; uniform vec4 c; out vec4 "
                             "f; void main(){f=c;}";
            shader = CompileShader(vs, fs);
            glGenBuffers(1, &vbo);
        }
        float v[] = {(float)x,       (float)y, (float)x,       (float)(y + h),
                     (float)(x + w), (float)y, (float)(x + w), (float)(y + h)};

        if (m_vao == 0) {
            glGenVertexArrays(1, &m_vao);
        }
        glBindVertexArray(m_vao); // Garante VAO do engine
        glUseProgram(shader);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_DYNAMIC_DRAW);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
        glEnableVertexAttribArray(0);

        float pr[16];
        GetOrthoMatrix(pr);
        glUniformMatrix4fv(glGetUniformLocation(shader, "pr"), 1, 0, pr);
        glUniform4f(glGetUniformLocation(shader, "c"), r, g, b, a);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }

    void DrawTexture(int x, int y, int w, int h, GLuint texture)
    {
        static GLuint shader = 0, vbo = 0;
        if (shader == 0) {
            const char *vs = "#version 300 es\n"
                             "layout(location=0) in vec2 p;\n"
                             "layout(location=1) in vec2 uv;\n"
                             "out vec2 f_uv;\n"
                             "uniform mat4 pr;\n"
                             "void main(){ gl_Position=pr*vec4(p,0.0,1.0); f_uv=uv; }";
            const char *fs = "#version 300 es\n"
                             "precision mediump float;\n"
                             "in vec2 f_uv;\n"
                             "uniform sampler2D tex;\n"
                             "out vec4 f;\n"
                             "void main(){ f=texture(tex, f_uv); }";
            shader = CompileShader(vs, fs);
            glGenBuffers(1, &vbo);
        }

        // Interleaved setup: p_x, p_y, uv_x, uv_y
        float v[] = {
            (float)x,       (float)y,       0.0f, 0.0f,
            (float)x,       (float)(y + h), 0.0f, 1.0f,
            (float)(x + w), (float)y,       1.0f, 0.0f,
            (float)(x + w), (float)(y + h), 1.0f, 1.0f
        };

        if (m_vao == 0) {
            glGenVertexArrays(1, &m_vao);
        }
        glBindVertexArray(m_vao);
        glUseProgram(shader);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_DYNAMIC_DRAW);

        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
        glEnableVertexAttribArray(1);

        float pr[16];
        GetOrthoMatrix(pr);
        glUniformMatrix4fv(glGetUniformLocation(shader, "pr"), 1, 0, pr);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);
        glUniform1i(glGetUniformLocation(shader, "tex"), 0);

        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

        // Cleanup
        glDisableVertexAttribArray(0);
        glDisableVertexAttribArray(1);
    }

    GLuint CompileShader(const char *vs_s, const char *fs_s)
    {
        auto comp = [](GLenum t, const char *s) {
            GLuint sh = glCreateShader(t);
            glShaderSource(sh, 1, &s, 0);
            glCompileShader(sh);
            GLint ok;
            glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
            if (!ok) {
                char log[512];
                glGetShaderInfoLog(sh, 512, 0, log);
                std::cerr << "Shader Erro: " << log << std::endl;
            }
            return sh;
        };
        GLuint vs = comp(GL_VERTEX_SHADER, vs_s), fs = comp(GL_FRAGMENT_SHADER, fs_s);
        GLuint p = glCreateProgram();
        glAttachShader(p, vs);
        glAttachShader(p, fs);
        glLinkProgram(p);
        return p;
    }
};