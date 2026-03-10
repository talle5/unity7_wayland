

#include "Panel.h"

namespace nux
{

Panel::Panel())
    : ScrollView(), m_layout(0)
{
    m_top_border = 0;
    m_border     = 0;
}

Panel::~Panel()
{



    m_layout = nullptr;
}

void Panel::Draw(GraphicsEngine & , bool ) {}

void Panel::DrawContent(GraphicsEngine &graphics_engine, bool force_draw)
{
    graphics_engine.PushClippingRectangle(GetGeometry());

    graphics_engine.PushClippingRectangle(Rect(m_ViewX, m_ViewY, m_ViewWidth, m_ViewHeight));

    if (m_layout) {
        graphics_engine.PushClippingRectangle(m_layout->GetGeometry());
        m_layout->ProcessDraw(graphics_engine, force_draw);
        graphics_engine.PopClippingRectangle();
    }

    graphics_engine.PopClippingRectangle();

    if (m_vertical_scrollbar_enable) {
        _vscrollbar->ProcessDraw(graphics_engine, force_draw);
    }

    if (m_horizontal_scrollbar_enable) {
        _hscrollbar->ProcessDraw(graphics_engine, force_draw);
    }

    graphics_engine.PopClippingRectangle();
}

void Panel::AddWidget(View *ic, int stretchfactor)
{
    if (ic && m_layout) {
        m_layout->AddView(ic, stretchfactor);





        ComputeContentSize();
    }
}

void Panel::AddWidget(std::list<View *> *ViewList)
{
    std::list<View *>::iterator it;

    for (it = ViewList->begin(); it != ViewList->end(); it++) {
        AddWidget((*it));
    }
}

bool Panel::SetLayout(Layout *layout)
{
    if (View::SetLayout(layout) == false) {
        return false;
    }

    m_layout = view_layout_;

    FormatContent();

    return true;
}

void Panel::clearContent() { m_layout->Clear(); }




void Panel::PreLayoutManagement() { ScrollView::PreLayoutManagement(); }




long Panel::PostLayoutManagement(long LayoutResult)
{
    long result = ScrollView::PostLayoutManagement(LayoutResult);
    return result;
}




void Panel::ComputeContentPosition(float offsetX, float offsetY)
{ ScrollView::ComputeContentPosition(offsetX, offsetY); }

void Panel::ScrollLeft(float stepx, int mousedx)
{
    ScrollView::ScrollLeft(stepx, mousedx);
    ComputeContentSize();
}

void Panel::ScrollRight(float stepx, int mousedx)
{
    ScrollView::ScrollRight(stepx, mousedx);
    ComputeContentSize();
}

void Panel::ScrollUp(float stepy, int mousedy)
{
    ScrollView::ScrollUp(stepy, mousedy);
    ComputeContentSize();
}

void Panel::ScrollDown(float stepy, int mousedy)
{
    ScrollView::ScrollDown(stepy, mousedy);
    ComputeContentSize();
}

bool Panel::AcceptKeyNavFocus() { return false; }
}
