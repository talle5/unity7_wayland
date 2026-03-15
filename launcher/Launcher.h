#pragma once

#include "Nux/View.h"
#include "SimpleLauncherIcon.h"
#include <memory>
#include <vector>
#include <iostream>

namespace unity::launcher
{
class Launcher : public nux::View
{
    std::vector<std::shared_ptr<SimpleLauncherIcon>> icons_;
    std::vector<nux::Geometry> icon_geos_;

public:
    Launcher() { 
        View::SetGeometry(nux::Geometry(0, 0, 64, 768)); 
    }

    ~Launcher() override = default;

    Launcher(Launcher&) = delete;

    void operator=(Launcher&) = delete;

    void Add(std::shared_ptr<SimpleLauncherIcon> const &icon) { 
        icons_.push_back(icon); 
        icon_geos_.emplace_back(0, 0, 48, 48);
    }

    void Draw(nux::GraphicsEngine &engine, bool force) override
    {
        nux::Geometry geo = GetGeometry();
        // A "Plate" (Fundo): Um retângulo vertical longo, #111111 alpha 0.7
        engine.DrawRect(geo.x, geo.y, geo.width, geo.height, 0.067f, 0.067f, 0.067f, 0.7f);

        for (size_t i = 0; i < icons_.size(); ++i) {
            if (icons_[i]) {
                // Passamos a geometria explicitamente para o DrawContent
                icons_[i]->DrawContentWithGeo(engine, force, icon_geos_[i]);
            }
        }
    }

    void SetGeometry(const nux::Geometry &geo) override { 
        View::SetGeometry(geo); 
    }

    long ComputeContentSize() override
    {
        auto& my_geo = GetGeometry();
        return ComputeContentSizeWithDimensions(my_geo.width, my_geo.height);
    }

    long ComputeContentSizeWithDimensions(int width, int height)
    {
        if (width <= 0 || icons_.size() != icon_geos_.size()) return 0;

        int icon_size = 48;
        int spacing = 8;
        int top_margin = 10;
        int bottom_margin = 20;
        int current_y = top_margin;
        int center_x = (width - icon_size) / 2;

        // std::cerr << "[Launcher] Layout for " << width << "x" << height << std::endl;

        for (size_t i = 0; i < icons_.size(); ++i) {
            if (i == icons_.size() - 1 && icons_.size() > 1) {
                int trash_y = height - icon_size - bottom_margin;
                if (trash_y < current_y) trash_y = current_y + spacing; 
                icon_geos_[i] = nux::Geometry(center_x, trash_y, icon_size, icon_size);
            } 
            else {
                icon_geos_[i] = nux::Geometry(center_x, current_y, icon_size, icon_size);
                current_y += icon_size + spacing;
            }
            // std::cerr << "  - Icon " << i << " -> " << icon_geos_[i].x << "," << icon_geos_[i].y << std::endl;
        }
        return 0;
    }
};
} // namespace unity::launcher
