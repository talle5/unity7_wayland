#pragma once

#include "Nux/View.h"
#include "Graphics/Renderer2D.h"
#include "SimpleLauncherIcon.h"
#include <vector>

namespace unity::launcher
{
    struct VLayoutConfig
    {
        float top_padding = 10.0f;
        float bottom_padding = 10.0f;
        float left_padding = 10.0f;
        float space_between_children = 10.0f; // O respiro entre os ícones
        float icon_size = 48.0f; // O tamanho padrão do ícone Unity
    };

    class Launcher
    {
        std::vector<SimpleLauncherIcon> m_icons;
        VLayoutConfig m_layout;
        nux::Rect m_geometry;

    public:
        Launcher() : m_geometry(0, 0, 64, 1080)
        {
            AddIcon(SimpleLauncherIcon(m_geometry));
        }

        void SetGeometry(const nux::Rect& geo)
        {
            m_geometry = geo;
        }

        void AddIcon(const SimpleLauncherIcon& icon)
        {
            m_icons.push_back(icon);
        }

        void ComputeLayoutAndDraw(Renderer2D& renderer)
        {
            // 1. Desenha o fundo do painel inteiro
            renderer.DrawRect(m_geometry.x, m_geometry.y, m_geometry.w, m_geometry.h,
                              0.1f, 0.1f, 0.1f, 0.8f);

            // 2. O Motor VLayout em ação (De cima para baixo)
            // Começamos o cursor Y logo abaixo do top_padding
            float current_y = m_geometry.y + m_layout.top_padding;

            // Centralizamos os ícones horizontalmente usando o left_padding e a largura do painel
            float current_x = m_geometry.x + (m_geometry.w - m_layout.icon_size) / 2.0f;

            for (auto& icon : m_icons)
            {
                // Se o ícone não couber mais na tela (bateu no bottom_padding), paramos ou criamos paginação
                if (current_y + m_layout.icon_size > m_geometry.y + m_geometry.h - m_layout.bottom_padding)
                {
                    break; // O clássico comportamento de "dobrar" os ícones viria aqui no futuro
                }

                // Dizemos ao ícone onde ele mora matematicamente
                icon.SetPosition(current_x, current_y);
                icon.SetSize(m_layout.icon_size);

                // Desenhamos
                icon.Draw(renderer);

                // O VLayout empurra o cursor para baixo para o próximo elemento
                current_y += m_layout.icon_size + m_layout.space_between_children;
            }
        }

        // O sistema de navegação e clique do HLayout/VLayout
        void HandleClick(float mouse_x, float mouse_y)
        {
            for (auto& icon : m_icons)
            {
                if (mouse_x >= icon.geo.x && mouse_x <= icon.geo.x + icon.geo.w &&
                    mouse_y >= icon.geo.y && mouse_y <= icon.geo.y + icon.geo.h)
                {
                    // Dispara a ação!
                    icon.OnClick();
                    return;
                }
            }
        }
    };
} // namespace unity::launcher
