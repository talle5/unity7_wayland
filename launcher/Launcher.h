#pragma once

#include "Nux/View.h"
#include "SimpleLauncherIcon.h"
#include <memory>
#include <vector>
#include <utility>
namespace unity::launcher
{
class Launcher : public nux::View
{
    std::vector<std::pair<std::shared_ptr<SimpleLauncherIcon>,nux::Geometry>> icons_;

public:
    Launcher() { 
        View::SetGeometry(nux::Geometry(0, 0, 64, 768)); 
    }

    ~Launcher() override = default;

    Launcher(Launcher&) = delete;

    void operator=(Launcher&) = delete;

    void Add(std::shared_ptr<SimpleLauncherIcon> const &icon) { 
        icons_.emplace_back(icon, nux::Geometry{0, 0, 48, 48}); 
    }

    void Draw(nux::GraphicsEngine &engine, const bool force) override
    {
        engine.render.DrawRect(geometry_.x, geometry_.y, geometry_.width, geometry_.height, 0.067f, 0.067f, 0.067f, 0.7f);

        for (auto & icon : icons_) {
            if (icon.first) {
                icon.first->DrawContent(engine, force, icon.second);
            }
        }
    }

    void SetGeometry(const nux::Geometry &geo) override { 
        View::SetGeometry(geo); 
    }

    long ComputeContentSize() override
    {
        return ComputeContentSizeWithDimensions(geometry_.width, geometry_.height);
    }

    long ComputeContentSizeWithDimensions(int width, int height)
    {
        if (width <= 0) return 0;

        int icon_size = 48;
        int spacing = 8;
        int top_margin = 10;
        int bottom_margin = 20;
        int current_y = top_margin;
        int center_x = (width - icon_size) / 2;

        std::cerr << "[Launcher] Layout for " << width << "x" << height << std::endl;

        for (size_t i = 0; i < icons_.size(); ++i) {
            if (i == icons_.size() - 1 && icons_.size() > 1) {
                int trash_y = height - icon_size - bottom_margin;
                if (trash_y < current_y) trash_y = current_y + spacing; 
                icons_[i].second = nux::Geometry(center_x, trash_y, icon_size, icon_size);
            } 
            else {
                icons_[i].second = nux::Geometry(center_x, current_y, icon_size, icon_size);
                current_y += icon_size + spacing;
            }
            std::cerr << "  - Icon " << i << " -> " << icons_[i].second.x << "," << icons_[i].second.y << std::endl;
        }
        return 0;
    }
};
} // namespace unity::launcher
