#pragma once

#include "AbstractPaintLayer.h"
#include "nux/core/Color.h"

namespace nux {

class ColorLayer : public AbstractPaintLayer {
public:
    explicit ColorLayer(RGB const& color, bool write_alpha = false);
    explicit ColorLayer(RGBA const& color, bool write_alpha = false);

    void Renderlayer(GraphicsEngine& graphics_engine) override;
    [[nodiscard]] AbstractPaintLayer* Clone() const override;

private:
    RGB color_;
    float alpha_{1.0f};
    bool write_alpha_{false};
};

}  // namespace nux
