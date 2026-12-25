

#ifndef ABSTRACTPAINTLAYER_H
#define ABSTRACTPAINTLAYER_H

#include <glm/glm.hpp>

#include "Rect.h"
namespace nux {
class GraphicsEngine;

class AbstractPaintLayer {
public:
    enum PaintLayerType {
        PaintLayer_Color,
        PaintLayer_Shape,
        PaintLayer_ShapeROP,
        PaintLayer_Texture,
        PaintLayer_DeviceTexture,
        PaintLayer_ImageStyle,
    };

    AbstractPaintLayer() = default;

    virtual ~AbstractPaintLayer() = default;

    [[nodiscard]] virtual AbstractPaintLayer* Clone() const = 0;

    virtual void Renderlayer(GraphicsEngine& graphics_engine) = 0;

    void SetGeometry(const Geometry& geo) {
        geometry_ = geo;
    }

    Geometry const& GetGeometry() const {
        return geometry_;
    }

    void SetModelViewMatrix(const glm::mat4& mat) {
        model_view_matrix_ = mat;
    }

    glm::mat4 GetModelViewMatrix() {
        return model_view_matrix_;
    }

protected:
    Geometry geometry_;
    glm::mat4 model_view_matrix_;
};

}  // namespace nux

#endif
