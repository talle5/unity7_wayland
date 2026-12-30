#pragma once

#include "nux/core/Rect.h"

namespace nux {

class GraphicsEngine;

class AbstractPaintLayer {
public:
    AbstractPaintLayer() = default;
    virtual ~AbstractPaintLayer() = default;

    [[nodiscard]] virtual AbstractPaintLayer* Clone() const = 0;
    virtual void Renderlayer(GraphicsEngine& graphics_engine) = 0;

    void SetGeometry(Geometry const& geo) {
        geometry_ = geo;
    }

    [[nodiscard]] Geometry const& GetGeometry() const {
        return geometry_;
    }

protected:
    Geometry geometry_;
};

}  // namespace nux
