#include "View.h"

namespace nux {

View::~View() = default;

void View::ProcessDraw(GraphicsEngine& graphics_engine, bool force_draw) {
    Draw(graphics_engine, force_draw);
    DrawContent(graphics_engine, force_draw);
}

}  // namespace nux
