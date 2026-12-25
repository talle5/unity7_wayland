#include "PaintLayer.h"

#include <memory>

#include "AbstractPaintLayer.h"
#include "GraphicsEngine.h"

namespace nux {

// --- ColorLayer ---
ColorLayer::ColorLayer(const RGB& color, bool write_alpha, const ROPConfig& ROP)
    : _color(color), _alpha(1.0f), m_write_alpha(write_alpha), m_rop(ROP) {}
ColorLayer::ColorLayer(const RGBA& color, bool write_alpha, const ROPConfig& ROP)
    : _color(color.r, color.g, color.b), _alpha(color.a), m_write_alpha(write_alpha), m_rop(ROP) {}
void ColorLayer::SetColor(const RGB& color) {
    _color = color;
}
RGB ColorLayer::GetColor() const {
    return _color;
}
void ColorLayer::SetAlpha(float alpha) {
    _alpha = alpha;
}
float ColorLayer::GetAlpha() const {
    return _alpha;
}
void ColorLayer::Renderlayer(GraphicsEngine& graphics_engine) {
    graphics_engine.QRP_Color(geometry_.x, geometry_.y, geometry_.width, geometry_.height,
                              RGBA(_color.r, _color.g, _color.b, _alpha));
}
AbstractPaintLayer* ColorLayer::Clone() const {
    return new ColorLayer(*this);
}

// --- ShapeLayer ---
ShapeLayer::ShapeLayer(UXStyleImageRef imageStyle, const RGB& color, unsigned long Corners,
                       bool WriteAlpha, const ROPConfig& ROP)
    : m_color(color) {}
void ShapeLayer::Renderlayer(GraphicsEngine& graphics_engine) {}
AbstractPaintLayer* ShapeLayer::Clone() const {
    return new ShapeLayer(*this);
}

// --- TextureLayer ---
TextureLayer::TextureLayer(std::shared_ptr<IOpenGLBaseTexture> device_texture,
                           TexCoordXForm texxform, const RGB& color, bool WriteAlpha,
                           const ROPConfig& ROP)
    : m_color(color), m_blend_color(color) {}
TextureLayer::TextureLayer(std::shared_ptr<IOpenGLBaseTexture> device_texture,
                           TexCoordXForm texxform, const RGB& color0, bool write_alpha,
                           const ROPConfig& ROP, const RGB& blend_color,
                           LayerBlendMode color_blend_mode)
    : m_color(color0), m_blend_color(blend_color) {}
TextureLayer::~TextureLayer() = default;
void TextureLayer::Renderlayer(GraphicsEngine& graphics_engine) {}
AbstractPaintLayer* TextureLayer::Clone() const {
    return new TextureLayer(*this);
}
std::shared_ptr<IOpenGLBaseTexture> TextureLayer::GetDeviceTexture() {
    return nullptr;
}

}  // namespace nux