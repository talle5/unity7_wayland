#ifndef SIMPLELAUNCHERICON_H
#define SIMPLELAUNCHERICON_H

#include "../Graphics/Renderer2D.h"
#include "../Graphics/TextureManager.h"
#include "LauncherIcon.h"
#include <GLES3/gl3.h>
#include <string>
#include <utility>

#include "NuxCore/Rect.h"

namespace unity::launcher
{
    class SimpleLauncherIcon : public LauncherIcon
    {
    protected:
        bool m_menu_open = false;

    public:
        nux::Rect geo;
        float z_ = 0.0f;
        float rot_x_ = 0.0f;

        bool m_textures_loaded = false;

        // As Camadas do "Sanduíche" do Unity
        GLuint tex_shadow{0};
        GLuint tex_bg{0};
        GLuint tex_edge{0};
        GLuint tex_logo{0};
        GLuint tex_shine{0};

        explicit SimpleLauncherIcon(nux::Rect g) : LauncherIcon(), geo(std::move(g))
        {
        }

        void LoadAssets()
        {
            // O Singleton TextureManager entra em ação!
            auto& tm = nux::TextureManager::Get();

            // Carrega o Sanduíche base para a RAM/GPU apenas 1 vez
            tex_shadow = tm.GetTextureFromFile("resources/squircle_shadow_62.png");
            tex_bg = tm.GetTextureFromFile("resources/squircle_base_54.png");
            tex_edge = tm.GetTextureFromFile("resources/squircle_edge_54.png");
            tex_shine = tm.GetTextureFromFile("resources/squircle_shine_54.png");
            tex_logo = tm.GetTextureFromFile("resources/launcher_bfb.png");
        }

        void OnClick()
        {
        }


        void ToggleMenu() { m_menu_open = !m_menu_open; }
        void CloseMenu() { m_menu_open = false; }

        void Draw(Renderer2D& renderer) override
        {
            // CARREGAMENTO SEGURO: Agora estamos dentro do contexto OpenGL!
            if (!m_textures_loaded)
            {
                LoadAssets();
                m_textures_loaded = true;
            }

            // Uma base cinza escuro/translúcido (estilo Unity/Ubuntu)
            float r = 0.2f, g = 0.2f, b = 0.2f, a = 0.5f;

            if (m_hovered)
            {
                r += 0.1f;
                g += 0.1f;
                b += 0.1f;
                a = 0.8f; // Fica mais claro se o rato passar
            }

            // Desenha o formato do ícone no Z = 0.0f
            renderer.DrawSquircle(m_x, m_y, m_size, m_size, r, g, b, a, 0.0f);

            // Desenha a Textura
            if (tex_logo != 0)
            {
                float padding = m_size;// * 0.15f;
                renderer.DrawTexture(m_x + padding, m_y + padding, m_size - (padding * 2), m_size - (padding * 2), tex_logo);
            }

            // if (tex_edge != 0) {
            //     renderer.DrawTexture(m_x, m_y, m_size, m_size, tex_edge);
            // }
            //
            // // O Brilho de Vidro por cima de tudo
            if (tex_shine != 0) {
                renderer.DrawTexture(m_x, m_y, m_size, m_size, tex_shine);
            }

            if (m_menu_open)
            {
                // Posiciona o menu ao lado do ícone (x + tamanho do ícone + margem de 15px)
                float menu_x = m_x + m_size + 15.0f;
                float menu_y = m_y;

                // Fundo da Janela de Contexto (Um vidro escuro e largo)
                renderer.DrawRect(menu_x, menu_y, 200.0f, 130.0f, 0.1f, 0.1f, 0.12f, 0.95f);

                // "Mock" de botões de texto (Retângulos cinzas para simular opções como "Abrir", "Remover")
                renderer.DrawRect(menu_x + 10.0f, menu_y + 15.0f, 180.0f, 35.0f, 0.25f, 0.25f, 0.25f, 1.0f);
                renderer.DrawRect(menu_x + 10.0f, menu_y + 70.0f, 180.0f, 35.0f, 0.25f, 0.25f, 0.25f, 1.0f);
            }
        }
    };
} // namespace unity::launcher

#endif
