

#ifndef ABSTRACTPAINTLAYER_H
#define ABSTRACTPAINTLAYER_H

#include "../NuxCore/Math/Matrix4.h"
#include "../NuxCore/Rect.h"
namespace nux
{
class GraphicsEngine;

class AbstractPaintLayer
{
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

    [[nodiscard]] virtual AbstractPaintLayer *Clone() const = 0;

    virtual void Renderlayer(GraphicsEngine &graphics_engine) = 0;

    void SetGeometry(const Rect &geo) { geometry_ = geo; }

    [[nodiscard]] Rect const &GetGeometry() const { return geometry_; }

    void SetModelViewMatrix(const Matrix4 &mat) { model_view_matrix_ = mat; }

    Matrix4 GetModelViewMatrix() { return model_view_matrix_; }

    protected:
    Rect geometry_;
    Matrix4 model_view_matrix_;
};

}

#endif
