

#ifndef UREAREA_H
#define UREAREA_H

#include "NuxGraphics/GraphicsEngine.h"

namespace nux
{

class TextureArea : public View
{

    public:
    TextureArea();
    ~TextureArea() override;

    void SetTexture(IOpenGLBaseTexture *texture);

    void SetColor(const RGB &color);

    void SetPaintLayer(AbstractPaintLayer *layer);

    void LoadImageFile(const std::string &filename);

    [[nodiscard]] AbstractPaintLayer *GetPaintLayer() const;

    void Set2DRotation(float angle);

    [[nodiscard]] Matrix4 Get2DRotation() const;

    nux::SimpleSignal<void(int(int))> sigMouseDown;

    nux::SimpleSignal<void(int(int))> sigMouseDrag;

    protected:
    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;

    void RecvMouseDown(int x, int y, long button_flags, long key_flags);
    void RecvMouseUp(int x, int y, long button_flags, long key_flags);
    void RecvMouseEnter(int x, int y, long button_flags, long key_flags);
    void RecvMouseLeave(int x, int y, long button_flags, long key_flags);
    void RecvMouseClick(int x, int y, long button_flags, long key_flags);
    void RecvMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                       unsigned long key_flags);

    private:
    AbstractPaintLayer *paint_layer_;

    Matrix4 rotation_2d_;
};

using Image = TextureArea;
}

#endif
