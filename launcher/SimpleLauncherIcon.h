#ifndef SIMPLELAUNCHERICON_H
#define SIMPLELAUNCHERICON_H

#include "../NuxGraphics/GraphicsEngine.h"
#include "LauncherIcon.h"
#include <GLES3/gl3.h>
#include <string>

namespace unity::launcher
{

class SimpleLauncherIcon : public LauncherIcon
{
public:
    inline static GLuint squircle_shader_id_{0};
    inline static GLuint vbo_{0};
    inline static GLuint vao_{0};
    float hover_progress_;

    GLuint my_texture_id_{0};
    std::string icon_path;

    SimpleLauncherIcon(IconType type) : LauncherIcon(type) {}

    void InitShaderIfNeeded(nux::GraphicsEngine &engine)
    {
        if (squircle_shader_id_ != 0) return;

       const char *vs =
            "#version 300 es\n"
            "layout(location = 0) in vec2 aPos;\n"
            "layout(location = 1) in vec2 aTexCoord;\n"
            "out vec2 vTexCoord;\n"
            "out vec2 vPos;\n"
            "uniform mat4 projection;\n"
            "uniform vec2 offset;\n"
            "uniform vec2 size;\n"
            "uniform float hover;\n" // <-- Recebemos o valor do C++
            "void main() {\n"
            "    vec2 center = size * 0.5;\n"
            "    // Aumenta o tamanho até 15% baseado no hover\n"
            "    float scale = 1.0 + (hover * 0.15);\n"
            "    // Move para o centro, escala, e volta para a posição\n"
            "    vec2 scaledPos = (aPos * size - center) * scale + center;\n"
            "    gl_Position = projection * vec4(scaledPos + offset, 0.0, 1.0);\n"
            "    vTexCoord = aTexCoord;\n"
            "    vPos = aPos * size;\n"
            "}\n";

        const char *fs =
            "#version 300 es\n"
            "precision mediump float;\n"
            "in vec2 vTexCoord;\n"
            "in vec2 vPos;\n"
            "out vec4 FragColor;\n"
            "uniform vec2 size;\n"
            "uniform float radius;\n"
            "uniform vec4 baseColor;\n"
            "uniform sampler2D iconTexture;\n"
            "uniform int drawIcon;\n"
            "uniform float hover;\n" // <-- Recebemos o valor do C++
            "float sdRoundedBox(vec2 p, vec2 b, float r) {\n"
            "    vec2 q = abs(p) - b + r;\n"
            "    return min(max(q.x, q.y), 0.0) + length(max(q, 0.0)) - r;\n"
            "}\n"
            "void main() {\n"
            "    if (drawIcon == 1) {\n"
            "        FragColor = texture(iconTexture, vTexCoord);\n"
            "    } else {\n"
            "        vec2 center = size * 0.5;\n"
            "        float dist = sdRoundedBox(vPos - center, center, radius);\n"
            "        float alpha = 1.0 - smoothstep(-1.0, 1.5, dist);\n"
            "        // Adiciona até 30% de luz branca pura ao RGB original\n"
            "        vec3 finalColor = baseColor.rgb + vec3(hover * 0.3);\n"
            "        FragColor = vec4(finalColor, baseColor.a * alpha);\n"
            "    }\n"
            "}\n";

        squircle_shader_id_ = engine.CompileShader(vs, fs);
        glGenVertexArrays(1, &vao_);
        glBindVertexArray(vao_);
        glGenBuffers(1, &vbo_);
        glBindBuffer(GL_ARRAY_BUFFER, vbo_);
        float vertices[] = {0, 0, 0, 0, 1, 0, 1, 0, 0, 1, 0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 0, 1, 0, 1};
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 16, (void *)0);
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 16, (void *)8);
        glBindVertexArray(0);
    }

    void DrawContentWithGeo(nux::GraphicsEngine &engine, bool force, const nux::Geometry &geo)
    {
        InitShaderIfNeeded(engine);
        if (my_texture_id_ == 0 && !icon_path.empty()) my_texture_id_ = LoadTexture(icon_path);
        if (geo.width <= 0 || geo.height <= 0) return;

        glUseProgram(squircle_shader_id_);
        glBindVertexArray(vao_); // Liga o VAO do ícone

        float ortho[16];
        engine.GetOrthoMatrix(ortho);
        glUniformMatrix4fv(glGetUniformLocation(squircle_shader_id_, "projection"), 1, GL_FALSE, ortho);
        glUniform2f(glGetUniformLocation(squircle_shader_id_, "offset"), (float)geo.x, (float)geo.y);
        glUniform2f(glGetUniformLocation(squircle_shader_id_, "size"), (float)geo.width, (float)geo.height);

        // 1. Fundo
        glUniform1i(glGetUniformLocation(squircle_shader_id_, "drawIcon"), 0);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        glUniform2f(glGetUniformLocation(squircle_shader_id_, "size"), (float)geo.width, (float)geo.height);

        // --- A MAGIA DO HOVER ---
        glUniform1f(glGetUniformLocation(squircle_shader_id_, "hover"), hover_progress_);

        // 2. Ícone
        if (my_texture_id_ != 0) {
            glUniform1i(glGetUniformLocation(squircle_shader_id_, "drawIcon"), 1);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, my_texture_id_);
            glUniform1i(glGetUniformLocation(squircle_shader_id_, "iconTexture"), 0);
            glDrawArrays(GL_TRIANGLES, 0, 6);
            glBindTexture(GL_TEXTURE_2D, 0);
        }

        glBindVertexArray(0); // <--- Desvincula para não poluir o GraphicsEngine
        glUseProgram(0);
    }

private:
    GLuint LoadTexture(const std::string &path)
    {
        int w, h, ch;
        unsigned char *data = stbi_load(path.c_str(), &w, &h, &ch, 4);
        if (!data) return 0;
        GLuint tex;
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        stbi_image_free(data);
        return tex;
    }
};

} // namespace unity::launcher

#endif