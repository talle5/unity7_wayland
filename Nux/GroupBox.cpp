

#include "GroupBox.h"
#include "/home/talles/Documentos/code/c++/unity/NuxCore/Rect.h"
#include "Area.h"
)
#include "../NuxGraphics/GraphicsEngine.h"
#include "Layout.h"

#include "Rect.h"
#include <cstring>

namespace nux
{

    GroupBox::GroupBox(const char *) : View()
    {
        m_CaptionArea.SetMinimumSize(DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);
        m_CaptionArea.SetBaseSize(DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);

        SetMinimumSize(DEFAULT_WIDGET_WIDTH + 5, PRACTICAL_WIDGET_HEIGHT + 5);
        SetBaseSize(DEFAULT_WIDGET_WIDTH + 5, 2 * PRACTICAL_WIDGET_HEIGHT);
        SetCaption("");
    }

    GroupBox::~GroupBox() {}

    void GroupBox::Draw(GraphicsEngine & graphics_engine, bool)
    {
        graphics_engine.PushClippingRectangle(GetGeometry());

        Geometry wireborder_geo = GetGeometry();

        wireborder_geo.OffsetPosition(0, 10);
        wireborder_geo.OffsetSize(0, -10);
        GetPainter().PaintTextLineStatic(
            graphics_engine, GetSysBoldFont(), m_CaptionArea.GetGeometry(),
            m_CaptionArea.GetBaseString(), GetTextColor(), true, eAlignTextCenter);

        if (m_layout != nullptr) {
            m_layout->
        }

        graphics_engine.PopClippingRectangle();
    }

    void GroupBox::DrawContent(GraphicsEngine & graphics_engine, bool force_draw)
    {
        graphics_engine.PushClippingRectangle(GetGeometry());

        if (m_layout) {
            graphics_engine.PushClippingRectangle(m_layout->GetGeometry());
            m_layout->ProcessDraw(graphics_engine, force_draw);
            graphics_engine.PopClippingRectangle();
        }

        graphics_engine.PopClippingRectangle();
    }

    bool GroupBox::SetLayout(Layout * layout)
    {
        if (View::SetLayout(layout) == false) {
            return false;
        }

        m_layout = layout;

        return true;
    }

    void GroupBox::PreLayoutManagement()
    {

        if (view_layout_) {
            Geometry layout_geo = GetGeometry();
            layout_geo.OffsetPosition(2, 20);
            layout_geo.OffsetSize(-4, -22);
            view_layout_->SetGeometry(layout_geo);
        }
    }

    long GroupBox::PostLayoutManagement(long)
    {

        long ret         = 0;
        Geometry old_geo = Area::GetGeometry();

        if (view_layout_) {
            Geometry base = view_layout_->GetGeometry();
            base.OffsetPosition(-2, -20);
            base.OffsetSize(4, 22);
            Area::SetGeometry(base);
        }

        Geometry base = GetGeometry();
        m_CaptionArea.SetBaseXY(base.x + 6, base.y);

        if (old_geo.GetWidth() > base.GetWidth())
            ret |= eLargerWidth;
        else if (old_geo.GetWidth() < base.GetWidth())
            ret |= eSmallerWidth;
        else
            ret |= eCompliantWidth;

        if (old_geo.GetHeight() > base.GetHeight())
            ret |= eLargerHeight;
        else if (old_geo.GetHeight() < base.GetHeight())
            ret |= eSmallerHeight;
        else
            ret |= eCompliantHeight;

        return ret;
    }

    void GroupBox::ComputeContentPosition(float offsetX, float offsetY)
    {
        if (view_layout_) {
            view_layout_->SetBaseX(GetBaseX() + 2);
            view_layout_->SetBaseY(GetBaseY() + 20);
            view_layout_->ComputeContentPosition(offsetX, offsetY);
        }

        Geometry base = GetGeometry();
        m_CaptionArea.SetBaseXY(base.x + 6, base.y);
    }

    void GroupBox::SetCaption(const char *name)
    {
        if ((name == nullptr) || strlen(name) == 0) {
            m_CaptionArea.SetBaseString("");
            m_CaptionArea.SetMinimumSize(DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);
            m_CaptionArea.SetBaseSize(DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);
        } else {
            m_CaptionArea.SetBaseString(name);
            m_CaptionArea.SetMinimumSize(4 + GetSysBoldFont()->GetStringWidth(name),
                                         PRACTICAL_WIDGET_HEIGHT);
            m_CaptionArea.SetBaseSize(4 + GetSysBoldFont()->GetStringWidth(name),
                                      PRACTICAL_WIDGET_HEIGHT);
        }
    }

    bool GroupBox::AcceptKeyNavFocus() { return false; }
}
