

#include "TextureArea.h"
#include <epoxy/gl.h>
#include <epoxy/gl_generated.h>

namespace nux
{
(TextureArea);

TextureArea::TextureArea()) : View()
{
    mouse_down.connect(sigc::mem_fun(this, &TextureArea::RecvMouseDown));
    mouse_up.connect(sigc::mem_fun(this, &TextureArea::RecvMouseUp));
    mouse_enter.connect(sigc::mem_fun(this, &TextureArea::RecvMouseEnter));
    mouse_leave.connect(sigc::mem_fun(this, &TextureArea::RecvMouseLeave));
    mouse_click.connect(sigc::mem_fun(this, &TextureArea::RecvMouseClick));
    mouse_drag.connect(sigc::mem_fun(this, &TextureArea::RecvMouseDrag));

    paint_layer_ = new ColorLayer(nux::color::Black);
    rotation_2d_.Identity();
}

TextureArea::~TextureArea()
{
    if (paint_layer_)
        delete paint_layer_;
}

void TextureArea::Draw(GraphicsEngine &graphics_engine, bool )
{

    graphics_engine.PushModelViewMatrix(Matrix4::TRANSLATE(-GetBaseX() - GetBaseWidth() / 2,
                                                           -GetBaseY() - GetBaseHeight() / 2, 0));
    graphics_engine.PushModelViewMatrix(Get2DRotation());
    graphics_engine.PushModelViewMatrix(
        Matrix4::TRANSLATE(GetBaseX() + GetBaseWidth() / 2, GetBaseY() + GetBaseHeight() / 2, 0));





    if (paint_layer_) {
        paint_layer_->SetGeometry(GetGeometry());
        GetPainter().RenderSinglePaintLayer(graphics_engine, GetGeometry(), paint_layer_);
    }

    graphics_engine.PopModelViewMatrix();
    graphics_engine.PopModelViewMatrix();
    graphics_engine.PopModelViewMatrix();
}

void TextureArea::DrawContent(GraphicsEngine & , bool ) {}

void TextureArea::SetTexture(IOpenGLBaseTexture *texture)
{
    if ((texture) == nullptr)
        return;
    delete paint_layer_;

    TexCoordXForm texxform;
    texxform.SetTexCoordType(TexCoordXForm::OFFSET_COORD);
    texxform.SetWrap(TEXWRAP_REPEAT, TEXWRAP_REPEAT);
    paint_layer_ = new TextureLayer(texture->GetDeviceTexture(), texxform, color::White);
}

void TextureArea::SetColor(const RGB &color)
{
    delete paint_layer_;
    paint_layer_ = new ColorLayer(color);
}

void TextureArea::LoadImageFile(const std::string &filename)
{
    if (paint_layer_) {
        delete paint_layer_;
        paint_layer_ = nullptr;
    }

    IOpenGLBaseTexture *texture = LoadTextureFromFile(filename);

    if (texture) {
        TexCoordXForm texxform;
        ROPConfig rop;
        rop.Blend    = true;
        rop.SrcBlend = GL_SRC_ALPHA;
        rop.DstBlend = GL_ONE_MINUS_SRC_ALPHA;

        paint_layer_
            = new TextureLayer(texture->GetDeviceTexture(), texxform, color::White, true, rop);
        texture->
    } else {
        paint_layer_ = new ColorLayer(nux::color::Black);
    }
}

void TextureArea::SetPaintLayer(AbstractPaintLayer *layer)
{
    delete (paint_layer_);
    paint_layer_ = layer->Clone();
}

AbstractPaintLayer *TextureArea::GetPaintLayer() const
{
    if (paint_layer_ == nullptr)
        return nullptr;
    return paint_layer_->Clone();
}








void TextureArea::RecvMouseDown(int x, int y, long , long )
{ sigMouseDown.emit(x, y); }

void TextureArea::RecvMouseClick(int , int , long ,
                                 long )
{
}

void TextureArea::RecvMouseUp(int , int , long ,
                              long )
{
}

void TextureArea::RecvMouseEnter(int , int , long ,
                                 long )
{
}

void TextureArea::RecvMouseLeave(int , int , long ,
                                 long )
{
}

void TextureArea::RecvMouseDrag(int x, int y, int , int ,
                                unsigned long , unsigned long )
{ sigMouseDrag.emit(x, y); }

void TextureArea::Set2DRotation(float angle) { rotation_2d_.Rotate_z(angle); }

Matrix4 TextureArea::Get2DRotation() const { return rotation_2d_; }
}
