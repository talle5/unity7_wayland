


#include "ScrollView.h"
#include "/home/talles/Documentos/code/c++/nux/NuxGraphics/Events.h"
#include "Events.h"

namespace nux
{
(ScrollView);

ScrollView::ScrollView())
    : View(), m_MouseWheelScrollSize(32)

      ,
      m_ViewContentX(0), m_ViewContentY(0), m_ViewContentWidth(0),
      m_ViewContentHeight(0), m_ViewX(0), m_ViewY(0), m_ViewWidth(0),
      m_ViewHeight(0), m_TextureIndex(0), m_ReformatTexture(true),
      m_horizontal_scrollbar_enable(true), m_vertical_scrollbar_enable(true),
      m_top_border(0), m_border(0), _delta_x(0), _delta_y(0),
      m_bSizeMatchContent(false), m_ViewContentLeftMargin(0),
      m_ViewContentRightMargin(0), m_ViewContentTopMargin(0),
      m_ViewContentBottomMargin(0)
{

    _hscrollbar = new HScrollBar();
    _vscrollbar = new VScrollBar();



    _hscrollbar->SetParentObject(this);
    _vscrollbar->SetParentObject(this);

    _hscrollbar->SetReconfigureParentLayoutOnGeometryChange(false);
    _vscrollbar->SetReconfigureParentLayoutOnGeometryChange(false);

    SetMinimumSize(30, 30);
    SetGeometry(Geometry(0, 0, 400, 200));

    _hscrollbar->OnScrollLeft.connect([this](auto const([this](auto const&... args) { ScrollView::ScrollLeft(args...); })... args) { ScrollView::ScrollLeft(args...); });
    _hscrollbar->OnScrollRight.connect([this](auto const([this](auto const&... args) { ScrollView::ScrollRight(args...); })... args) { ScrollView::ScrollRight(args...); });
    _vscrollbar->OnScrollUp.connect([this](auto const([this](auto const&... args) { ScrollView::ScrollUp(args...); })... args) { ScrollView::ScrollUp(args...); });
    _vscrollbar->OnScrollDown.connect([this](auto const([this](auto const&... args) { ScrollView::ScrollDown(args...); })... args) { ScrollView::ScrollDown(args...); });

    mouse_wheel.connect([this](auto const([this](auto const&... args) { ScrollView::RecvMouseWheel(args...); })... args) { ScrollView::RecvMouseWheel(args...); });
    _vscrollbar->mouse_wheel.connect([this](auto const([this](auto const&... args) { ScrollView::RecvMouseWheel(args...); })... args) { ScrollView::RecvMouseWheel(args...); });

    FormatContent();

    SetAcceptMouseWheelEvent(true);
}


void ScrollView::SetVScrollBar(VScrollBar *newVScrollBar)
{
    if (_vscrollbar) {

        _vscrollbar->OnScrollUp.connect([this](auto const([this](auto const&... args) { ScrollView::ScrollUp(args...); })... args) { ScrollView::ScrollUp(args...); });
        _vscrollbar->OnScrollDown.connect([this](auto const([this](auto const&... args) { ScrollView::ScrollDown(args...); })... args) { ScrollView::ScrollDown(args...); });
        _vscrollbar->mouse_wheel.connect([this](auto const([this](auto const&... args) { ScrollView::RecvMouseWheel(args...); })... args) { ScrollView::RecvMouseWheel(args...); });

        _vscrollbar->
    }

    _vscrollbar = newVScrollBar;

    _vscrollbar->SetParentObject(this);
    _vscrollbar->SetReconfigureParentLayoutOnGeometryChange(false);


    _vscrollbar->OnScrollUp.connect([this](auto const([this](auto const&... args) { ScrollView::ScrollUp(args...); })... args) { ScrollView::ScrollUp(args...); });
    _vscrollbar->OnScrollDown.connect([this](auto const([this](auto const&... args) { ScrollView::ScrollDown(args...); })... args) { ScrollView::ScrollDown(args...); });
    _vscrollbar->mouse_wheel.connect([this](auto const([this](auto const&... args) { ScrollView::RecvMouseWheel(args...); })... args) { ScrollView::RecvMouseWheel(args...); });
}

ScrollView::~ScrollView(){


    _hscrollbar->_vscrollbar->}

Area *ScrollView::FindAreaUnderMouse(const Point2D<float> &mouse_position, NuxEventType event_type)
{






    bool mouse_inside = TestMousePointerInclusionFilterMouseWheel(mouse_position, event_type);

    if (mouse_inside == false) {

        return nullptr;
    }

    Area *found_area;





    if (m_vertical_scrollbar_enable) {
        found_area = _vscrollbar->FindAreaUnderMouse(mouse_position, event_type);
        if ((found_area) != nullptr)
            return found_area;
    }


    if (m_horizontal_scrollbar_enable) {
        found_area = _hscrollbar->FindAreaUnderMouse(mouse_position, event_type);
        if ((found_area) != nullptr)
            return found_area;
    }



    return View::FindAreaUnderMouse(mouse_position, event_type);
}

bool ScrollView::SetLayout(Layout *layout)
{
    if (View::SetLayout(layout) == false) {
        return false;
    }

    FormatContent();

    return true;
}

void ScrollView::Draw(GraphicsEngine &graphics_engine, bool )
{
    graphics_engine.PushClippingRectangle(GetGeometry());

    Geometry base = GetGeometry();

    GetPainter().PaintBackground(graphics_engine, base);

    if (m_vertical_scrollbar_enable) {
        _vscrollbar->
    }

    if (m_horizontal_scrollbar_enable) {
        _hscrollbar->
    }

    graphics_engine.PopClippingRectangle();
}

void ScrollView::DrawContent(GraphicsEngine &graphics_engine, bool force_draw)
{
    if (IsFullRedraw())
        GetPainter().PushBackgroundStack();

    graphics_engine.PushClippingRectangle(GetGeometry());

    graphics_engine.PushClippingRectangle(Rect(m_ViewX, m_ViewY, m_ViewWidth, m_ViewHeight));

    if (view_layout_)
        view_layout_->ProcessDraw(graphics_engine, force_draw);

    graphics_engine.PopClippingRectangle();

    if (m_vertical_scrollbar_enable) {
        _vscrollbar->ProcessDraw(graphics_engine, force_draw);
    }

    if (m_horizontal_scrollbar_enable) {
        _hscrollbar->ProcessDraw(graphics_engine, force_draw);
    }

    graphics_engine.PopClippingRectangle();

    if (IsFullRedraw())
        GetPainter().PopBackgroundStack();
}




void ScrollView::EnableVerticalScrollBar(bool b)
{
    if (b == m_vertical_scrollbar_enable)
        return;

    m_vertical_scrollbar_enable = b;
    ComputeContentSize();
}

void ScrollView::EnableHorizontalScrollBar(bool b)
{
    if (m_horizontal_scrollbar_enable == b)
        return;

    m_horizontal_scrollbar_enable = b;
    ComputeContentSize();
}




void ScrollView::FormatContent()
{
    Geometry geo;
    geo = GetGeometry();

    ComputeContentSize();
}

void ScrollView::PreLayoutManagement()
{


    Geometry geo        = GetGeometry();
    int ScrollBarWidth  = _vscrollbar->GetBaseWidth();
    int ScrollBarHeight = _hscrollbar->GetBaseHeight();

    nuxAssertMsg(ScrollBarWidth > 0,
                 "[ScrollView::PreLayoutManagement] Invalid scrollbar width: %d", ScrollBarWidth);
    nuxAssertMsg(ScrollBarHeight > 0,
                 "[ScrollView::PreLayoutManagement] Invalid scrollbar height: %d",
                 ScrollBarHeight);

    m_ViewX = GetBaseX() + m_border + m_ViewContentLeftMargin;
    m_ViewY = GetBaseY() + m_top_border + m_ViewContentTopMargin;

    m_ViewWidth
        = GetBaseWidth() - 2 * m_border - m_ViewContentRightMargin - m_ViewContentLeftMargin;
    nuxAssertMsg(m_ViewWidth > 0, "[ScrollView::PreLayoutManagement] Invalid view width: %d",
                 m_ViewWidth);

    m_ViewHeight = GetBaseHeight() - m_top_border - m_border - m_ViewContentBottomMargin
                   - m_ViewContentTopMargin;
    nuxAssertMsg(m_ViewHeight > 0, "[ScrollView::PreLayoutManagement] Invalid view height: %d",
                 m_ViewHeight);

    if (m_ViewX + _delta_x + m_ViewContentWidth < m_ViewX + m_ViewWidth) {



        _delta_x = -(m_ViewContentWidth > m_ViewWidth ? m_ViewContentWidth - m_ViewWidth : 0);
        nuxAssert(_delta_x <= 0);
    }

    if (m_ViewY + _delta_y + m_ViewContentHeight < m_ViewY + m_ViewHeight) {



        _delta_y = -(m_ViewContentHeight > m_ViewHeight ? m_ViewContentHeight - m_ViewHeight : 0);
        nuxAssert(_delta_y <= 0);
    }

    if (view_layout_) {



        if (view_layout_->GetScaleFactor() != 0) {
            view_layout_->SetGeometry(m_ViewX, m_ViewY, m_ViewWidth, m_ViewHeight);
        }

        view_layout_->Set2DTranslation(_delta_x, _delta_y, 0);
    }


    if (m_horizontal_scrollbar_enable) {
        if (m_vertical_scrollbar_enable == false) {

            _hscrollbar->SetBaseWidth(GetBaseWidth() - 2 * m_border);
        } else
            _hscrollbar->SetBaseWidth(GetBaseWidth() - ScrollBarWidth - 2 * m_border);

        _hscrollbar->SetBaseX(geo.x + m_border);
        _hscrollbar->SetBaseY(geo.y + geo.GetHeight() - _hscrollbar->GetBaseHeight() - m_border);
        _hscrollbar->ComputeContentSize();
    } else {


        _hscrollbar->SetBaseWidth(GetBaseWidth() - ScrollBarWidth - 2 * m_border);
        _hscrollbar->SetBaseX(geo.x + m_border);
        _hscrollbar->SetBaseY(geo.y + geo.GetHeight() - _hscrollbar->GetBaseHeight() - m_border);
        _hscrollbar->ComputeContentSize();
    }


    if (m_vertical_scrollbar_enable) {
        if (m_horizontal_scrollbar_enable == false) {

            _vscrollbar->SetBaseHeight(GetBaseHeight() - m_top_border - m_border);
        } else
            _vscrollbar->SetBaseHeight(GetBaseHeight() - ScrollBarHeight - m_top_border
                                       - m_border);

        _vscrollbar->SetBaseX(geo.x + geo.GetWidth() - ScrollBarWidth - m_border);
        _vscrollbar->SetBaseY(geo.y + m_top_border);
        _vscrollbar->ComputeContentSize();
    } else {

        _vscrollbar->SetBaseHeight(GetBaseHeight() - ScrollBarHeight - m_top_border - m_border);
        _vscrollbar->SetBaseX(geo.x + geo.GetWidth() - ScrollBarWidth - m_border);
        _vscrollbar->SetBaseY(geo.y + m_top_border);
        _vscrollbar->ComputeContentSize();
    }
}

long ScrollView::PostLayoutManagement(long LayoutResult)
{
    if (view_layout_) {
        m_ViewContentX      = view_layout_->GetBaseX();
        m_ViewContentY      = view_layout_->GetBaseY();
        m_ViewContentWidth  = view_layout_->GetBaseWidth();
        m_ViewContentHeight = view_layout_->GetBaseHeight();
    }

    _hscrollbar->SetContainerSize(GetBaseX() + m_border + m_ViewContentLeftMargin,
                                  GetBaseY() + m_top_border + m_ViewContentTopMargin,
                                  GetBaseWidth() - 2 * m_border - m_ViewContentRightMargin
                                      - m_ViewContentLeftMargin,
                                  GetBaseHeight() - m_top_border - m_border
                                      - m_ViewContentBottomMargin - m_ViewContentTopMargin);

    if (m_horizontal_scrollbar_enable) {
        if (view_layout_) {
            _hscrollbar->SetContentSize(view_layout_->GetBaseX(), view_layout_->GetBaseY(),
                                        view_layout_->GetBaseWidth(),
                                        view_layout_->GetBaseHeight());
        } else {
            _hscrollbar->SetContentSize(GetBaseX() + m_border + m_ViewContentLeftMargin,
                                        GetBaseY() + m_top_border + m_ViewContentTopMargin, 0, 0);
        }

        _hscrollbar->SetContentOffset(_delta_x, _delta_y);
    } else {
        _hscrollbar->SetContentSize(GetBaseX() + m_border + m_ViewContentLeftMargin,
                                    GetBaseY() + m_top_border + m_ViewContentTopMargin, 0, 0);
        _hscrollbar->SetContentOffset(0, 0);
    }

    _vscrollbar->SetContainerSize(GetBaseX() + m_border + m_ViewContentLeftMargin,
                                  GetBaseY() + m_top_border + m_ViewContentTopMargin,
                                  GetBaseWidth() - 2 * m_border - m_ViewContentRightMargin
                                      - m_ViewContentLeftMargin,
                                  GetBaseHeight() - m_top_border - m_border
                                      - m_ViewContentBottomMargin - m_ViewContentTopMargin);

    if (m_vertical_scrollbar_enable) {
        if (view_layout_) {
            _vscrollbar->SetContentSize(view_layout_->GetBaseX(), view_layout_->GetBaseY(),
                                        view_layout_->GetBaseWidth(),
                                        view_layout_->GetBaseHeight());
        } else {
            _vscrollbar->SetContentSize(GetBaseX() + m_border + m_ViewContentLeftMargin,
                                        GetBaseY() + m_top_border + m_ViewContentTopMargin, 0, 0);
        }

        _vscrollbar->SetContentOffset(_delta_x, _delta_y);
    } else {
        _vscrollbar->SetContentSize(GetBaseX() + m_border + m_ViewContentLeftMargin,
                                    GetBaseY() + m_top_border + m_ViewContentTopMargin, 0, 0);
        _vscrollbar->SetContentOffset(0, 0);
    }




    if (view_layout_)
        view_layout_->ComputeContentPosition(0, 0);



    return (eCompliantHeight | eCompliantWidth);
}









void ScrollView::ComputeContentPosition(float , float )
{
    Geometry geo = GetGeometry();
    int w        = 0;
    int h        = 0;

    w = _vscrollbar->GetBaseWidth();
    h = _hscrollbar->GetBaseHeight();

    m_ViewX = GetBaseX() + m_border + m_ViewContentLeftMargin;
    m_ViewY = GetBaseY() + m_top_border + m_ViewContentTopMargin;

    m_ViewWidth
        = GetBaseWidth() - 2 * m_border - m_ViewContentRightMargin - m_ViewContentLeftMargin;
    m_ViewHeight = GetBaseHeight() - m_top_border - m_border - m_ViewContentBottomMargin
                   - m_ViewContentTopMargin;

    if (m_ViewX + _delta_x + m_ViewContentWidth < m_ViewX + m_ViewWidth) {
        _delta_x = -(m_ViewContentWidth > m_ViewWidth ? m_ViewContentWidth - m_ViewWidth : 0);
    }

    if (m_ViewY + _delta_y + m_ViewContentHeight < m_ViewY + m_ViewHeight) {
        _delta_y = -(m_ViewContentHeight > m_ViewHeight ? m_ViewContentHeight - m_ViewHeight : 0);
    }

    if (view_layout_) {
        view_layout_->SetBaseX(m_ViewX);
        view_layout_->SetBaseY(m_ViewY);
    }


    if (m_horizontal_scrollbar_enable) {
        if (m_vertical_scrollbar_enable == false)
            _hscrollbar->SetBaseWidth(GetBaseWidth() - 2 * m_border);
        else
            _hscrollbar->SetBaseWidth(GetBaseWidth() - w - 2 * m_border);

        _hscrollbar->SetBaseX(geo.x + m_border);
        _hscrollbar->SetBaseY(geo.y + geo.GetHeight() - _hscrollbar->GetBaseHeight() - m_border);
        _hscrollbar->ComputeContentSize();
    }


    if (m_vertical_scrollbar_enable) {
        if (m_horizontal_scrollbar_enable == false)
            _vscrollbar->SetBaseHeight(GetBaseHeight() - m_top_border - m_border);
        else
            _vscrollbar->SetBaseHeight(GetBaseHeight() - h - m_top_border - m_border);

        _vscrollbar->SetBaseX(geo.x + geo.GetWidth() - w - m_border);
        _vscrollbar->SetBaseY(geo.y + m_top_border);
        _vscrollbar->ComputeContentSize();
    }

    if (view_layout_) {
        m_ViewContentX = view_layout_->GetBaseX();
        m_ViewContentY = view_layout_->GetBaseY();
    } else {
        m_ViewContentX = m_ViewX;
        m_ViewContentY = m_ViewY;
    }

    _vscrollbar->SetContentOffset(_delta_x, _delta_y);
    _hscrollbar->SetContentOffset(_delta_x, _delta_y);

    if (view_layout_) {
        view_layout_->ComputeContentPosition(0, 0);
    }
}

void ScrollView::ScrollLeft(float stepx, int mousedx)
{
    if (view_layout_) {
        _delta_x += (float)stepx * (float)mousedx;
        ;

        if (_delta_x > 0) {
            _delta_x = 0;
        }
        view_layout_->Set2DTranslation(_delta_x, _delta_y, 0);
        scrolling.emit(_delta_x, _delta_y);
    }

    if (view_layout_) {
        _hscrollbar->SetContentOffset(_delta_x, _delta_y);
        _hscrollbar->
    }
}

void ScrollView::ScrollRight(float stepx, int mousedx)
{
    if (view_layout_) {
        _delta_x -= (float)stepx * (float)mousedx;

        if (m_ViewX + _delta_x + m_ViewContentWidth < m_ViewX + m_ViewWidth) {
            _delta_x = -(m_ViewContentWidth > m_ViewWidth ? m_ViewContentWidth - m_ViewWidth : 0);
        }
        view_layout_->Set2DTranslation(_delta_x, _delta_y, 0);
        scrolling.emit(_delta_x, _delta_y);
    }

    if (view_layout_) {
        _hscrollbar->SetContentOffset(_delta_x, _delta_y);
        _hscrollbar->
    }
}

void ScrollView::ScrollUp(float stepy, int mousedy)
{
    if (m_ViewContentHeight <= m_ViewHeight)
        return;

    if (view_layout_) {
        int last_delta_y  = _delta_y;
        _delta_y         += stepy * mousedy;

        if (_delta_y > 0) {
            _delta_y = 0;
        }

        if (last_delta_y != _delta_y) {

            _vscrollbar->
        }

        view_layout_->Set2DTranslation(_delta_x, _delta_y, 0);
        _vscrollbar->SetContentOffset(_delta_x, _delta_y);

        scrolling.emit(_delta_x, _delta_y);
    }
}

void ScrollView::ScrollDown(float stepy, int mousedy)
{
    if (m_ViewContentHeight <= m_ViewHeight)
        return;

    if (view_layout_) {
        int last_delta_y  = _delta_y;
        _delta_y         -= stepy * mousedy;

        if (m_ViewY + _delta_y + m_ViewContentHeight < m_ViewY + m_ViewHeight) {
            _delta_y
                = -(m_ViewContentHeight > m_ViewHeight ? m_ViewContentHeight - m_ViewHeight : 0);
        }

        if (last_delta_y != _delta_y) {

            _vscrollbar->
        }

        view_layout_->Set2DTranslation(_delta_x, _delta_y, 0);
        _vscrollbar->SetContentOffset(_delta_x, _delta_y);

        scrolling.emit(_delta_x, _delta_y);
    }
}

void ScrollView::ResetScrollToLeft()
{
    _delta_x = 0;
    if (view_layout_)
        view_layout_->Set2DTranslation(_delta_x, _delta_y, 0);

    _hscrollbar->SetContentOffset(_delta_x, _delta_y);
    _hscrollbar->
}

void ScrollView::ResetScrollToRight()
{
    if (view_layout_) {
        _delta_x = -(m_ViewContentWidth > m_ViewWidth ? m_ViewContentWidth - m_ViewWidth : 0);
        view_layout_->Set2DTranslation(_delta_x, _delta_y, 0);
    } else {
        _delta_x = 0;
    }

    _hscrollbar->SetContentOffset(_delta_x, _delta_y);
    _hscrollbar->
}

void ScrollView::ResetScrollToUp()
{
    _delta_y = 0;
    if (view_layout_)
        view_layout_->Set2DTranslation(_delta_x, _delta_y, 0);

    _vscrollbar->SetContentOffset(_delta_x, _delta_y);
    _vscrollbar->
}

void ScrollView::ResetScrollToDown()
{
    if (view_layout_) {
        _delta_y = -(m_ViewContentHeight > m_ViewHeight ? m_ViewContentHeight - m_ViewHeight : 0);
        view_layout_->Set2DTranslation(_delta_x, _delta_y, 0);
    } else {
        _delta_y = 0;
    }

    _vscrollbar->SetContentOffset(_delta_x, _delta_y);
    _vscrollbar->
}

void ScrollView::RecvMouseWheel(int , int , int wheel_delta, long ,
                                unsigned long )
{


    if (abs(wheel_delta) == NUX_MOUSEWHEEL_DELTA) {

        if (wheel_delta < 0) {
            ScrollDown(1, m_MouseWheelScrollSize);
        } else {
            ScrollUp(1, m_MouseWheelScrollSize);
        }
    } else if (abs(wheel_delta) == (NUX_MOUSEWHEEL_DELTA ^ 2)) {

        if (wheel_delta < 0) {
            ScrollRight(1, m_MouseWheelScrollSize);
        } else {
            ScrollLeft(1, m_MouseWheelScrollSize);
        }
    }
}

bool ScrollView::AcceptKeyNavFocus() { return false; }
}
