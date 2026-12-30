#include "BaseWindow.h"

#include <algorithm>

#include "AbstractPaintLayer.h"
#include "Layout.h"
#include "PaintLayer.h"

namespace nux {

BaseWindow::BaseWindow(std::string window_name)
    : name_(std::move(window_name)),
      paint_layer_(std::make_unique<ColorLayer>(RGB(0xFF707070))) {
    SetVisible(false);
    SetMinimumSize(1, 1);
    SetGeometry(Geometry(100, 100, 320, 200));
}

BaseWindow::~BaseWindow() = default;

void BaseWindow::Draw(GraphicsEngine& graphics_engine, bool /*force_draw*/) {
    Geometry const& base = GetGeometry();
    if (paint_layer_) {
        paint_layer_->SetGeometry(Geometry(0, 0, base.width, base.height));
        paint_layer_->Renderlayer(graphics_engine);
    }
}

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

void BaseWindow::SetBackgroundLayer(AbstractPaintLayer* layer) {
    if (layer == nullptr) {
        return;
    }
    paint_layer_.reset(layer->Clone());
}

void BaseWindow::SetOpacity(float opacity) {
    opacity_ = std::clamp(opacity, 0.0f, 1.0f);
}

}  // namespace nux
