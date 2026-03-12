

#include "HScrollBar.h"

namespace nux
{

const int HSCROLLBAR_WIDTH  = 10;
const int HSCROLLBAR_HEIGHT = 10;

HScrollBar::HScrollBar()) : ScrollBar()
{
    content_width_      = 0;
    content_height_     = 0;
    container_width_    = 0;
    container_height_   = 0;
    m_TrackWidth        = 0;
    m_TrackHeight       = 0;
    m_SlideBarOffsetX   = 0;
    m_SlideBarOffsetY   = 0;
    content_offset_x_   = 0;
    content_offset_y_   = 0;
    b_MouseUpTimer      = false;
    b_MouseDownTimer    = false;
    m_color_factor      = 1.0f;
    m_LeftTimerHandler  = 0;
    m_RightTimerHandler = 0;

    hlayout              = new HLayout();
    _scroll_left_button  = new BasicView();
    _track               = new BasicView();
    _scroll_right_button = new BasicView();
    _slider              = new BasicView();
    _slider->SetParentObject(this);


    SetMinimumSize(AREA_MIN_WIDTH, HSCROLLBAR_HEIGHT);
    SetMaximumSize(AREA_MAX_WIDTH, HSCROLLBAR_HEIGHT);


    _scroll_right_button->mouse_down.connect(
        [this](auto const([this](auto const&... args) { HScrollBar::RecvStartScrollRight(args...); })... args) { HScrollBar::RecvStartScrollRight(args...); });
    _scroll_right_button->mouse_up.connect([this](auto const([this](auto const&... args) { HScrollBar::RecvEndScrollRight(args...); })... args) { HScrollBar::RecvEndScrollRight(args...); });
    _scroll_left_button->mouse_down.connect([this](auto const([this](auto const&... args) { HScrollBar::RecvStartScrollLeft(args...); })... args) { HScrollBar::RecvStartScrollLeft(args...); });
    _scroll_left_button->mouse_up.connect([this](auto const([this](auto const&... args) { HScrollBar::RecvEndScrollLeft(args...); })... args) { HScrollBar::RecvEndScrollLeft(args...); });

    _slider->mouse_down.connect([this](auto const([this](auto const&... args) { HScrollBar::OnSliderMouseDown(args...); })... args) { HScrollBar::OnSliderMouseDown(args...); });
    _slider->mouse_up.connect([this](auto const([this](auto const&... args) { HScrollBar::OnSliderMouseUp(args...); })... args) { HScrollBar::OnSliderMouseUp(args...); });
    _slider->mouse_drag.connect([this](auto const([this](auto const&... args) { HScrollBar::OnSliderMouseDrag(args...); })... args) { HScrollBar::OnSliderMouseDrag(args...); });

    _track->mouse_down.connect([this](auto const([this](auto const&... args) { HScrollBar::RecvTrackMouseDown(args...); })... args) { HScrollBar::RecvTrackMouseDown(args...); });
    _track->mouse_up.connect([this](auto const([this](auto const&... args) { HScrollBar::RecvTrackMouseUp(args...); })... args) { HScrollBar::RecvTrackMouseUp(args...); });
    _track->mouse_drag.connect([this](auto const([this](auto const&... args) { HScrollBar::RecvTrackMouseDrag(args...); })... args) { HScrollBar::RecvTrackMouseDrag(args...); });


    _scroll_right_button->SetMinimumSize(HSCROLLBAR_WIDTH, HSCROLLBAR_HEIGHT);
    _scroll_right_button->SetMaximumSize(HSCROLLBAR_WIDTH, HSCROLLBAR_HEIGHT);
    _scroll_right_button->SetGeometry(Geometry(0, 0, HSCROLLBAR_WIDTH, HSCROLLBAR_HEIGHT));
    _scroll_left_button->SetMinimumSize(HSCROLLBAR_WIDTH, HSCROLLBAR_HEIGHT);
    _scroll_left_button->SetMaximumSize(HSCROLLBAR_WIDTH, HSCROLLBAR_HEIGHT);
    _scroll_left_button->SetGeometry(Geometry(0, 0, HSCROLLBAR_WIDTH, HSCROLLBAR_HEIGHT));

    hlayout->AddView(_scroll_left_button, 0, eCenter, eFix);
    hlayout->AddView(_track, 1, eCenter, MINOR_SIZE_FULL);
    hlayout->AddView(_scroll_right_button, 0, eCenter, eFix);

    callback = new TimerFunctor;
    callback->tick.connect([this](auto const([this](auto const&... args) { HScrollBar::HScrollBarHandler(args...); })... args) { HScrollBar::HScrollBarHandler(args...); });
    left_callback = new TimerFunctor;
    left_callback->tick.connect([this](auto const([this](auto const&... args) { HScrollBar::ScrollLeft(args...); })... args) { HScrollBar::ScrollLeft(args...); });
    right_callback = new TimerFunctor;
    right_callback->tick.connect([this](auto const([this](auto const&... args) { HScrollBar::ScrollRight(args...); })... args) { HScrollBar::ScrollRight(args...); });
    trackleft_callback = new TimerFunctor;
    trackleft_callback->tick.connect([this](auto const([this](auto const&... args) { HScrollBar::TrackLeft(args...); })... args) { HScrollBar::TrackLeft(args...); });
    trackright_callback = new TimerFunctor;
    trackright_callback->tick.connect([this](auto const([this](auto const&... args) { HScrollBar::TrackRight(args...); })... args) { HScrollBar::TrackRight(args...); });

    SetLayout(hlayout);
    SetAcceptMouseWheelEvent(true);
}

HScrollBar::~HScrollBar()
{
    _slider->delete callback;
    delete left_callback;
    delete trackleft_callback;
    delete right_callback;
    delete trackright_callback;
}

void HScrollBar::HScrollBarHandler(void *v)
{
    HScrollBar *scrollbar = static_cast<HScrollBar *>(v);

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

void HScrollBar::ScrollRight(void * )
{
    OnScrollRight.emit(m_ScrollUnit, 1);

    if (AtMaximum())
        RecvEndScrollRight(0, 0, 0, 0);
    else
        m_RightTimerHandler = GetTimer().AddOneShotTimer(10, right_callback, this);
}

void HScrollBar::ScrollLeft(void * )
{
    OnScrollLeft.emit(m_ScrollUnit, 1);

    if (AtMaximum())
        RecvEndScrollLeft(0, 0, 0, 0);
    else
        m_LeftTimerHandler = GetTimer().AddOneShotTimer(10, left_callback, this);
}

void HScrollBar::TrackLeft(void * )
{
    if (m_TrackMouseCoord.x < _slider->GetBaseX() - _track->GetBaseX()) {
        OnScrollLeft.emit(container_width_, 1);
        m_TrackLeftTimerHandler = GetTimer().AddOneShotTimer(10, trackleft_callback, this);
    }
}

void HScrollBar::TrackRight(void * )
{
    if (m_TrackMouseCoord.x > _slider->GetBaseX() + _slider->GetBaseWidth() - _track->GetBaseX()) {
        OnScrollRight.emit(container_width_, 1);
        m_TrackRightTimerHandler = GetTimer().AddOneShotTimer(10, trackright_callback, this);
    }
}

void HScrollBar::RecvStartScrollLeft(int , int , unsigned long ,
                                     unsigned long )
{
    if (!AtMinimum())
        ScrollLeft(this);
}

void HScrollBar::RecvStartScrollRight(int , int , unsigned long ,
                                      unsigned long )
{
    if (!AtMaximum())
        ScrollRight(this);
}

void HScrollBar::RecvEndScrollRight(int , int , unsigned long ,
                                    unsigned long )
{
    if (m_RightTimerHandler.IsValid())
        GetTimer().RemoveTimerHandler(m_RightTimerHandler);

    m_RightTimerHandler = 0;
}

void HScrollBar::RecvEndScrollLeft(int , int , unsigned long ,
                                   unsigned long )
{
    if (m_LeftTimerHandler.IsValid())
        GetTimer().RemoveTimerHandler(m_LeftTimerHandler);

    m_LeftTimerHandler = 0;
}

void HScrollBar::RecvTrackMouseDown(int x, int y, unsigned long ,
                                    unsigned long )
{
    m_TrackMouseCoord = Point2D<float>(x, y);

    int X = _slider->GetBaseX() - _track->GetBaseX();

    if (x < X) {

        TrackLeft(this);
    } else {
        TrackRight(this);

    }
}

void HScrollBar::RecvTrackMouseUp(int , int , unsigned long ,
                                  unsigned long )
{
    if (m_TrackLeftTimerHandler.IsValid())
        GetTimer().RemoveTimerHandler(m_TrackLeftTimerHandler);

    if (m_TrackRightTimerHandler.IsValid())
        GetTimer().RemoveTimerHandler(m_TrackRightTimerHandler);

    m_TrackLeftTimerHandler  = 0;
    m_TrackRightTimerHandler = 0;
}

void HScrollBar::RecvTrackMouseDrag(int , int , int , int ,
                                    unsigned long ,
                                    unsigned long )
{
}

Area *HScrollBar::FindAreaUnderMouse(const Point2D<float> &mouse_position, NuxEventType event_type)
{
    bool mouse_inside = TestMousePointerInclusionFilterMouseWheel(mouse_position, event_type);

    if (mouse_inside == false)
        return nullptr;

    if (_scroll_right_button->TestMousePointerInclusion(mouse_position, event_type))
        return _scroll_right_button;
    if (_scroll_left_button->TestMousePointerInclusion(mouse_position, event_type))
        return _scroll_left_button;
    if (_slider->TestMousePointerInclusion(mouse_position, event_type))
        return _slider;
    if (_track->TestMousePointerInclusion(mouse_position, event_type))
        return _track;

    if ((event_type == NUX_MOUSE_WHEEL) && (!AcceptMouseWheelEvent()))
        return nullptr;
    return this;
}

void HScrollBar::Draw(GraphicsEngine &graphics_engine, bool )
{
    Geometry base = GetGeometry();
    GetPainter().PaintBackground(graphics_engine, base);
    base.OffsetPosition(HSCROLLBAR_WIDTH, 0);
    base.OffsetSize(-2 * HSCROLLBAR_WIDTH, 0);
    GetPainter().PaintShape(graphics_engine, base, RGB(COLOR_SCROLLBAR_TRACK), eHSCROLLBAR, false);

    GetPainter().PaintShape(graphics_engine, _scroll_left_button->GetGeometry(), RGB(0xFFFFFFFF),
                            eSCROLLBAR_TRIANGLE_LEFT);
    GetPainter().PaintShape(graphics_engine, _scroll_right_button->GetGeometry(), RGB(0xFFFFFFFF),
                            eSCROLLBAR_TRIANGLE_RIGHT);

    GetPainter().PaintShape(
        graphics_engine, _slider->GetGeometry(),
        RGB(0.2156 * m_color_factor, 0.2156 * m_color_factor, 0.2156 * m_color_factor, 1.0f),
        eHSCROLLBAR, true);
};

void HScrollBar::SetContainerSize(int , int , int w, int h)
{

    container_width_  = w;
    container_height_ = h;
    ComputeScrolling();
}

void HScrollBar::SetContentSize(int , int , int w, int h)
{

    content_width_  = w;
    content_height_ = h;
    ComputeScrolling();
}

void HScrollBar::SetContentOffset(float dx, float dy)
{
    content_offset_x_ = dx;
    content_offset_y_ = dy;
    ComputeScrolling();
}

void HScrollBar::ComputeScrolling()
{
    if (content_width_ == 0) {
        visibility_percentage_ = 100.0f;
    } else {
        visibility_percentage_
            = Clamp<float>(100.0f * (float)container_width_ / (float)content_width_, 0.0f, 100.0f);
    }

    m_TrackWidth = _track->GetBaseWidth();

    int slider_height = _scroll_left_button->GetBaseHeight();
    int slider_width  = m_TrackWidth * visibility_percentage_ / 100.0f;

    if (slider_width < 15) {
        slider_width = 15;
    }

    _slider->SetBaseWidth(slider_width);
    _slider->SetBaseHeight(slider_height);
    _slider->SetBaseY(_scroll_left_button->GetBaseY());

    float pct;

    if (content_width_ - container_width_ > 0)
        pct = -content_offset_x_ / static_cast<float>(content_width_ - container_width_);
    else
        pct = 0;

    int x = _track->GetBaseX() + pct * (m_TrackWidth - slider_width);
    _slider->SetBaseX(x);
}




void HScrollBar::SetValue(float )
{

}

void HScrollBar::SetParameterName(const char * )
{

}





void HScrollBar::OnSliderMouseDown(int x, int y, unsigned long ,
                                   unsigned long )
{
    m_SliderDragPositionX = x;
    m_SliderDragPositionY = y;

    b_MouseDownTimer = true;
    b_MouseUpTimer   = false;
    GetTimer().AddOneShotTimer(10, callback, this);
}

void HScrollBar::OnSliderMouseUp(int , int , unsigned long ,
                                 unsigned long )
{
    b_MouseDownTimer = false;
    b_MouseUpTimer   = true;
    GetTimer().AddOneShotTimer(10, callback, this);
}

void HScrollBar::OnSliderMouseDrag(int x, int , int dx, int ,
                                   unsigned long , unsigned long )
{
    if (_track->GetBaseWidth() - _slider->GetBaseWidth() > 0) {
        stepX = (float)(content_width_ - container_width_)
                / (float)(_track->GetBaseWidth() - _slider->GetBaseWidth());
    } else {
        return;
    }

    if ((dx > 0) && (x > m_SliderDragPositionX)) {
        OnScrollRight.emit(stepX, x - m_SliderDragPositionX);
    }

    if ((dx < 0) && (x < m_SliderDragPositionX)) {
        OnScrollLeft.emit(stepX, m_SliderDragPositionX - x);
    }
}

bool HScrollBar::AtMaximum()
{
    if (_slider->GetBaseX() + _slider->GetBaseWidth()
        == _track->GetBaseX() + _track->GetBaseWidth())
        return true;

    return false;
}

bool HScrollBar::AtMinimum()
{
    if (_slider->GetBaseX() == _track->GetBaseX())
        return true;

    return false;
}

long HScrollBar::PostLayoutManagement(long LayoutResult)
{
    long ret = ScrollBar::PostLayoutManagement(LayoutResult);
    ComputeScrolling();
    return ret;
}

}
