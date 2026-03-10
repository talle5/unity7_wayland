

#ifndef PAINTER_H
#define PAINTER_H

#include <list>
#include <string>

#include "InputArea.h"
#include "NuxGraphics/GraphicsEngine.h"
#include "PaintLayer.h"
#include "Theme.h"
#include "Utils.h"

namespace nux
{

class TextLineRenderer;
class IOpenGLBaseTexture;

class GeometryPositioning
{
    public:
    GeometryPositioning();
    GeometryPositioning(HorizontalAlignment horizontal_aligment,
                        VerticalAlignment vertical_aligment, bool stretch_horizontal = false,
                        bool stretch_vertical = false, int horizontal_margin = 0,
                        int vertical_margin = 0);
    ~GeometryPositioning();

    bool m_stretch_horizontal;

    bool m_stretch_vertical;

    void SetAlignment(HorizontalAlignment ha, VerticalAlignment va)
    {
        m_vertical_aligment   = va;
        m_horizontal_aligment = ha;
    }

    VerticalAlignment m_vertical_aligment;
    HorizontalAlignment m_horizontal_aligment;

    int m_horizontal_margin;
    int m_vertical_margin;
};

Geometry ComputeGeometryPositioning(const Geometry &container_geo, const Geometry &content_geo,
                                    GeometryPositioning gctx);

class InteractState
{
    public:
    InteractState();
    InteractState(bool on, bool focus, bool prelight, bool disable);
    ~InteractState();

    bool is_on;
    bool is_focus;
    bool is_prelight;
    bool is_disable;
};

class TextureAlignmentStyle
{
    public:
    TextureAlignmentStyle()
    {
        horz_alignment    = eTACenter;
        vert_alignment    = eTACenter;
        horizontal_margin = 0;
        vertical_margin   = 0;
    };
    TextureAlignmentStyle(TextureAlignment horz_align, TextureAlignment vert_align)
    {
        horz_alignment    = horz_align;
        vert_alignment    = vert_align;
        horizontal_margin = 0;
        vertical_margin   = 0;
    };

    ~TextureAlignmentStyle() = default;

    enum TextureAlignment horz_alignment;
    enum TextureAlignment vert_alignment;
    int horizontal_margin;
    int vertical_margin;
};

class BasePainter
{
    public:
    BasePainter(WindowThread *window_thread);
    virtual ~BasePainter();
    int intTest;

    virtual void Draw2DTexture(GraphicsEngine &graphics_engine, IOpenGLBaseTexture *Texture, int x,
                               int y) const;
    virtual void Draw2DTextureAligned(GraphicsEngine &graphics_engine, IOpenGLBaseTexture *Texture,
                                      const Geometry &g, TextureAlignmentStyle tex_align) const;

    virtual int PaintColorTextLineEdit(GraphicsEngine &graphics_engine, const Geometry &g,
                                       std::string const &Str, RGB TextColor,
                                       bool WriteAlphaChannel, RGB SelectedTextColor,
                                       RGB SelectedTextBackgroundColor, RGB TextBlinkColor,
                                       RGB CursorColor, bool ShowCursor,
                                       unsigned int CursorPosition, int offset = 0,
                                       int selection_start = 0, int selection_end = 0) const;

    virtual int PaintTextLineStatic(GraphicsEngine &graphics_engine,
                                    std::shared_ptr<FontTexture> Font, Geometry const &g,
                                    std::string const &text_line,
                                    RGBA const &color       = {0.0f, 0.0f, 0.0f, 1.0f},
                                    bool WriteAlphaChannel  = true,
                                    TextAlignment alignment = eAlignTextLeft) const;

    void Paint2DQuadColor(GraphicsEngine &graphics_engine, const Geometry &g, const RGB &c0) const;
    void Paint2DQuadColor(GraphicsEngine &graphics_engine, const Geometry &g,
                          const RGB &c0_top_left, const RGB &c1_bottom_left,
                          const RGB &c2_bottom_right, const RGB &c3_top_right) const;

    void Paint2DQuadColor(GraphicsEngine &graphics_engine, int x, int y, int width, int height,
                          const RGB &c0) const;
    void Paint2DQuadColor(GraphicsEngine &graphics_engine, int x, int y, int width, int height,
                          const RGB &c0_top_left, const RGB &c1_bottom_left,
                          const RGB &c2_bottom_right, const RGB &c3_top_right) const;

    void Paint2DQuadVGradient(GraphicsEngine &graphics_engine, const Geometry &g, RGB TopColor,
                              RGB BottomColor) const;

    void Paint2DQuadHGradient(GraphicsEngine &graphics_engine, const Geometry &g, RGB LeftColor,
                              RGB RightColor) const;

    void Paint2DQuadWireframe(GraphicsEngine &graphics_engine, const Geometry &g, RGB c0) const;
    void Paint2DQuadWireframe(GraphicsEngine &graphics_engine, const Geometry &g, RGB c_top_left,
                              RGB c_bottom_left, RGB c_bottom_right, RGB c_top_right) const;

    void Paint2DQuadWireframe(GraphicsEngine &graphics_engine, int x, int y, int width, int height,
                              RGB c0) const;
    void Paint2DQuadWireframe(GraphicsEngine &graphics_engine, int x, int y, int width, int height,
                              RGB c_top_left, RGB c_bottom_left, RGB c_bottom_right,
                              RGB c_top_right) const;

    void Draw2DTriangleColor(GraphicsEngine &graphics_engine, int x0, int y0, int x1, int y1,
                             int x2, int y2, RGB c0);
    void Draw2DTriangleColor(GraphicsEngine &graphics_engine, int x0, int y0, int x1, int y1,
                             int x2, int y2, RGB c0, RGB c1, RGB c2);

    void Draw2DLine(GraphicsEngine &graphics_engine, int x0, int y0, int x1, int y1, RGB c0) const;
    void Draw2DLine(GraphicsEngine &graphics_engine, int x0, int y0, int x1, int y1, RGB c0,
                    RGB c1) const;

    void PaintShape(GraphicsEngine &graphics_engine, const Geometry &geo, const RGB &c0,
                    UXStyleImageRef style, bool WriteAlpha = true) const;
    void PaintShapeCorner(GraphicsEngine &graphics_engine, const Geometry &geo, const RGB &c0,
                          UXStyleImageRef style, long corners, bool WriteAlpha = true) const;
    void PaintShapeROP(GraphicsEngine &graphics_engine, const Geometry &geo, const RGB &c0,
                       UXStyleImageRef style, bool WriteAlpha = true,
                       const ROPConfig &ROP = ROPConfig::Default) const;
    void PaintShapeCornerROP(GraphicsEngine &graphics_engine, const Geometry &geo, const RGB &c0,
                             UXStyleImageRef style, long corners, bool WriteAlpha = true,
                             const ROPConfig &ROP = ROPConfig::Default) const;

    void PaintTextureShape(GraphicsEngine &graphics_engine, const Geometry &geo,
                           UXStyleImageRef style) const;
    void PaintTextureShape(GraphicsEngine &graphics_engine, const Geometry &geo,
                           IOpenGLBaseTexture *Texture, int border_left, int border_right,
                           int border_top, int border_bottom, bool draw_borders_only,
                           bool premultiply = true) const;

    void PaintCheckBox(GraphicsEngine &graphics_engine, const Geometry &geo,
                       const InteractState &interaction_state, RGB check_mark_color = RGB{0x0},
                       RGB check_box_color = RGB{0x0});

    void PaintRadioButton(GraphicsEngine &graphics_engine, const Geometry &geo,
                          const InteractState &interaction_state, RGB check_mark_color = RGB{0x0},
                          RGB check_box_color = RGB{0x0});

    void PaintHorizontalGradientQuad(GraphicsEngine &graphics_engine, const Geometry &geo,
                                     int num_color, float *percentage_array, RGB *color_array);

    public:
    void PushColorLayer(GraphicsEngine &graphics_engine, const Geometry &geo, RGB color,
                        bool WriteAlpha = false, const ROPConfig &ROP = ROPConfig::Default);

    void PushShapeLayer(GraphicsEngine &graphics_engine, Geometry geo, UXStyleImageRef imageStyle,
                        const RGB &color, unsigned long Corners = eAllCorners,
                        bool WriteAlpha = false, const ROPConfig &ROP = ROPConfig::Default);

    void PushSliceScaledTextureLayer(GraphicsEngine &graphics_engine, Geometry geo,
                                     UXStyleImageRef imageStyle, const RGB &color,
                                     unsigned long Corners = eAllCorners, bool WriteAlpha = false,
                                     const ROPConfig &ROP = ROPConfig::Default);

    void PushTextureLayer(GraphicsEngine &graphics_engine, Geometry geo,
                          std::shared_ptr<IOpenGLBaseTexture> DeviceTexture,
                          TexCoordXForm texxform, const RGB &color, bool WriteAlpha = false,
                          const ROPConfig &ROP = ROPConfig::Default);

    void PushColorizeTextureLayer(GraphicsEngine &graphics_engine, Geometry geo,
                                  std::shared_ptr<IOpenGLBaseTexture> DeviceTexture,
                                  TexCoordXForm texxform, const RGB &color, bool WriteAlpha,
                                  const ROPConfig &ROP, const RGB &blend_color,
                                  LayerBlendMode layer_blend_mode);

    void PushDrawColorLayer(GraphicsEngine &graphics_engine, const Geometry &geo, RGB color,
                            bool WriteAlpha = false, const ROPConfig &ROP = ROPConfig::Default);

    void PushDrawShapeLayer(GraphicsEngine &graphics_engine, Geometry geo,
                            UXStyleImageRef imageStyle, const RGB &color,
                            unsigned long Corners = eAllCorners, bool WriteAlpha = false,
                            const ROPConfig &ROP = ROPConfig::Default);

    void PushDrawSliceScaledTextureLayer(GraphicsEngine &graphics_engine, Geometry geo,
                                         UXStyleImageRef imageStyle, const RGB &color,
                                         unsigned long Corners = eAllCorners,
                                         bool WriteAlpha       = false,
                                         const ROPConfig &ROP  = ROPConfig::Default);

    void PushDrawTextureLayer(GraphicsEngine &graphics_engine, Geometry geo,
                              std::shared_ptr<IOpenGLBaseTexture> DeviceTexture,
                              TexCoordXForm texxform, const RGB &color, bool WriteAlpha = false,
                              const ROPConfig &ROP = ROPConfig::Default);

    void PushDrawColorizeTextureLayer(GraphicsEngine &graphics_engine, Geometry geo,
                                      std::shared_ptr<IOpenGLBaseTexture> DeviceTexture,
                                      TexCoordXForm texxform, const RGB &color, bool WriteAlpha,
                                      const ROPConfig &ROP, const RGB &blend_color,
                                      LayerBlendMode layer_blend_mode);

    void PushCompositionLayer(GraphicsEngine &graphics_engine, Geometry geo,
                              std::shared_ptr<IOpenGLBaseTexture> texture0,
                              TexCoordXForm texxform0, const RGB &color0,
                              std::shared_ptr<IOpenGLBaseTexture> texture1,
                              TexCoordXForm texxform1, const RGB &color1,
                              LayerBlendMode layer_blend_mode, bool WriteAlpha,
                              const ROPConfig &ROP);

    void PushDrawCompositionLayer(GraphicsEngine &graphics_engine, Geometry geo,
                                  std::shared_ptr<IOpenGLBaseTexture> texture0,
                                  TexCoordXForm texxform0, const RGB &color0,
                                  std::shared_ptr<IOpenGLBaseTexture> texture1,
                                  TexCoordXForm texxform1, const RGB &color1,
                                  LayerBlendMode layer_blend_mode, bool WriteAlpha,
                                  const ROPConfig &ROP);

    void PushCompositionLayer(GraphicsEngine &graphics_engine, Geometry geo,
                              std::shared_ptr<IOpenGLBaseTexture> texture0,
                              TexCoordXForm texxform0, const RGB &color0, const RGB &blend_color,
                              LayerBlendMode layer_blend_mode, bool WriteAlpha,
                              const ROPConfig &ROP);

    void PushDrawCompositionLayer(GraphicsEngine &graphics_engine, Geometry geo,
                                  std::shared_ptr<IOpenGLBaseTexture> texture0,
                                  TexCoordXForm texxform0, const RGB &color0,
                                  const RGB &blend_color, LayerBlendMode layer_blend_mode,
                                  bool WriteAlpha, const ROPConfig &ROP);

    void PushCompositionLayer(GraphicsEngine &graphics_engine, Geometry geo, const RGB &base_color,
                              std::shared_ptr<IOpenGLBaseTexture> texture0,
                              TexCoordXForm texxform0, const RGB &color0,
                              LayerBlendMode layer_blend_mode, bool WriteAlpha,
                              const ROPConfig &ROP);

    void PushDrawCompositionLayer(GraphicsEngine &graphics_engine, Geometry geo,
                                  const RGB &base_color,
                                  std::shared_ptr<IOpenGLBaseTexture> texture0,
                                  TexCoordXForm texxform0, const RGB &color0,
                                  LayerBlendMode layer_blend_mode, bool WriteAlpha,
                                  const ROPConfig &ROP);

    void PushLayer(GraphicsEngine &graphics_engine, const Geometry &geo,
                   AbstractPaintLayer *layer);
    void PushDrawLayer(GraphicsEngine &graphics_engine, const Geometry &geo,
                       AbstractPaintLayer *layer);

    void RenderSinglePaintLayer(GraphicsEngine &graphics_engine, Geometry geo,
                                AbstractPaintLayer *paint_layer);

    void PopBackground(int level = 1);

    void PopPaintLayer(int level = 1);

    void EmptyBackgroundStack();

    void EmptyActivePaintLayerStack();

    void PaintBackground(GraphicsEngine &graphics_engine, const Geometry &geo);

    void PaintActivePaintLayerStack(GraphicsEngine &graphics_engine, const Geometry &geo);

    void PaintAllLayerStack(GraphicsEngine &graphics_engine, const Geometry &geo);

    void PushBackgroundStack();

    void PushPaintLayerStack();

    void PopBackgroundStack();

    void PopPaintLayerStack();

    private:
    void EmptyPushedPaintLayerStack();
    std::list<AbstractPaintLayer *> active_paint_layer_stack_;
    std::list<std::list<AbstractPaintLayer *> > pushed_paint_layer_stack_;

    WindowThread *window_thread_;
};

class PushBackgroundScope
{
    public:
    PushBackgroundScope(BasePainter &painter, GraphicsEngine &graphics_engine, const Geometry &geo,
                        UXStyleImageRef image_style, bool PushAndDraw = false)
        : m_painter(painter)
    {
        if (PushAndDraw)
            m_painter.PushDrawShapeLayer(graphics_engine, geo, image_style, color::White,
                                         eAllCorners);
        else
            m_painter.PushShapeLayer(graphics_engine, geo, image_style, color::White, eAllCorners);
    }

    ~PushBackgroundScope() = default;

    private:
    BasePainter &m_painter;
};

class PushShapeBackgroundScope
{
    public:
    PushShapeBackgroundScope(BasePainter &painter, GraphicsEngine &graphics_engine,
                             const Geometry &geo, UXStyleImageRef image_style, const RGB &color,
                             bool PushAndDraw = false, bool WriteAlpha = false,
                             const ROPConfig &ROP = ROPConfig::Default)
        : m_painter(painter)
    {
        if (PushAndDraw)
            m_painter.PushDrawShapeLayer(graphics_engine, geo, image_style, color, eAllCorners,
                                         WriteAlpha, ROP);
        else
            m_painter.PushShapeLayer(graphics_engine, geo, image_style, color, eAllCorners,
                                     WriteAlpha, ROP);
    }
    ~PushShapeBackgroundScope() { m_painter.PopBackground(); }

    private:
    BasePainter &m_painter;
};

class PushShapeCornerBackgroundScope
{
    public:
    PushShapeCornerBackgroundScope(BasePainter &painter, GraphicsEngine &graphics_engine,
                                   const Geometry &geo, UXStyleImageRef image_style,
                                   const RGB &color, long corners, bool PushAndDraw = false,
                                   bool WriteAlpha      = false,
                                   const ROPConfig &ROP = ROPConfig::Default)
        : m_painter(painter)
    {
        if (PushAndDraw)
            m_painter.PushDrawShapeLayer(graphics_engine, geo, image_style, color, corners,
                                         WriteAlpha, ROP);
        else
            m_painter.PushShapeLayer(graphics_engine, geo, image_style, color, corners, WriteAlpha,
                                     ROP);
    }
    ~PushShapeCornerBackgroundScope() { m_painter.PopBackground(); }

    private:
    BasePainter &m_painter;
};

class PushColorBackgroundScope
{
    public:
    PushColorBackgroundScope(BasePainter &painter, GraphicsEngine &graphics_engine,
                             const Geometry &geo, const RGB &color, bool PushAndDraw = false,
                             bool WriteAlpha = false, const ROPConfig &ROP = ROPConfig::Default)
        : m_painter(painter)
    {
        if (PushAndDraw)
            m_painter.PushDrawColorLayer(graphics_engine, geo, color, WriteAlpha, ROP);
        else
            m_painter.PushColorLayer(graphics_engine, geo, color, WriteAlpha, ROP);
    }

    ~PushColorBackgroundScope() { m_painter.PopBackground(); }

    private:
    BasePainter &m_painter;
};

}

#endif
