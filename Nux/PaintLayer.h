

#ifndef PAINTLAYER_H
#define PAINTLAYER_H

#include "AbstractPaintLayer.h"
#include "Nux/Theme.h"
#include "Nux/Utils.h"
#include "color/Color.h"

#include <memory>

namespace nux
{
struct RGB;

class IOpenGLBaseTexture;

enum TexCoordXForm { TEXCOORD_XFORM_NONE = 0 };

struct ROPConfig {
    static const ROPConfig Default;
    int dummy;
};
inline const ROPConfig ROPConfig::Default = {0};

enum LayerBlendMode {
    LAYER_BLEND_NONE = 0,
    LAYER_BLEND_ALPHA,
    LAYER_BLEND_ADDITIVE,
    LAYER_BLEND_MULTIPLICATIVE
};

class ColorLayer : public AbstractPaintLayer
{
    public:
    ColorLayer(const RGB &color, bool WriteAlpha = false,
               const ROPConfig &ROP = ROPConfig::Default);
    ColorLayer(const RGBA &color, bool WriteAlpha = false,
               const ROPConfig &ROP = ROPConfig::Default);

    void SetColor(const RGB &color);
    [[nodiscard]] RGB GetColor() const;
    void SetAlpha(float alpha);
    [[nodiscard]] float GetAlpha() const;
    void Renderlayer(GraphicsEngine &graphics_engine) override;
    [[nodiscard]] AbstractPaintLayer *Clone() const override;

    private:
    RGB _color;
    float _alpha       = 1.0f;
    bool m_write_alpha = false;
    ROPConfig m_rop    = ROPConfig::Default;
};

class ShapeLayer : public AbstractPaintLayer
{
    public:
    ShapeLayer(UXStyleImageRef imageStyle, const RGB &color, unsigned long Corners = eAllCorners,
               bool WriteAlpha = false, const ROPConfig &ROP = ROPConfig::Default);
    void Renderlayer(GraphicsEngine &graphics_engine) override;
    [[nodiscard]] AbstractPaintLayer *Clone() const override;

    private:
    UXStyleImageRef m_image_style;
    RGB m_color;
    bool m_write_alpha;
    ROPConfig m_rop;
    unsigned long m_corners;
};

class SliceScaledTextureLayer : public AbstractPaintLayer
{
    public:
    SliceScaledTextureLayer(UXStyleImageRef imageStyle, const RGB &color,
                            unsigned long Corners = eAllCorners, bool WriteAlpha = false,
                            const ROPConfig &ROP = ROPConfig::Default);
    void Renderlayer(GraphicsEngine &graphics_engine) override;
    [[nodiscard]] AbstractPaintLayer *Clone() const override;

    private:
    UXStyleImageRef m_image_style;
    RGB m_color;
    bool m_write_alpha;
    ROPConfig m_rop;
    unsigned long m_corners;
};

class CompositionLayer : public AbstractPaintLayer
{
    public:
    CompositionLayer(std::shared_ptr<IOpenGLBaseTexture> texture0, TexCoordXForm texxform0,
                     const RGB &color0, std::shared_ptr<IOpenGLBaseTexture> texture1,
                     TexCoordXForm texxform1, const RGB &color1, LayerBlendMode layer_blend_mode,
                     bool write_alpha, const ROPConfig &ROP);

    CompositionLayer(std::shared_ptr<IOpenGLBaseTexture> texture0, TexCoordXForm texxform0,
                     const RGB &color0, const RGB &blend_color, LayerBlendMode layer_blend_mode,
                     bool write_alpha, const ROPConfig &ROP);

    CompositionLayer(const RGB &base_color, std::shared_ptr<IOpenGLBaseTexture> texture0,
                     TexCoordXForm texxform0, const RGB &color0, LayerBlendMode layer_blend_mode,
                     bool write_alpha, const ROPConfig &ROP);

    CompositionLayer(const RGB &base_color, const RGB &blend_color,
                     LayerBlendMode layer_blend_mode, bool write_alpha, const ROPConfig &ROP);

    ~CompositionLayer() override;

    void Renderlayer(GraphicsEngine &graphics_engine) override;

    [[nodiscard]] AbstractPaintLayer *Clone() const override;

    private:
    std::shared_ptr<IOpenGLBaseTexture> m_source_texture;
    RGB m_source_texture_color;
    TexCoordXForm m_source_texture_texxform;

    std::shared_ptr<IOpenGLBaseTexture> m_foreground_texture;
    RGB m_foreground_texture_color;
    TexCoordXForm m_foreground_texture_texxform;

    RGB m_source_color;
    RGB m_foreground_color;

    bool m_write_alpha;
    ROPConfig m_rop;

    LayerBlendMode m_blend_mode;
};

class TextureLayer : public AbstractPaintLayer
{
    public:
    TextureLayer(std::shared_ptr<IOpenGLBaseTexture> device_texture, TexCoordXForm texxform,
                 const RGB &color, bool WriteAlpha = false,
                 const ROPConfig &ROP = ROPConfig::Default);
    TextureLayer(std::shared_ptr<IOpenGLBaseTexture> device_texture, TexCoordXForm texxform,
                 const RGB &color0, bool write_alpha, const ROPConfig &ROP, const RGB &blend_color,
                 LayerBlendMode color_blend_mode);
    ~TextureLayer() override;
    void Renderlayer(GraphicsEngine &graphics_engine) override;
    [[nodiscard]] AbstractPaintLayer *Clone() const override;

    virtual std::shared_ptr<IOpenGLBaseTexture> GetDeviceTexture();

    private:
    std::shared_ptr<IOpenGLBaseTexture> m_device_texture;
    RGB m_color;
    bool m_write_alpha;
    ROPConfig m_rop;
    TexCoordXForm m_texxform;

    RGB m_blend_color;
    LayerBlendMode m_color_blend_mode;
};

}

#endif
