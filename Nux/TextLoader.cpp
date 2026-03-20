


#include "TextLoader.h"

#include "ImageSurface.h"


#include "Size.h"

#include <cairo/cairo.h>
#include <cmath>
#include <glib-object.h>
#include <pango/pango-font.h>
#include <pango/pango-layout.h>
#include <pango/pango-types.h>
#include <pango/pangocairo.h>
#include <sstream>
#include <string>

namespace nux
{

struct TextLoader::Impl {
    Impl(TextLoader *parent);
    ~Impl();

    void RasterizeText(void *cairo_context, RGB color);
    Size ComputeTextSize();
    std::string GetPangoFontName();

    TextLoader *parent_;
    float padding_x_{0};
    float padding_y_{0};
};

TextLoader::Impl::Impl(TextLoader *parent) : parent_(parent) {}

TextLoader::Impl::~Impl() = default;

std::string TextLoader::Impl::GetPangoFontName()
{
    std::ostringstream os;
    os << parent_->font_name() << " " << parent_->font_size();
    return std::string(os.str());
}

Size TextLoader::Impl::ComputeTextSize()
{
    cairo_surface_t *pango_surface  = nullptr;
    cairo_t *cairo_ctx              = nullptr;
    PangoLayout *pango_layout       = nullptr;
    PangoFontDescription *font_desc = nullptr;
    PangoContext *pango_ctx         = nullptr;
    PangoRectangle ink_rect         = {0, 0, 0, 0};
    PangoRectangle logical_rect     = {0, 0, 0, 0};
    int dpi                         = 96;

    std::string pango_font_name = GetPangoFontName();


    pango_surface = cairo_image_surface_create(CAIRO_FORMAT_A1, 1, 1);


    cairo_ctx = cairo_create(pango_surface);


    pango_layout = pango_cairo_create_layout(cairo_ctx);
    {
        pango_layout_set_wrap(pango_layout, PANGO_WRAP_WORD_CHAR);
        pango_layout_set_ellipsize(pango_layout, PANGO_ELLIPSIZE_END);
        pango_layout_set_markup(pango_layout, parent_->text().c_str(), -1);
        pango_layout_set_height(pango_layout, -parent_->lines());



        pango_layout_set_width(pango_layout, parent_->width * PANGO_SCALE);
    }


    font_desc = pango_font_description_from_string(pango_font_name.c_str());
    {
        pango_font_description_set_weight(font_desc, PANGO_WEIGHT_NORMAL);
        pango_layout_set_font_description(pango_layout, font_desc);
    }


    pango_ctx = pango_layout_get_context(pango_layout);


    CairoFontOptions font_options;
    {
        cairo_font_options_set_antialias(font_options, CAIRO_ANTIALIAS_DEFAULT);
        cairo_font_options_set_subpixel_order(font_options, CAIRO_SUBPIXEL_ORDER_DEFAULT);
        cairo_font_options_set_hint_style(font_options, CAIRO_HINT_STYLE_DEFAULT);
        cairo_font_options_set_hint_metrics(font_options, CAIRO_HINT_METRICS_ON);
        cairo_set_font_options(cairo_ctx, font_options);

        pango_cairo_context_set_font_options(pango_ctx, font_options);
    }


    pango_cairo_context_set_resolution(pango_ctx, dpi);

    pango_layout_context_changed(pango_layout);
    pango_layout_get_extents(pango_layout, &ink_rect, &logical_rect);

    int text_width  = std::ceil((float)logical_rect.width / PANGO_SCALE);
    int text_height = std::ceil((float)logical_rect.height / PANGO_SCALE);

    padding_x_ = text_width - logical_rect.width / PANGO_SCALE;
    padding_y_ = text_height - logical_rect.height / PANGO_SCALE;

    text_width = std::min<int>(text_width, parent_->width());


    pango_font_description_free(font_desc);
    g_object_unref(pango_layout);
    cairo_destroy(cairo_ctx);
    cairo_surface_destroy(pango_surface);

    return Size(text_width, text_height);
}

void TextLoader::Impl::RasterizeText(void *cairo_context, RGB )
{
    auto *cairo_ctx = static_cast<cairo_t *>(cairo_context);

    PangoLayout *pango_layout       = nullptr;
    PangoFontDescription *font_desc = nullptr;
    PangoContext *pango_ctx         = nullptr;
    int dpi                         = 96;


    pango_layout = pango_cairo_create_layout(cairo_ctx);
    {
        pango_layout_set_wrap(pango_layout, PANGO_WRAP_WORD_CHAR);
        pango_layout_set_ellipsize(pango_layout, PANGO_ELLIPSIZE_END);
        pango_layout_set_alignment(pango_layout, (PangoAlignment)parent_->alignment());
        pango_layout_set_markup(pango_layout, parent_->text().c_str(), -1);
        pango_layout_set_height(pango_layout, -parent_->lines());



        pango_layout_set_width(pango_layout, parent_->width * PANGO_SCALE);
    }


    font_desc = pango_font_description_from_string(GetPangoFontName().c_str());
    {
        pango_font_description_set_weight(font_desc, PANGO_WEIGHT_NORMAL);
        pango_layout_set_font_description(pango_layout, font_desc);
    }


    pango_ctx = pango_layout_get_context(pango_layout);


    CairoFontOptions font_options;
    {
        cairo_font_options_set_antialias(font_options, CAIRO_ANTIALIAS_DEFAULT);
        cairo_font_options_set_subpixel_order(font_options, CAIRO_SUBPIXEL_ORDER_DEFAULT);
        cairo_font_options_set_hint_style(font_options, CAIRO_HINT_STYLE_DEFAULT);
        cairo_font_options_set_hint_metrics(font_options, CAIRO_HINT_METRICS_ON);
        cairo_set_font_options(cairo_ctx, font_options);

        pango_cairo_context_set_font_options(pango_ctx, font_options);
    }

    pango_cairo_context_set_resolution(pango_ctx, dpi);

    cairo_set_source_rgba(cairo_ctx, 1.0, 1.0, 1.0, 1.0);

    pango_layout_context_changed(pango_layout);

    cairo_move_to(cairo_ctx, padding_x_, padding_y_);
    pango_cairo_show_layout(cairo_ctx, pango_layout);


    pango_font_description_free(font_desc);
    g_object_unref(pango_layout);
}

TextLoader::TextLoader()
    : alignment(TextAlignment::ALIGN_CENTER), font_name("Ubuntu"), font_size(10), width(-1),
      minimum_width(0), lines(1), pimpl(new TextLoader::Impl(this))
{
}

TextLoader::~TextLoader() { delete pimpl; }

std::shared_ptr<IOpenGLBaseTexture> TextLoader::CreateTexture()
{
    std::shared_ptr<IOpenGLBaseTexture> result;
    Size sz = pimpl->ComputeTextSize();

    if (sz.width == 0 || sz.height == 0)
        return result;

    CairoGraphics *cairo_graphics = new CairoGraphics(
        CAIRO_FORMAT_ARGB32, std::max<int>(sz.width, minimum_width()), sz.height);
    cairo_t *cairo_ctx = cairo_graphics->GetContext();
    cairo_set_operator(cairo_ctx, CAIRO_OPERATOR_CLEAR);
    cairo_paint(cairo_ctx);
    cairo_set_operator(cairo_ctx, CAIRO_OPERATOR_OVER);

    pimpl->RasterizeText(cairo_ctx, color);

    NBitmapData *bitmap = cairo_graphics->GetBitmap();




    IOpenGLBaseTexture *rasterized_text_texture = nullptr;

    rasterized_text_texture = nux::GraphicsEngine::GetInstance().GetGpuDevice()->CreateSystemCapableTexture();
    rasterized_text_texture->Update(bitmap);

    result = rasterized_text_texture;
    rasterized_text_texture = nullptr;

    delete bitmap;
    cairo_destroy(cairo_ctx);
    delete cairo_graphics;
    cairo_graphics = nullptr;

    return result;
}

}
