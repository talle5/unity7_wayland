
#pragma once

#include "../Graphics/Renderer2D.h"
#include "../NuxCore/Rect.h"

namespace unity::shell
{
    class TopPanel
    {
    private:
        nux::Rect m_geometry;

        // Cores padrão do painel do Ubuntu/Unity (Quase preto, levemente transparente)
        float m_bg_r = 0.1f;
        float m_bg_g = 0.1f;
        float m_bg_b = 0.1f;
        float m_bg_a = 0.95f;

    public:
        TopPanel() : m_geometry(0, 0, 1920, 24) {}

        // Atualiza o tamanho se a resolução da tela mudar
        void SetGeometry(float screen_width, float panel_height = 24.0f)
        {
            m_geometry = nux::Rect(0.0f, 0.0f, screen_width, panel_height);
        }

        void Draw(Renderer2D& renderer)
        {
            // 1. O Fundo do Painel Superior
            renderer.DrawRect(m_geometry.x, m_geometry.y, m_geometry.w, m_geometry.h,
                              m_bg_r, m_bg_g, m_bg_b, m_bg_a);

            // 2. Linha de Sombra Inferior (O detalhe profissional)
            // Uma linha de 1 pixel preta e suave na base do painel para dar profundidade
            renderer.DrawRect(m_geometry.x, m_geometry.h - 1.0f, m_geometry.w, 1.0f,
                              0.0f, 0.0f, 0.0f, 0.5f);

            // TODO: Desenhar o Relógio
            // TODO: Desenhar os ícones da System Tray (Wi-Fi, Bateria, Som)
            // TODO: Desenhar o Título da Janela Ativa
        }
    };
}
