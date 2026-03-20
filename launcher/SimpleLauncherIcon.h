#ifndef SIMPLELAUNCHERICON_H
#define SIMPLELAUNCHERICON_H

#include "../NuxGraphics/Renderer2D.h" // Modificado!
#include "../NuxGraphics/TextureManager.h"
#include "LauncherIcon.h"
#include "NuxGraphics/stb_image.h"
#include <GLES3/gl3.h>
#include <string>

namespace unity::launcher
{
class SimpleLauncherIcon : public LauncherIcon
{
    public:
    std::string icon_path;
    nux::Rect geo;

    // As Camadas do "Sanduíche" do Unity
    GLuint tex_shadow_{0};
    GLuint tex_bg_{0};
    GLuint tex_edge_{0};
    GLuint tex_logo_{0};
    GLuint tex_shine_{0};

    SimpleLauncherIcon(IconType type, const nux::Rect g) : LauncherIcon(type), geo(g)
    {
        std::cout << ">>> A montar o Sanduíche Visual do Ícone..." << std::endl;
        // tex_shadow_ = LoadTextureFromFile("resources/squircle_shadow_62.png");
        // tex_bg_ = LoadTextureFromFile("resources/squircle_base_54.png");
        // tex_edge_ = LoadTextureFromFile("resources/squircle_edge_54.png");
        tex_shine_ = LoadTextureFromFile("resources/squircle_shine_54.png");
        tex_logo_  = LoadTextureFromFile("resources/launcher_bfb.png");
    }

    float z_     = 0.0f;
    float rot_x_ = 0.0f;

    void DrawContent(Renderer2D &renderer)
    {
        // 1. Fundo do Ícone desenhado puramente com Shaders (Branco com 20% de opacidade)
        renderer.DrawSquircle(geo.x, geo.y, geo.width, geo.height, 1.0f, 1.0f, 1.0f, 0.2f, z_,
                              rot_x_);

        // 2. O Logótipo BFB desenhado por cima
        if (tex_logo_ != 0) {
            int padding = 6;
            renderer.DrawTexture(geo.x + padding, geo.y + padding, geo.width - (padding * 2),
                                 geo.height - (padding * 2), tex_logo_, z_, rot_x_);
        }

        // Pode descartar o tex_bg_, tex_edge_ e tex_shadow_ se quiser simplificar tudo com SDFs!
    }

    static GLuint LoadTextureFromFile(const std::string &path)
    {
        int w, h, ch;
        auto full_path      = "../" + path;
        unsigned char *data = stbi_load(full_path.c_str(), &w, &h, &ch, 4);
        if (!data) {
            std::cout << "⚠️ [AVISO] Imagem não encontrada: " << path << std::endl;
            return 0;
        }

        GLuint tex_id;
        glGenTextures(1, &tex_id);
        glBindTexture(GL_TEXTURE_2D, tex_id);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        stbi_image_free(data);

        return tex_id;
    }
};
} // namespace unity::launcher

#endif
