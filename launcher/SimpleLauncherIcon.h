/*
 * Copyright (C) 2010 Canonical Ltd
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 3 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 * Authored by: Jason Smith <jason.smith@canonical.com>
 */

#ifndef UNITYSHELL_SIMPLELAUNCHERICON_H
#define UNITYSHELL_SIMPLELAUNCHERICON_H

#include "LauncherIcon.h"
#include <string>
#include "../NuxGraphics/stb_image.h"

namespace unity::launcher
{
    class Launcher;

    class SimpleLauncherIcon : public LauncherIcon
    {
    public:
        // Adiciona a variável para guardar a textura:
        GLuint my_texture_id_{0};

        // Provavelmente falta-te uma forma de guardar a posição e tamanho
        // Se não tiveres uma variável de geometria, adiciona isto:
        nux::Geometry geometry_{0, 0, 48, 48};
        // Adiciona o método que falta para o teu código compilar:
        [[nodiscard]] nux::Geometry GetGeometry() const { return geometry_; }

        // (Apenas para garantir que consegues mudar a posição mais tarde)
        void SetGeometry(const nux::Geometry& geo) { geometry_ = geo; }

        SimpleLauncherIcon(IconType type)
            : LauncherIcon(type)
        {
        }

        nux::IOpenGLBaseTexture* GetTextureForSize(int size)
        {
            return nullptr;
        }

        void ReloadIcon()
        {
            // Vazio - O Wayland cuidará do refresh
        }

        GLuint LoadTexture(const std::string& path)
        {
            int width, height, channels;
            // O stb_image já está incluído no topo do ficheiro!
            unsigned char* data = stbi_load(path.c_str(), &width, &height, &channels, 4);
            if (!data)
            {
                std::cerr << "Falha ao carregar textura: " << path << std::endl;
                return 0;
            }

            GLuint texture;
            glGenTextures(1, &texture);
            glBindTexture(GL_TEXTURE_2D, texture);

            // Envia os pixels para a placa gráfica
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);

            // Configura os filtros (para não ficar pixelizado ao redimensionar)
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

            stbi_image_free(data); // Liberta a memória RAM, a imagem já está na VRAM
            return texture;
        }

        void DrawContent(nux::GraphicsEngine& engine, bool force_draw)
        {
            // 1. Onde estou no ecrã? (O Nux já calculou isto no ComputeContentSize!)
            nux::Geometry geo = GetGeometry();

            // 2. Se ainda não temos textura na placa gráfica, carregamos agora!
            if (my_texture_id_ == 0)
            {
                // Obter o caminho do ficheiro (ou usar um hardcoded para testar primeiro)
                std::string icon_path = "/home/talles/Documentos/code/c++/unity/resources/launcher_bfb.png";

                // Usamos o nosso motor leve para meter a imagem na VRAM
                my_texture_id_ = LoadTexture(icon_path);
            }

            // 3. Desenhar diretamente na placa gráfica!
            if (my_texture_id_ != 0)
            {
                engine.DrawTexture(my_texture_id_, geo.x, geo.y, geo.width, geo.height);
            }
        }

        // Properties
        nux::Property<std::string> icon_name;
        nux::Property<unity::glib::Object<GdkPixbuf>> icon_pixbuf;

    protected:
        [[nodiscard]] std::string GetName() const override { return "SimpleLauncherIcon"; }
        void AddProperties(debug::IntrospectionData&) override {}
    };
}


#endif // SIMPLELAUNCHERICON_H
