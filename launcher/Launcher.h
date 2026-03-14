#pragma once

#include "Nux/View.h"
#include <string>
#include <vector>
#include <memory>
#include "AbstractLauncherIcon.h"
#include "SimpleLauncherIcon.h"

namespace unity::launcher
{
    class Launcher : public nux::View
    {
        std::vector<AbstractLauncherIcon::Ptr> icons_;
    public:
        Launcher()
        {
            View::SetGeometry(nux::Geometry(0, 0, 64, 768));
        }

        ~Launcher() override = default;

        std::string GetName() const
        {
            return "Launcher";
        }

        void Add(AbstractLauncherIcon::Ptr const& icon)
        {
            icons_.push_back(icon);
        }

        void Draw(nux::GraphicsEngine& engine, bool force)
        {
            // Itera sobre todos os ícones e desenha-os
            for (auto const& icon : icons_)
            {
                // Como não temos um método Draw na base, mas temos na SimpleLauncherIcon,
                // vamos tentar fazer um cast para o tipo que sabemos que desenha.
                // No futuro, devíamos ter um virtual Draw na AbstractLauncherIcon.
                auto simple_icon = std::dynamic_pointer_cast<SimpleLauncherIcon>(icon);
                if (simple_icon)
                {
                    simple_icon->DrawContent(engine, force);
                }
            }
        }

        // Adicionando SetGeometry e ComputeContentSize pois eles são usados no UnityShell.h
        void SetGeometry(const nux::Geometry& geo) override
        {
            View::SetGeometry(geo);
        }

        long ComputeContentSize() override
        {
            // Implementação mínima
            return 0;
        }
    };
} // namespace unity::launcher
