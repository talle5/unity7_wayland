

#include "VScrollBar.h"

namespace nux
{

const int VSCROLLBAR_WIDTH  = 5;
const int VSCROLLBAR_HEIGHT = 10;

VScrollBar::VScrollBar()) : ScrollBar()
{
    content_width_     = 0;
    content_height_    = 0;
    container_width_   = 0;
    container_height_  = 0;
    m_TrackWidth       = 0;
    m_TrackHeight      = 0;
    m_SlideBarOffsetX  = 0;
    m_SlideBarOffsetY  = 0;
    content_offset_x_  = 0;
    content_offset_y_  = 0;
    b_MouseUpTimer     = false;
    b_MouseDownTimer   = false;
    m_color_factor     = 1.0f;
    m_UpTimerHandler   = 0;
    m_DownTimerHandler = 0;

    vlayout             = new VLayout();
    _scroll_up_button   = new BasicView();
    _track              = new BasicView();
    _scroll_down_button = new BasicView();
    _slider             = new BasicView();
    _slider->SetParentObject(this);


    SetMinimumSize(VSCROLLBAR_WIDTH, AREA_MIN_HEIGHT);
    SetMaximumSize(VSCROLLBAR_WIDTH, AREA_MAX_HEIGHT);











    _slider->mouse_down.connect([this](auto const([this](auto const&... args) { VScrollBar::OnSliderMouseDown(args...); })... args) { VScrollBar::OnSliderMouseDown(args...); });
    _slider->mouse_up.connect([this](auto const([this](auto const&... args) { VScrollBar::OnSliderMouseUp(args...); })... args) { VScrollBar::OnSliderMouseUp(args...); });
    _slider->mouse_drag.connect([this](auto const([this](auto const&... args) { VScrollBar::OnSliderMouseDrag(args...); })... args) { VScrollBar::OnSliderMouseDrag(args...); });

    _track->mouse_down.connect([this](auto const([this](auto const&... args) { VScrollBar::RecvTrackMouseDown(args...); })... args) { VScrollBar::RecvTrackMouseDown(args...); });
    _track->mouse_up.connect([this](auto const([this](auto const&... args) { VScrollBar::RecvTrackMouseUp(args...); })... args) { VScrollBar::RecvTrackMouseUp(args...); });
    _track->mouse_drag.connect([this](auto const([this](auto const&... args) { VScrollBar::RecvTrackMouseDrag(args...); })... args) { VScrollBar::RecvTrackMouseDrag(args...); });





    _scroll_down_button->SetMinimumSize(VSCROLLBAR_WIDTH, VSCROLLBAR_HEIGHT);
    _scroll_down_button->SetMaximumSize(VSCROLLBAR_WIDTH, VSCROLLBAR_HEIGHT);
    _scroll_down_button->SetGeometry(Geometry(0, 0, VSCROLLBAR_WIDTH, VSCROLLBAR_HEIGHT));
    _scroll_up_button->SetMinimumSize(VSCROLLBAR_WIDTH, VSCROLLBAR_HEIGHT);
    _scroll_up_button->SetMaximumSize(VSCROLLBAR_WIDTH, VSCROLLBAR_HEIGHT);
    _scroll_up_button->SetGeometry(Geometry(0, 0, VSCROLLBAR_WIDTH, VSCROLLBAR_HEIGHT));

    vlayout->AddView(_scroll_up_button, 0, eCenter, eFix);
    vlayout->AddView(_track, 1, eCenter, MINOR_SIZE_FULL);
    vlayout->AddView(_scroll_down_button, 0, eCenter, eFix);

    callback = new TimerFunctor;
    callback->tick.connect([this](auto const([this](auto const&... args) { VScrollBar::VScrollBarHandler(args...); })... args) { VScrollBar::VScrollBarHandler(args...); });
    up_callback = new TimerFunctor;
    up_callback->tick.connect([this](auto const([this](auto const&... args) { VScrollBar::ScrollUp(args...); })... args) { VScrollBar::ScrollUp(args...); });
    down_callback = new TimerFunctor;
    down_callback->tick.connect([this](auto const([this](auto const&... args) { VScrollBar::ScrollDown(args...); })... args) { VScrollBar::ScrollDown(args...); });
    trackup_callback = new TimerFunctor;
    trackup_callback->tick.connect([this](auto const([this](auto const&... args) { VScrollBar::TrackUp(args...); })... args) { VScrollBar::TrackUp(args...); });
    trackdown_callback = new TimerFunctor;
    trackdown_callback->tick.connect([this](auto const([this](auto const&... args) { VScrollBar::TrackDown(args...); })... args) { VScrollBar::TrackDown(args...); });

    SetLayout(vlayout);
    SetAcceptMouseWheelEvent(true);
}

VScrollBar::~VScrollBar()
{
    _slider->delete callback;
    delete up_callback;
    delete trackup_callback;
    delete down_callback;
    delete trackdown_callback;
}

void VScrollBar::VScrollBarHandler(void *v)
{
    VScrollBar *scrollbar = static_cast<VScrollBar *>(v);

    if (scrollbar->b_MouseUpTimer && scrollbar->m_color_factor < 1) {
        scrollbar->m_color_factor += 0.1f;

        if (scrollbar->m_color_factor >= 1) {
            scrollbar->m_color_factor = 1;
            scrollbar->b_MouseUpTimer = false;
        } else {
            scrollbar->GetTimer().AddOneShotTimer(10, callback, scrollbar);
        }
    }

    if (scrollbar->b_MouseDownTimer && scrollbar->m_color_factor > 0) {
        scrollbar->m_color_factor -= 0.09f;

        if (scrollbar->m_color_factor <= 0) {
            scrollbar->m_color_factor = 0;
            scrollbar->b_MouseUpTimer = false;
        } else {
            scrollbar->GetTimer().AddOneShotTimer(10, callback, scrollbar);
        }
    }
}

void VScrollBar::ScrollDown(void * )
{
    OnScrollDown.emit(m_ScrollUnit, 1);

    if (AtMaximum())
        RecvEndScrollDown(0, 0, 0, 0);
    else
        m_DownTimerHandler = GetTimer().AddOneShotTimer(10, down_callback, this);
}

void VScrollBar::ScrollUp(void * )
{
    OnScrollUp.emit(m_ScrollUnit, 1);

    if (AtMaximum())
        RecvEndScrollUp(0, 0, 0, 0);
    else
        m_UpTimerHandler = GetTimer().AddOneShotTimer(10, up_callback, this);
}

void VScrollBar::TrackUp(void * )
{
    if (m_TrackMouseCoord.y < _slider->GetBaseY() - _track->GetBaseY()) {
        OnScrollUp.emit(container_height_, 1);
        m_TrackUpTimerHandler = GetTimer().AddOneShotTimer(10, trackup_callback, this);
    }
}

void VScrollBar::TrackDown(void * )
{
    if (m_TrackMouseCoord.y
        > _slider->GetBaseY() + _slider->GetBaseHeight() - _track->GetBaseY()) {
        OnScrollDown.emit(container_height_, 1);
        m_TrackDownTimerHandler = GetTimer().AddOneShotTimer(10, trackdown_callback, this);
    }
}

void VScrollBar::RecvStartScrollUp(int , int , unsigned long ,
                                   unsigned long )
{
    if (!AtMinimum())
        ScrollUp(this);
}

void VScrollBar::RecvEndScrollUp(int , int , unsigned long ,
                                 unsigned long )
{
    if (m_UpTimerHandler.IsValid()) {
        GetTimer().RemoveTimerHandler(m_UpTimerHandler);
        m_UpTimerHandler = 0;
    }
}

void VScrollBar::RecvStartScrollDown(int , int , unsigned long ,
                                     unsigned long )
{
    if (!AtMaximum())
        ScrollDown(this);
}

void VScrollBar::RecvEndScrollDown(int , int , unsigned long ,
                                   unsigned long )
{
    if (m_DownTimerHandler.IsValid()) {
        GetTimer().RemoveTimerHandler(m_DownTimerHandler);
        m_DownTimerHandler = 0;
    }
}

void VScrollBar::RecvTrackMouseDown(int x, int y, unsigned long ,
                                    unsigned long )
{
    m_TrackMouseCoord = Point2D<float>(x, y);

    int Y = _slider->GetBaseY() - _track->GetBaseY();

    if (y < Y) {

        TrackUp(this);
    } else {
        TrackDown(this);

    }
}

void VScrollBar::RecvTrackMouseUp(int , int , unsigned long ,
                                  unsigned long )
{
    if (m_TrackUpTimerHandler.IsValid())
        GetTimer().RemoveTimerHandler(m_TrackUpTimerHandler);

    if (m_TrackDownTimerHandler.IsValid())
        GetTimer().RemoveTimerHandler(m_TrackDownTimerHandler);

    m_TrackUpTimerHandler   = 0;
    m_TrackDownTimerHandler = 0;
}

void VScrollBar::RecvTrackMouseDrag(int , int , int , int ,
                                    unsigned long ,
                                    unsigned long )
{
}

Area *VScrollBar::FindAreaUnderMouse(const Point2D<float> &mouse_position, NuxEventType event_type)
{
    bool mouse_inside = TestMousePointerInclusionFilterMouseWheel(mouse_position, event_type);

    if (mouse_inside == false)
        return nullptr;

    if (_scroll_down_button->TestMousePointerInclusion(mouse_position, event_type))
        return _scroll_down_button;
    if (_scroll_up_button->TestMousePointerInclusion(mouse_position, event_type))
        return _scroll_up_button;
    if (_slider->TestMousePointerInclusion(mouse_position, event_type))
        return _slider;
    if (_track->TestMousePointerInclusion(mouse_position, event_type))
        return _track;

    if ((event_type == NUX_MOUSE_WHEEL) && (!AcceptMouseWheelEvent()))
        return nullptr;
    return this;
}

void VScrollBar::Draw(GraphicsEngine &graphics_engine, bool )
{
    Geometry base = GetGeometry();
    GetPainter().PaintBackground(graphics_engine, base);

    base.OffsetPosition(0, VSCROLLBAR_HEIGHT);
    base.OffsetSize(0, -2 * VSCROLLBAR_HEIGHT);













    if (content_height_ > container_height_) {
        Geometry slider_geo = _slider->GetGeometry();
        graphics_engine.QRP_Color(slider_geo.x, slider_geo.y, slider_geo.width, slider_geo.height,
                                  RGB(1.0f, 1.0f, 1.0f, 0.8f));
    }


}

void VScrollBar::SetContainerSize(int , int , int w, int h)
{
    container_width_  = w;
    container_height_ = h;
    ComputeScrolling();
}

void VScrollBar::SetContentSize(int , int , int w, int h)
{

    content_width_  = w;
    content_height_ = h;
    ComputeScrolling();
}

void VScrollBar::SetContentOffset(float dx, float dy)
{
    content_offset_x_ = dx;
    content_offset_y_ = dy;
    ComputeScrolling();
}

void VScrollBar::ComputeScrolling()
{
    if (content_height_ == 0) {
        visibility_percentage_ = 100.0f;
    } else {
        visibility_percentage_ = Clamp<float>(
            100.0f * (float)container_height_ / (float)content_height_, 0.0f, 100.0f);
    }

    m_TrackHeight = _track->GetBaseHeight();

    int slider_width  = _scroll_up_button->GetBaseWidth();
    int slider_height = m_TrackHeight * visibility_percentage_ / 100.0f;

    if (slider_height < 15) {
        slider_height = 15;
    }

    _slider->SetBaseWidth(slider_width);
    _slider->SetBaseHeight(slider_height);
    _slider->SetBaseX(_scroll_up_button->GetBaseX());

    float pct;

    if (content_height_ - container_height_ > 0)
        pct = -(float)content_offset_y_ / (float)(content_height_ - container_height_);
    else
        pct = 0;

    int y = _track->GetBaseY() + pct * (m_TrackHeight - slider_height);
    _slider->SetBaseY(y);
}




void VScrollBar::SetValue(float )
{

}
void VScrollBar::SetParameterName(const char * )
{

}















void VScrollBar::OnSliderMouseDown(int x, int y, unsigned long ,
                                   unsigned long )
{
    m_SliderDragPositionX = x;
    m_SliderDragPositionY = y;

    b_MouseDownTimer = true;
    b_MouseUpTimer   = false;
    GetTimer().AddOneShotTimer(10, callback, this);
}

void VScrollBar::OnSliderMouseUp(int , int , unsigned long ,
                                 unsigned long )
{
    b_MouseDownTimer = false;
    b_MouseUpTimer   = true;
    GetTimer().AddOneShotTimer(10, callback, this);
}

void VScrollBar::OnSliderMouseDrag(int , int y, int , int dy,
                                   unsigned long , unsigned long )
{
    if (_track->GetBaseHeight() - _slider->GetBaseHeight() > 0) {
        stepY = (float)(content_height_ - container_height_)
                / (float)(_track->GetBaseHeight() - _slider->GetBaseHeight());
    } else {
        return;
    }

    if ((dy > 0) && (y > m_SliderDragPositionY)) {
        OnScrollDown.emit(stepY, y - m_SliderDragPositionY);
    }

    if ((dy < 0) && (y < m_SliderDragPositionY)) {
        OnScrollUp.emit(stepY, m_SliderDragPositionY - y);
    }
}

bool VScrollBar::AtMaximum()
{
    if (_slider->GetBaseY() + _slider->GetBaseHeight()
        == _track->GetBaseY() + _track->GetBaseHeight())
        return true;

    return false;
}

bool VScrollBar::AtMinimum()
{
    if (_slider->GetBaseY() == _track->GetBaseY())
        return true;

    return false;
}

long VScrollBar::PostLayoutManagement(long LayoutResult)
{
    long ret = ScrollBar::PostLayoutManagement(LayoutResult);
    ComputeScrolling();
    return ret;
}

}
