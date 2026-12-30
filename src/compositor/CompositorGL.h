#pragma once

#include <GLES2/gl2.h>

#include <iostream>
#include <string>

namespace unity::compositor::gl_util {

inline GLuint CompileShader(GLenum type, char const* src, char const* label) {
    GLuint const shader = glCreateShader(type);
    if (!shader) {
        return 0;
    }

    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint ok = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        GLint log_len = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &log_len);
        std::string log(static_cast<std::size_t>(log_len > 0 ? log_len : 1), '\0');
        glGetShaderInfoLog(shader, log_len, nullptr, log.data());
        std::cerr << "[Unity-Blur] Shader compile error (" << label << "): " << log << std::endl;
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

inline GLuint LinkProgram(char const* vs_src, char const* fs_src, char const* label) {
    GLuint const vs = CompileShader(GL_VERTEX_SHADER, vs_src, label);
    GLuint const fs = CompileShader(GL_FRAGMENT_SHADER, fs_src, label);
    if (!vs || !fs) {
        if (vs)
            glDeleteShader(vs);
        if (fs)
            glDeleteShader(fs);
        return 0;
    }

    GLuint const prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    glBindAttribLocation(prog, 0, "a_pos");
    glLinkProgram(prog);

    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint linked = 0;
    glGetProgramiv(prog, GL_LINK_STATUS, &linked);
    if (!linked) {
        GLint log_len = 0;
        glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &log_len);
        std::string log(static_cast<std::size_t>(log_len > 0 ? log_len : 1), '\0');
        glGetProgramInfoLog(prog, log_len, nullptr, log.data());
        std::cerr << "[Unity-Blur] Program link error (" << label << "): " << log << std::endl;
        glDeleteProgram(prog);
        return 0;
    }

    return prog;
}

inline GLuint CreateLinearTexture(int w, int h) {
    GLuint tex = 0;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_Color, w, h, 0, GL_Color, GL_UNSIGNED_BYTE, nullptr);
    return tex;
}

}  // namespace unity::compositor::gl_util
