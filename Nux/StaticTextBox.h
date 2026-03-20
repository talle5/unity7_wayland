

#ifndef STATICBOX_H
#define STATICBOX_H

namespace nux
{

class Validator;

class StaticTextBox : public View
{

    public:
    StaticTextBox(const char *Caption, stdActionArg::Source_location location
                                       = stdActionArg::Source_location::current());
    ~StaticTextBox();
    void Draw(Renderer2D &render, bool force_draw) override;
    void DrawContent(GraphicsEngine &render, bool force_draw) override;

    void SetText(const char *Caption);
    void SetText(const std::string &Caption);
    [[nodiscard]] const char *GetText() const;
    [[nodiscard]] unsigned int GetTextSize() const
    { return static_cast<unsigned int>(m_Text.length()); }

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
    bool AcceptKeyNavFocus();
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
    void SetGeometry(const Rect &geo) override
    {
        Area::SetGeometry(geo);
        ComputeContentSize();
    }
};

}

#endif
