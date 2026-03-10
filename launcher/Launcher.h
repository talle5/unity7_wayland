#pragma once

#include "Nux/View.h"
#include <string>

namespace unity {
  namespace launcher {

    class Launcher : public nux::View {
    public:
      Launcher();
      ~Launcher() override = default;

      // Mantemos o nome original para o UnityCore o reconhecer
      std::string GetName() const;

      // A função de desenho fica vazia, porque o GTK4 (no main.cpp) assumiu esse papel!
      void Draw(nux::GraphicsEngine& graphics_engine, bool force_draw) override;

    private:
      // No futuro, teremos aqui uma lista de "LauncherIcons"
    };

  } // namespace launcher
} // namespace unity