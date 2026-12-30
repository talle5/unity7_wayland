#include "PaintLayer.h"

#include "nux/graphics/GraphicsEngine.h"

namespace nux {

ColorLayer::ColorLayer(RGB const& color, bool write_alpha)
    : color_(color), write_alpha_(write_alpha) {}

ColorLayer::ColorLayer(RGBA const& color, bool write_alpha)
    : color_(color.r, color.g, color.b), alpha_(color.a), write_alpha_(write_alpha) {}

void ColorLayer::Renderlayer(GraphicsEngine& graphics_engine) {
    graphics_engine.QRP_Color(geometry_.x, geometry_.y, geometry_.width, geometry_.height,
                              RGBA(color_.r, color_.g, color_.b, alpha_));
}

AbstractPaintLayer* ColorLayer::Clone() const {
    return new ColorLayer(*this);
}

}  // namespace nux
