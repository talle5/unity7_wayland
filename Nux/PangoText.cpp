#include "/home/talles/Documentos/code/c++/unity/NuxCore/Rect.h"
#include "Area.h"



#include "cairo/cairo.h"
#include "pango/pango.h"
#include "pango/pangocairo.h"
#include <cstring>
#include <string>

#include "PangoText.h"

namespace nux
{
PangoText::PangoText(const char *text) : View()
{
    _pango_font_map  = pango_ft2_font_map_new();
    _pango_context   = pango_font_map_create_context(PANGO_FONT_MAP(_pango_font_map));
    _pango_layout    = pango_layout_new(_pango_context);
    _pango_font_desc = pango_font_description_from_string("Sans, 20");

    _size_match_text = true;
    _textColor       = color::White;
    _texture2D       = 0;

    SetMinimumSize(DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);
    SetText(text);
}

PangoText::~PangoText()
{
    if (_cairoGraphics == nullptr)
        delete (_cairoGraphics);

    if (_texture2D == 0)
        delete (_texture2D);
}

void PangoText::PreLayoutManagement()
{
    int textWidth  = 0;
    int textHeight = 0;

    GetTextExtents("Ubuntu", textWidth, textHeight);

    _pre_layout_width  = GetBaseWidth();
    _pre_layout_height = GetBaseHeight();

    SetBaseSize(textWidth, textHeight);

    if (_texture2D == 0) {
        UpdateTextLayout();
    }

    View::PreLayoutManagement();
}

long PangoText::PostLayoutManagement(long layoutResult)
{


    long result = 0;

    int w = GetBaseWidth();
    int h = GetBaseHeight();

    if (_pre_layout_width < w)
        result |= eLargerWidth;
    else if (_pre_layout_width > w)
        result |= eSmallerWidth;
    else
        result |= eCompliantWidth;

    if (_pre_layout_height < h)
        result |= eLargerHeight;
    else if (_pre_layout_height > h)
        result |= eSmallerHeight;
    else
        result |= eCompliantHeight;

    return result;
}

void PangoText::SetSizeMatchText(bool size_match_text) { _size_match_text = size_match_text; }

bool PangoText::GetSizeMatchText() const { return _size_match_text; }

void PangoText::Draw(GraphicsEngine &gfxContext, bool forceDraw)
{
    Geometry base = GetGeometry();

    gfxContext.PushClippingRectangle(base);

    TexCoordXForm texxform;
    texxform.SetWrap(TEXWRAP_REPEAT, TEXWRAP_REPEAT);
    texxform.SetTexCoordType(TexCoordXForm::OFFSET_COORD);

    gfxContext.GetRenderStates().SetBlend(true, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);

    gfxContext.QRP_1Tex(base.x, base.y, base.width, base.height, _texture2D->GetDeviceTexture(),
                        texxform, _textColor);

    gfxContext.GetRenderStates().SetBlend(false);

    gfxContext.PopClippingRectangle();
}

void PangoText::DrawContent(GraphicsEngine &gfxContext, bool forceDraw) {}

void PangoText::SetText(std::string text)
{
    if (_text != text) {
        _text = text;
        UpdateTextLayout();

        sigTextChanged.emit(this);
    }
}

void PangoText::SetTextColor(RGB textColor)
{
    if (_textColor != textColor) {
        _textColor = textColor;
        sigTextColorChanged.emit(this);
    }
}

void PangoText::GetTextExtents(int &width, int &height)
{ GetTextExtents("Ubuntu", width, height); }

void PangoText::GetTextExtents(const char *font, int &width, int &height)
{
    cairo_surface_t *surface   = nullptr;
    cairo_t *cr                = nullptr;
    PangoLayout *layout        = nullptr;
    PangoFontDescription *desc = nullptr;
    PangoContext *pangoCtx     = nullptr;
    PangoRectangle logRect     = {0, 0, 0, 0};
    int dpi                    = 96;


    if (!font)
        return;

    surface = cairo_image_surface_create(CAIRO_FORMAT_A1, 1, 1);
    cr      = cairo_create(surface);

    CairoFontOptions font_options;

    cairo_font_options_set_antialias(font_options, CAIRO_ANTIALIAS_DEFAULT);
    cairo_font_options_set_subpixel_order(font_options, CAIRO_SUBPIXEL_ORDER_DEFAULT);
    cairo_font_options_set_hint_style(font_options, CAIRO_HINT_STYLE_DEFAULT);
    cairo_font_options_set_hint_metrics(font_options, CAIRO_HINT_METRICS_ON);

    cairo_set_font_options(cr, font_options);

    layout = pango_cairo_create_layout(cr);
    desc   = pango_font_description_from_string(font);
    pango_font_description_set_weight(desc, PANGO_WEIGHT_NORMAL);
    pango_layout_set_font_description(layout, desc);
    pango_layout_set_wrap(layout, PANGO_WRAP_WORD_CHAR);
    pango_layout_set_ellipsize(layout, PANGO_ELLIPSIZE_END);
    pango_layout_set_text(layout, _text.c_str(), -1);

    pangoCtx = pango_layout_get_context(layout);
    pango_cairo_context_set_font_options(pangoCtx, font_options);


    pango_cairo_context_set_resolution(pangoCtx, dpi);

    pango_layout_context_changed(layout);
    pango_layout_get_extents(layout, nullptr, &logRect);

    width  = logRect.width / PANGO_SCALE;
    height = logRect.height / PANGO_SCALE;


    pango_font_description_free(desc);
    g_object_unref(layout);
    cairo_destroy(cr);
    cairo_surface_destroy(surface);
}

void PangoText::DrawText(void *cairo_context, int width, int height, RGB color)
{
    auto *cr = static_cast<cairo_t *>(cairo_context);

    int textWidth              = 0;
    int textHeight             = 0;
    PangoLayout *layout        = nullptr;
    PangoFontDescription *desc = nullptr;
    PangoContext *pangoCtx     = nullptr;
    int dpi                    = 0;

    GetTextExtents("Ubuntu", textWidth, textHeight);

    CairoFontOptions font_options;

    cairo_font_options_set_antialias(font_options, CAIRO_ANTIALIAS_DEFAULT);
    cairo_font_options_set_subpixel_order(font_options, CAIRO_SUBPIXEL_ORDER_DEFAULT);
    cairo_font_options_set_hint_style(font_options, CAIRO_HINT_STYLE_DEFAULT);
    cairo_font_options_set_hint_metrics(font_options, CAIRO_HINT_METRICS_ON);

    cairo_set_font_options(cr, font_options);

    layout = pango_cairo_create_layout(cr);
    desc   = pango_font_description_from_string("Ubuntu");
    pango_layout_set_font_description(layout, desc);

    pango_layout_set_wrap(layout, PANGO_WRAP_WORD_CHAR);
    pango_layout_set_ellipsize(layout, PANGO_ELLIPSIZE_END);
    pango_layout_set_text(layout, _text.c_str(), -1);

    pangoCtx = pango_layout_get_context(layout);
    pango_cairo_context_set_font_options(pangoCtx, font_options);

    pango_cairo_context_set_resolution(pangoCtx, dpi);

    cairo_set_operator(cr, CAIRO_OPERATOR_SOURCE);
    cairo_set_source_rgba(cr, 0.0f, 0.0f, 0.0f, 0.0f);
    cairo_paint(cr);
    cairo_set_source_rgba(cr, color.r, color.g, color.b, color.alpha);

    pango_layout_context_changed(layout);

    cairo_move_to(cr, 0.0f, 0.0f);
    pango_cairo_show_layout(cr, layout);


    pango_font_description_free(desc);
    g_object_unref(layout);
}

void PangoText::UpdateTextLayout()
{
    pango_layout_set_text(_pango_layout, _text.c_str(), -1);


    if (_glyph_text)
        delete (_glyph_text);

    _glyph_text         = nullptr;
    _glyph_length       = 0;
    int max_g           = 0;
    double pango_to_ink = (1.0 / ((double)PANGO_SCALE));

    PangoLayoutIter *pIter = pango_layout_get_iter(_pango_layout);
    do {











        PangoLayoutLine *pLine = pango_layout_iter_get_line(pIter);
        int plOffset           = pLine->start_index;
        PangoRectangle ink_r;
        PangoRectangle log_r;

        pango_layout_iter_get_line_extents(pIter, &ink_r, &log_r);
        double plY   = (1.0 / ((double)PANGO_SCALE))
                       * ((double)log_r.y);
        double plX   = (1.0 / ((double)PANGO_SCALE)) * ((double)log_r.x);
        GSList *curR = pLine->runs;


        while (curR) {






























            PangoLayoutRun *pRun = (PangoLayoutRun *)curR->data;
            int prOffset         = pRun->item->offset;

            if (pRun) {

                int o_g_l = _glyph_length;
                for (int i = 0; i < pRun->glyphs->num_glyphs; i++) {


                    if (_glyph_length >= max_g) {
                        max_g             = 2 * _glyph_length + 1;
                        auto *temp = new pango_glyph[max_g + 1];
                        if (_glyph_length == 0) {
                            _glyph_text = temp;
                        } else {
                            std::memcpy(temp, _glyph_text, _glyph_length * sizeof(pango_glyph));
                            delete _glyph_text;
                            _glyph_text = temp;
                        }
                    }


                    _glyph_text[_glyph_length].font = pRun->item->analysis.font;
                    _glyph_text[_glyph_length].gl   = pRun->glyphs->glyphs[i].glyph;
                    _glyph_text[_glyph_length].uni_st
                        = plOffset + prOffset + pRun->glyphs->log_clusters[i];


                    if (pRun->item->analysis.level == 1) {

                        if (i < pRun->glyphs->num_glyphs - 1) {
                            _glyph_text[_glyph_length + 1].uni_en
                                = _glyph_text[_glyph_length].uni_st;
                        }
                        _glyph_text[_glyph_length].uni_dir = 1;
                        _glyph_text[_glyph_length + 1].uni_dir
                            = 1;


                    } else {

                        if (i > 0) {
                            _glyph_text[_glyph_length - 1].uni_en
                                = _glyph_text[_glyph_length].uni_st;
                        }
                        _glyph_text[_glyph_length].uni_dir     = 0;
                        _glyph_text[_glyph_length + 1].uni_dir = 0;
                    }


                    _glyph_text[_glyph_length].x
                        = plX + pango_to_ink * ((double)pRun->glyphs->glyphs[i].geometry.x_offset);
                    _glyph_text[_glyph_length].y
                        = plY + pango_to_ink * ((double)pRun->glyphs->glyphs[i].geometry.y_offset);

                    plX += pango_to_ink * ((double)pRun->glyphs->glyphs[i].geometry.width);


                    _glyph_text[_glyph_length + 1].x = plX;
                    _glyph_text[_glyph_length + 1].y = plY;
                    _glyph_length++;
                }



                if (pRun->item->analysis.level == 1) {

                    if (_glyph_length > o_g_l)
                        _glyph_text[o_g_l].uni_en = plOffset + prOffset + pRun->item->length;
                } else {
                    if (_glyph_length > 0)
                        _glyph_text[_glyph_length - 1].uni_en
                            = plOffset + prOffset + pRun->item->length;
                }

                _glyph_text[_glyph_length].gl = 0;



                _glyph_text[_glyph_length].uni_st = _glyph_text[_glyph_length].uni_en
                    = plOffset + prOffset + pRun->item->length;
            }
            curR = curR->next;
        }

    } while (pango_layout_iter_next_line(pIter));

    pango_layout_iter_free(pIter);
}

void PangoText::ComputeTextLayout()
{
    PangoLayout *layout        = nullptr;
    PangoFontDescription *desc = nullptr;
    PangoContext *pangoCtx     = nullptr;
    PangoRectangle logRect     = {0, 0, 0, 0};
    int dpi                    = 96;
}
}
