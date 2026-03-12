

#ifndef STATIC_H
#define STATIC_H

#include "NuxCore/Size.h"
#include "View.h"

#define NUX_STATIC__USE_CAIRO

namespace nux
{
class CairoGraphics;


class StaticText : public View
{

    public:


    enum TextAlignment {
        ALIGN_CENTER = 0,
        ALIGN_LEFT,
        ALIGN_RIGHT,
    };

    StaticText(const std::string &text);
    ~StaticText() override;



    void SetSizeMatchText(bool size_match_text);


    [[nodiscard]] bool GetSizeMatchText() const;


    void SetText(const std::string &text);


    [[nodiscard]] std::string GetText() const;



    void SetTextColor(const RGB &text_color) override;



    [[nodiscard]] RGB GetTextColor() const override;



    void SetFontName(const std::string &font_name);



    [[nodiscard]] std::string GetFontName() const;



    void SetFontSize(int size);
    void SetTextPointSize(int size);


    [[nodiscard]] int GetFontSize() const;
    [[nodiscard]] int GetTextPointSize() const;

    void GetTextLayoutSize(int &width, int &height) const;

    [[nodiscard]] Size GetTextLayoutSize() const;



    void SetTextAlignment(TextAlignment alignment);



    [[nodiscard]] TextAlignment GetTextAlignment() const;



    std::shared_ptr<nux::IOpenGLBaseTexture> GetTextTexture();

    sigc::signal<void(StaticText *)> text_changed;

    protected:
    void ApplyMinWidth() override;
    long ComputeContentSize() override;
    void Draw(GraphicsEngine &graphics_engine, bool forceDraw) override;

    int text_width_{0};
    int text_height_{0};

    std::string text_;
    RGB text_color_;

    IOpenGLBaseTexture *rasterized_text_texture_;

    bool size_match_text_;

    int clip_to_width_;

    float font_size_;
    std::string font_name_;
    bool update_text_rendering_;

    std::shared_ptr<nux::IOpenGLBaseTexture> dw_texture_;

    TextAlignment text_alignment_;

    void SetClipping(int clipping);
    [[nodiscard]] int GetClipping() const;

#if defined(NUX_STATIC__USE_DIRECT_WRITE)
    Size ComputeTextSize(bool assign = true, bool with_clipping = true);
    void RasterizeText(RGB color);
    void UpdateTextRendering();

    float layout_left_;
    float layout_top_;
    float dpi_scale_x;
    float dpi_scale_y;

#elif defined(NUX_STATIC__USE_CAIRO)
    float dpy_;
    std::string pango_font_name_;

    Size ComputeTextSize(bool assign = true, bool with_clipping = true);
    void RasterizeText(void *cairo_context, RGB color);
    void UpdateTextRendering();

    CairoGraphics *cairo_graphics_;
#endif

    private:


    void SetMinimumHeight(int h) override {};



    void SetMaximumHeight(int h) override {};



    Size GetTextSizeNoClip();

    float padding_x_;
    float padding_y_;
    Size no_clip_size_;

};

}

#endif
