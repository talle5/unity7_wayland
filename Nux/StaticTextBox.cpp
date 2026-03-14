

#include "StaticTextBox.h"
#include "/home/talles/Documentos/code/c++/unity/NuxCore/Rect.h"
#include "AbstractPaintLayer.h"
)
#include "../NuxGraphics/GraphicsEngine.h"

#include "Rect.h"
#include <string>

namespace nux
{
    (StaticTextBox);

    StaticTextBox::StaticTextBox(const char *Caption)
        : View(), m_TextAlignment(eAlignTextLeft), m_bMinimumWidthMatchText(true),
          m_bDrawBackground(false), m_WriteAlpha(true)
    {
        m_BackgroundColor = RGB(0xFF343434);
        m_TextColor       = RGB(1.0f, 1.0f, 1.0f, 1.0f);

        SetMinimumSize(DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);

        SetText(Caption);

        SetGeometry(Geometry(0, 0, 3 * DEFAULT_WIDGET_WIDTH, DEFAULT_WIDGET_HEIGHT));

        m_Background = 0;
    }

    StaticTextBox::~StaticTextBox() { delete m_Background; }

    void StaticTextBox::Draw(GraphicsEngine & graphics_engine, bool)
    {
        Geometry base = GetGeometry();
        {
            graphics_engine.PushClippingRectangle(base);

            if (m_bDrawBackground) {
                GetPainter().PushDrawLayer(graphics_engine, base, m_Background);
                GetPainter().PaintTextLineStatic(graphics_engine, GetFont(), GetGeometry(), m_Text,
                                                 m_TextColor, m_WriteAlpha, m_TextAlignment);
                GetPainter().PopBackground();
            } else {

                GetPainter().PaintTextLineStatic(graphics_engine, GetFont(), GetGeometry(), m_Text,
                                                 m_TextColor, m_WriteAlpha, m_TextAlignment);
            }

            graphics_engine.PopClippingRectangle();
        }
    }

    void StaticTextBox::DrawContent(GraphicsEngine &, bool) {}

    void StaticTextBox::SetText(const char *Caption)
    {
        std::string s(Caption);
        SetText(s);
    }

    void StaticTextBox::SetText(const std::string &Caption)
    {
        m_Text = Caption;

        if (GetMinWidthMatchText())
            AdjustMinWidthToMatchText();
    }

    void StaticTextBox::SetMinWidthMatchText(bool b)
    {
        m_bMinimumWidthMatchText = b;

        if (m_bMinimumWidthMatchText)
            AdjustMinWidthToMatchText();
    }

    bool StaticTextBox::GetMinWidthMatchText() const { return m_bMinimumWidthMatchText; }

    void StaticTextBox::AdjustMinWidthToMatchText()
    {
        if (m_Text.size() == 0)
            return;

        SetMinimumWidth(GetFont()->GetStringWidth(m_Text));
    }

    void StaticTextBox::SetFont(std::shared_ptr<FontTexture> Font)
    {
        View::SetFont(Font);

        if (GetMinWidthMatchText())
            AdjustMinWidthToMatchText();
    }

    void StaticTextBox::SetBackground(AbstractPaintLayer * layer)
    {
        delete m_Background;
        m_Background = layer->Clone();
    }

    bool StaticTextBox::AcceptKeyNavFocus() { return false; }
}
