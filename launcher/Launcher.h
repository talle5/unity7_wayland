#pragma once

#include "Nux/View.h"
#include "NuxGraphics/Renderer2D.h"
#include "SimpleLauncherIcon.h"
#include <memory>
#include <vector>

namespace unity::launcher
{
class Launcher : public nux::View
{
    std::vector<std::shared_ptr<SimpleLauncherIcon> > icons_;

    public:
    Launcher() { View::SetGeometry(nux::Rect(0, 0, 64, 768)); }

    ~Launcher() override = default;

    Launcher(Launcher &) = delete;

    void operator=(Launcher &) = delete;

    void Add(std::shared_ptr<SimpleLauncherIcon> const &icon) { icons_.emplace_back(icon); }

    void Draw(Renderer2D &render, bool) override
    {
        // 1. Desenha o fundo da barra
        render.DrawRect(geometry_.x, geometry_.y, geometry_.width, geometry_.height, 0.067f,
                        0.067f, 0.067f, 0.7f);

        int icon_size = 48;
        int spacing   = 6;
        int current_y = 10; // Margem superior
        int center_x  = geometry_.x + (geometry_.width - icon_size) / 2;

        // A LINHA MÁGICA: A partir de quantos pixels do fundo começamos a dobrar?
        float folding_threshold = geometry_.height - icon_size - 150.0f;

        for (const auto &icon : icons_) {
            if (!icon)
                continue;

            // A Fórmula da Canonical que você encontrou:
            // Dentro do loop for (auto & icon : icons_) no Launcher.h

            float folding_progress = 0.0f;
            if (current_y + icon_size > folding_threshold) {
                folding_progress = (current_y + icon_size - folding_threshold) / (float)icon_size;
                if (folding_progress > 1.0f)
                    folding_progress = 1.0f;
            }

            // AFINAÇÃO FINA DO MUSSE:
            icon->z_     = -80.0f * folding_progress; // Afunda um pouco menos (antes era 150)
            icon->rot_x_ = -1.3f * folding_progress; // Inclina mais para compensar o pivot na base

            icon->geo = nux::Rect(center_x, current_y, icon_size, icon_size);
            icon->DrawContent(render);

            // Como rodamos pela base, os ícones vão sobrepor-se maravilhosamente
            float space_taken
                = (icon_size * (1.0f - folding_progress)) + (12.0f * folding_progress);

            current_y += space_taken + spacing;
        }
    }

    void SetGeometry(const nux::Rect &geo) override { View::SetGeometry(geo); }

    long ComputeContentSize() override
    {
        ComputeContentSizeWithDimensions(geometry_.width, geometry_.height);
        return 0;
    }

    void ComputeContentSizeWithDimensions(int width, int height) const
    {
        if (width <= 0)
            return;

        int icon_size     = 48;
        int spacing       = 8;
        int top_margin    = 10;
        int bottom_margin = 20;
        int current_y     = top_margin;
        int center_x      = (width - icon_size) / 2;

        std::cerr << "[Launcher] Layout for " << width << "x" << height << std::endl;

        for (size_t i = 0; i < icons_.size(); ++i) {
            if (i == icons_.size() - 1 && icons_.size() > 1) {
                int trash_y = height - icon_size - bottom_margin;
                if (trash_y < current_y)
                    trash_y = current_y + spacing;
                icons_[i]->geo = nux::Rect(center_x, trash_y, icon_size, icon_size);
            } else {
                icons_[i]->geo  = nux::Rect(center_x, current_y, icon_size, icon_size);
                current_y      += icon_size + spacing;
            }
            std::cerr << "  - Icon " << i << " -> " << icons_[i]->geo.x << "," << icons_[i]->geo.y
                      << std::endl;
        }
    }
};
} // namespace unity::launcher
