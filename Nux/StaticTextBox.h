

#ifndef STATICBOX_H
#define STATICBOX_H

namespace nux
{

class Validator;

class StaticTextBox : public View
{

    public:
    StaticTextBox(const char *Caption,
                  std::source_location location = std::source_location::current());
    ~StaticTextBox() ;
    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;


    void SetText(const char *Caption);
    void SetText(const std::string &Caption);
    [[nodiscard]] const char *GetText() const;
    [[nodiscard]] unsigned int GetTextSize() const { return static_cast<unsigned int>(m_Text.length()); }



    void SetMinWidthMatchText(bool b);

    [[nodiscard]] bool GetMinWidthMatchText() const;

    void SetTextColor(const RGB &color) { m_TextColor = color; };
    [[nodiscard]] RGB GetTextColor() const { return m_TextColor; };

    void SetTextBackgroundColor(const RGB &color) { m_BackgroundColor = color; }
    [[nodiscard]] RGB GetTextBackgroundColor() const { return m_BackgroundColor; }

    void SetTextAlignment(TextAlignment alignment) { m_TextAlignment = alignment; }
    TextAlignment GetTextAlignment() { return m_TextAlignment; }

    void SetDrawBackground(bool b) { m_bDrawBackground = b; }
    void SetBackground(AbstractPaintLayer *bkg);





    virtual void SetFont(std::shared_ptr<FontTexture> Font);

    protected:
    bool AcceptKeyNavFocus() ;
    void AdjustMinWidthToMatchText();

    std::string m_Text;
    RGB m_TextColor;
    RGB m_BackgroundColor;
    tstring m_temporary_caption;
    Validator *m_validator;
    TextAlignment m_TextAlignment;
    AbstractPaintLayer *m_Background;
    bool m_bMinimumWidthMatchText;
    bool m_bDrawBackground;


    bool m_WriteAlpha;

    public:
    void SetGeometry(const Geometry &geo) override
    {
        Area::SetGeometry(geo);
        ComputeContentSize();
    }
};

}

#endif
