#include "Layout.h"

#include "View.h"

namespace nux {

void Layout::AddView(View* view) {
    if (view) {
        children_.push_back(view);
    }
}

void Layout::Clear() {
    children_.clear();
}

void Layout::ProcessDraw(GraphicsEngine& graphics_engine, bool force_draw) {
    for (View* child : children_) {
        if (child && child->IsVisible()) {
            child->ProcessDraw(graphics_engine, force_draw);
        }
    }
}

}  // namespace nux
