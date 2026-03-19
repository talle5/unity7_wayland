#ifndef SIMPLELAUNCHERICON_H
#define SIMPLELAUNCHERICON_H

#include "../NuxGraphics/Renderer2D.h" // Modificado!
#include "LauncherIcon.h"
#include <GLES3/gl3.h>
#include <string>
#include "../launcher_bfb_png.h"
#include "NuxGraphics/stb_image.h"
#include "../NuxGraphics/TextureManager.h"

namespace unity::launcher
{
class SimpleLauncherIcon : public LauncherIcon
{
public:
    float hover_progress_;
    std::string icon_path;
    nux::Geometry geo;

    // As Camadas do "Sanduíche" do Unity
    GLuint tex_shadow_{0};
    GLuint tex_bg_{0};
    GLuint tex_edge_{0};
    GLuint tex_logo_{0};
    GLuint tex_shine_{0};

    SimpleLauncherIcon(IconType type, const nux::Geometry g) : LauncherIcon(type), hover_progress_(0), geo(g) {
        if (tex_bg_ == 0) {
            std::cout << ">>> A montar o Sanduíche Visual do Ícone..." << std::endl;
            tex_shadow_ = LoadTextureFromFile("resources/squircle_shadow_62.png");
            tex_bg_     = LoadTextureFromFile("resources/squircle_base_54.png");
            tex_edge_   = LoadTextureFromFile("resources/squircle_edge_54.png");
            tex_shine_  = LoadTextureFromFile("resources/squircle_shine_54.png");
            tex_logo_   = LoadTextureFromFile("resources/launcher_bfb.png");
        }
    }

    // Agora pede um Renderer2D em vez do Motor Inteiro!
    void DrawContent(Renderer2D &renderer)
    {
        if (tex_shadow_ != 0) {
            renderer.DrawTexture(geo.x - 4, geo.y - 2, geo.width + 8, geo.height + 8, tex_shadow_);
        }
        if (tex_bg_ != 0) {
            renderer.DrawTexture(geo.x, geo.y, geo.width, geo.height, tex_bg_);
        }
        if (tex_edge_ != 0) {
            renderer.DrawTexture(geo.x, geo.y, geo.width, geo.height, tex_edge_);
        }
        if (tex_logo_ != 0) {
            int padding = 6;
            renderer.DrawTexture(geo.x + padding, geo.y + padding,
                                 geo.width - (padding * 2), geo.height - (padding * 2), tex_logo_);
        }
        if (tex_shine_ != 0) {
            renderer.DrawTexture(geo.x, geo.y, geo.width, geo.height, tex_shine_);
        }
    }

    static GLuint LoadTextureFromFile(const std::string& path) {
        int w, h, ch;
        auto full_path = "/home/talles/Documentos/code/c++/unity/" + path;
        unsigned char* data = stbi_load(full_path.c_str(), &w, &h, &ch, 4);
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