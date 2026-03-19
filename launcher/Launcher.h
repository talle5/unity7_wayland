#pragma once

#include "Nux/View.h"
#include "SimpleLauncherIcon.h"
#include <memory>
#include <vector>
#include "NuxGraphics/Renderer2D.h"

namespace unity::launcher
{
    class Launcher : public nux::View
    {
        std::vector<std::shared_ptr<SimpleLauncherIcon>> icons_;

    public:
        Launcher()
        {
            View::SetGeometry(nux::Geometry(0, 0, 64, 768));
        }

        ~Launcher() override = default;

        Launcher(Launcher&) = delete;

        void operator=(Launcher&) = delete;

        void Add(std::shared_ptr<SimpleLauncherIcon> const& icon)
        {
            icons_.emplace_back(icon);
        }

        void Draw(Renderer2D& render,bool) override
        {
            render.DrawRect(geometry_.x, geometry_.y, geometry_.width, geometry_.height, 0.067f, 0.067f, 0.067f, 0.7f);

            for (auto& icon : icons_)
            {
                if (icon)
                {
                    icon->DrawContent(render);
                }
            }
        }

        void SetGeometry(const nux::Geometry& geo) override
        {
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

            for (size_t i = 0; i < icons_.size(); ++i)
            {
                if (i == icons_.size() - 1 && icons_.size() > 1)
                {
                    int trash_y = height - icon_size - bottom_margin;
                    if (trash_y < current_y) trash_y = current_y + spacing;
                    icons_[i]->geo = nux::Geometry(center_x, trash_y, icon_size, icon_size);
                }
                else
                {
                    icons_[i]->geo = nux::Geometry(center_x, current_y, icon_size, icon_size);
                    current_y += icon_size + spacing;
                }
                std::cerr << "  - Icon " << i << " -> " << icons_[i]->geo.x << "," << icons_[i]->geo.y << std::endl;
            }
            return 0;
        }
    };
} // namespace unity::launcher
