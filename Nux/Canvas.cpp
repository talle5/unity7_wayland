

#include "Canvas.h"

namespace nux
{
Canvas::Canvas() : View()
{
    _surface     = nullptr;
    _cr          = nullptr;
    _last_width  = 0;
    _last_height = 0;
    _invalid     = true;
    _texture     = nullptr;
}

Canvas::~Canvas()
{
    cairo_surface_destroy(_surface);
    cairo_destroy(_cr);
    _texture->
}

void Canvas::Recreate()
{
    if (_surface)
        cairo_surface_destroy(_surface);

    if (_cr)
        cairo_destroy(_cr);

    if (_last_width < 1 || _last_height < 1) {
        g_debug("Width or height of view invalid!");
        return;
    }

    _surface = cairo_image_surface_create(CAIRO_FORMAT_ARGB32, _last_width, _last_height);

    if (cairo_surface_status(_surface) != CAIRO_STATUS_SUCCESS) {
        g_debug("Could not create image-surface!");
        return;
    }

    _cr = cairo_create(_surface);
    if (cairo_status(_cr) != CAIRO_STATUS_SUCCESS) {
        cairo_surface_destroy(_surface);
        g_debug("Could not create cairo-context!");
        return;
    }

    cairo_set_operator(_cr, CAIRO_OPERATOR_CLEAR);
    cairo_paint(_cr);
    _invalid = false;
}

NBitmapData *Canvas::GetBitmap()
{
    if (_last_width < 1 || _last_height < 1) {
        g_debug("Width or height invalid!");
        return nullptr;
    }

    GLenum bitmap_format      = BITFMT_B8G8R8A8;
    NTextureData *bitmap_data = new NTextureData(bitmap_format, _last_width, _last_height, 1);
    unsigned char *ptr        = cairo_image_surface_get_data(_surface);
    int stride                = cairo_image_surface_get_stride(_surface);

    if (ptr == nullptr || stride == 0) {
        g_debug("Invalid surface!");

        delete bitmap_data;
        return nullptr;
    }

    for (int j = 0; j < _last_height; j++) {
        std::memcpy(bitmap_data->GetSurface(0).GetPtrRawData()
                        + j * bitmap_data->GetSurface(0).GetPitch(),
                    (const void *)(&ptr[j * stride]),
                    _last_width * GPixelFormats[bitmap_format].NumComponents);
    }

    return bitmap_data;
}

cairo_surface_t *Canvas::GetCairoSurface() { return _surface; }

cairo_t *Canvas::GetCairoContext() { return _cr; }

int Canvas::GetLastWidth() { return _last_width; }

int Canvas::GetLastHeight() { return _last_height; }




void Canvas::Paint()
{
    cairo_t *cr = GetCairoContext();

    if (cairo_status(cr) != CAIRO_STATUS_SUCCESS)
        return;

    cairo_scale(cr, 1.0, 1.0);
    cairo_set_operator(cr, CAIRO_OPERATOR_OVER);
    cairo_rectangle(cr, 0.0f, 0.0f, static_cast<double>(GetLastWidth()), static_cast<double>(GetLastHeight()));
    cairo_set_source_rgba(cr, 1.0f, 0.0f, 0.0f, 1.0f);
    cairo_fill_preserve(cr);
    cairo_set_source_rgba(cr, 1.0f, 1.0f, 1.0f, 1.0f);
    cairo_stroke(cr);

}

void Canvas::Draw(GraphicsEngine &graphics_engine, bool )
{
    Geometry geom = GetGeometry();


    if (_invalid || _last_width != geom.width || _last_height != geom.height) {
        _last_width  = geom.width;
        _last_height = geom.height;
        Recreate();
        Paint();
        NBitmapData *bitmap = GetBitmap();
        if (_texture)
            _texture->_texture
                = nux::GraphicsEngine::GetInstance().GetGpuDevice()->CreateSystemCapableTexture();
        _texture->Update(bitmap);
        delete bitmap;
    }


    graphics_engine.PushClippingRectangle(geom);

    (*nux::GraphicsEngine::GetInstance().GetGraphicsEngine()).GetRenderStates().SetBlend(false);

    TexCoordXForm texxform;
    texxform.SetWrap(TEXWRAP_CLAMP, TEXWRAP_CLAMP);
    texxform.SetTexCoordType(TexCoordXForm::OFFSET_COORD);

    graphics_engine.QRP_1Tex(geom.x, geom.y, geom.width, geom.height, _texture->GetDeviceTexture(),
                             texxform, RGBA(1.0f, 1.0f, 1.0f, 1.0f));

    graphics_engine.PopClippingRectangle();
}

void Canvas::DrawContent(GraphicsEngine & , bool ) {}

void Canvas::Invalidate() { _invalid = true; }

void Canvas::PreLayoutManagement() { View::PreLayoutManagement(); }

long Canvas::PostLayoutManagement(long layoutResult)
{
    long result = View::PostLayoutManagement(layoutResult);

    return result;
}
}
