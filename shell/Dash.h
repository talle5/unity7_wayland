#pragma once

#include "NuxCore/Rect.h"
#include "Graphics/Renderer2D.h"

namespace unity::shell
{
    class Dash
    {
    private:
        nux::Rect m_geometry;
        bool m_is_open = false;

    public:
        Dash() = default;

        // O Dash preenche o buraco deixado pelo Launcher (64px) e TopPanel (24px)
        void SetGeometry(float screen_w, float screen_h)
        {
            float launcher_w = 64.0f;
            float top_panel_h = 24.0f;
            m_geometry = nux::Rect(launcher_w, top_panel_h, 
                                   screen_w - launcher_w, screen_h - top_panel_h);
        }

        void Toggle() { m_is_open = !m_is_open; }
        void Close() { m_is_open = false; }
        bool IsOpen() const { return m_is_open; }

        void Draw(Renderer2D& renderer) const
        {
            if (!m_is_open) return;

            // 1. O Fundo do Dash 
            // TODO Futuro: Substituir este retângulo por um Shader de Blur (Gaussian Blur)
            renderer.DrawRect(m_geometry.x, m_geometry.y, m_geometry.w, m_geometry.h, 
                              0.15f, 0.15f, 0.15f, 0.90f); // Quase opaco para legibilidade

            // 2. A Barra de Pesquisa Centralizada
            float search_w = m_geometry.w * 0.5f; // Ocupa 50% da largura do Dash
            float search_h = 48.0f;
            float search_x = m_geometry.x + (m_geometry.w - search_w) / 2.0f;
            float search_y = m_geometry.y + 40.0f; // 40px de margem do topo

            // Usamos o seu Squircle para fazer a barra de pesquisa arredondada!
            renderer.DrawSquircle(search_x, search_y, search_w, search_h, 
                                  0.0f, 0.0f, 0.0f, 0.4f, 0.0f);

            // 3. O Separador
            float line_y = search_y + search_h + 30.0f;
            renderer.DrawRect(m_geometry.x + 40.0f, line_y, m_geometry.w - 80.0f, 1.0f,
                              1.0f, 1.0f, 1.0f, 0.1f); // Linha branca muito suave

            // TODO: Grid de Ícones das Aplicações (Semelhante ao VLayout, mas em 2D)
        }
    };
}