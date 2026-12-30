#include "BaseWindow.h"

#include "../layout/Layout.h"

namespace nux {

BaseWindow::BaseWindow(std::string window_name) : name_(std::move(window_name)) {
    SetVisible(false);
    SetMinimumSize(1, 1);
    SetGeometry(Geometry(100, 100, 320, 200));
}

BaseWindow::~BaseWindow() = default;

void BaseWindow::DrawContent(GraphicsEngine& graphics_engine, bool force_draw) {
    if (layout_) {
        layout_->ProcessDraw(graphics_engine, force_draw);
    }
}

void BaseWindow::SetLayout(Layout* layout) {
    layout_.reset(layout);
    if (layout_) {
        Geometry const& geo = GetGeometry();
        layout_->SetGeometry(Geometry(0, 0, geo.width, geo.height));
    }
}

void BaseWindow::ShowWindow(bool visible) {
    SetVisible(visible);
    if (layout_) {
        layout_->SetGeometry(GetGeometry());
    }
}

void BaseWindow::SetGeometry(Geometry const& geo) {
    View::SetGeometry(geo);
    if (layout_) {
        layout_->SetGeometry(Geometry(0, 0, geo.width, geo.height));
    }
}

}  // namespace nux
