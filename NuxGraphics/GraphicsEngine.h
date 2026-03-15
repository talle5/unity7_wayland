#pragma once

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <wayland-client.h>
#include <wayland-egl.h>
#include <iostream>
#include "stb_image.h"

namespace nux {

class GraphicsEngine {
private:
    EGLDisplay m_egl_display = EGL_NO_DISPLAY;
    EGLContext m_egl_context = EGL_NO_CONTEXT;
    EGLSurface m_egl_surface = EGL_NO_SURFACE;
    EGLConfig  m_egl_config  = nullptr;
    wl_egl_window *m_egl_window = nullptr;

    int m_width = 0;
    int m_height = 0;
    GLuint m_vao = 0;

    GraphicsEngine() = default;

public:
    static GraphicsEngine& GetInstance() {
        static GraphicsEngine instance;
        return instance;
    }

    bool Initialize(struct wl_display* display, struct wl_surface* surface, int width, int height) {
        m_width = width;
        m_height = height;

        m_egl_display = eglGetDisplay(display);
        if (m_egl_display == EGL_NO_DISPLAY) {
            m_egl_display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        }

        EGLint major, minor;
        if (!eglInitialize(m_egl_display, &major, &minor)) return false;

        const EGLint attribs[] = {
            EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
            EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
            EGL_BLUE_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_RED_SIZE, 8, EGL_ALPHA_SIZE, 8,
            EGL_NONE
        };

        EGLint num_configs;
        eglChooseConfig(m_egl_display, attribs, &m_egl_config, 1, &num_configs);
        eglBindAPI(EGL_OPENGL_ES_API);

        const EGLint context_attribs[] = { EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE };
        m_egl_context = eglCreateContext(m_egl_display, m_egl_config, EGL_NO_CONTEXT, context_attribs);

        m_egl_window = wl_egl_window_create(surface, width, height);
        m_egl_surface = eglCreateWindowSurface(m_egl_display, m_egl_config, (EGLNativeWindowType)m_egl_window, nullptr);

        if (!eglMakeCurrent(m_egl_display, m_egl_surface, m_egl_surface, m_egl_context)) return false;

        // Criamos um VAO global para o engine
        glGenVertexArrays(1, &m_vao);
        glBindVertexArray(m_vao);
        
        std::cout << "✅ GraphicsEngine: GLES " << glGetString(GL_VERSION) << " Pronto." << std::endl;
        return true;
    }

    void ResizeWindow(int w, int h) {
        if (m_egl_window && w > 0 && h > 0) {
            // Isto é vital no Wayland para evitar ecrãs em branco!
            wl_egl_window_resize(m_egl_window, w, h, 0, 0);
            glViewport(0, 0, w, h);
            m_width = w;
            m_height = h;
        }
    }

    void Resize(int w, int h) {
        ResizeWindow(w,h);
    }

    void BeginFrame() {
        glBindVertexArray(m_vao); // <--- GARANTIA: Sempre liga o VAO do engine no início
        glViewport(0, 0, m_width, m_height);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_SCISSOR_TEST);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    void EndFrame() {
        eglSwapBuffers(m_egl_display, m_egl_surface);
        glBindVertexArray(0); // Limpa para o próximo
    }

    void GetOrthoMatrix(float *m) {
        float left = 0, right = (float)m_width, bottom = (float)m_height, top = 0;
        for (int i=0; i<16; i++) m[i] = 0;
        m[0] = 2.0f/(right-left);   m[5] = 2.0f/(top-bottom);  m[10] = -1.0f;
        m[12] = -(right+left)/(right-left); m[13] = -(top+bottom)/(top-bottom); m[15] = 1.0f;
    }

    void DrawRect(int x, int y, int w, int h, float r, float g, float b, float a) {
        static GLuint shader = 0, vbo = 0;
        if (shader == 0) {
            const char* vs = "#version 300 es\nlayout(location=0) in vec2 p; uniform mat4 pr; void main(){gl_Position=pr*vec4(p,0,1);}";
            const char* fs = "#version 300 es\nprecision mediump float; uniform vec4 c; out vec4 f; void main(){f=c;}";
            shader = CompileShader(vs, fs);
            glGenBuffers(1, &vbo);
        }
        float v[] = {(float)x, (float)y, (float)x, (float)(y+h), (float)(x+w), (float)y, (float)(x+w), (float)(y+h)};
        
        glBindVertexArray(m_vao); // Garante VAO do engine
        glUseProgram(shader);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_DYNAMIC_DRAW);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
        glEnableVertexAttribArray(0);
        
        float pr[16]; GetOrthoMatrix(pr);
        glUniformMatrix4fv(glGetUniformLocation(shader, "pr"), 1, 0, pr);
        glUniform4f(glGetUniformLocation(shader, "c"), r, g, b, a);
        glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    }

    GLuint CompileShader(const char* vs_s, const char* fs_s) {
        auto comp = [](GLenum t, const char* s) {
            GLuint sh = glCreateShader(t);
            glShaderSource(sh, 1, &s, 0);
            glCompileShader(sh);
            GLint ok; glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
            if (!ok) {
                char log[512]; glGetShaderInfoLog(sh, 512, 0, log);
                std::cerr << "Shader Erro: " << log << std::endl;
            }
            return sh;
        };
        GLuint vs = comp(GL_VERTEX_SHADER, vs_s), fs = comp(GL_FRAGMENT_SHADER, fs_s);
        GLuint p = glCreateProgram();
        glAttachShader(p, vs); glAttachShader(p, fs);
        glLinkProgram(p);
        return p;
    }
};

} // namespace nux
