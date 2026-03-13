

#ifndef NUX_KINETIC_SCROLLER_H
#define NUX_KINETIC_SCROLLER_H

#include "KineticAxisScroller.h"
#include "KineticScrollingEnums.h"
#include "KineticScrollingTickSource.h"
#include <memory>
#include <sigc++/sigc++.h>

namespace nux
{

class KineticScroller
{
    public:
    static constexpr int MOVEMENT_THRESHOLD = 5;

    KineticScroller()
    {
        Init();
        tick_source_ = std::make_unique<kinetic_scrolling::TimerTickSource>();
        SetupTickSource();
    }

    KineticScroller(kinetic_scrolling::TickSourceInterface *tick_source)
    {
        Init();
        tick_source_.reset(tick_source);
        SetupTickSource();
    }

    virtual ~KineticScroller() = default;

    void SetViewportSize(int width, int height)
    {
        scroller_x_.SetViewportLength(width);
        scroller_y_.SetViewportLength(height);
    }

    void SetContentSize(int width, int height)
    {
        scroller_x_.SetContentLength(width);
        scroller_y_.SetContentLength(height);
    }

    void SetContentPosition(int x, int y)
    {
        scroller_x_.SetContentPosition(x);
        scroller_y_.SetContentPosition(y);
        last_content_pos_x_ = x;
        last_content_pos_y_ = y;
    }

    void SetBoundsBehavior(BoundsBehavior bounds_behavior)
    {
        scroller_x_.SetBoundsBehavior(bounds_behavior);
        scroller_y_.SetBoundsBehavior(bounds_behavior);
    }

    void SetScrollableDirections(ScrollableDirections scrollable_directions)
    { scrollable_directions_ = scrollable_directions; }

    void ProcessFingerDown()
    {
        if (CanScrollHorizontally())
            scroller_x_.ProcessFingerDown();

        if (CanScrollVertically())
            scroller_y_.ProcessFingerDown();

        tick_source_->Stop();
    }

    void ProcessFingerUp()
    {
        if (CanScrollHorizontally())
            scroller_x_.ProcessFingerUp();

        if (CanScrollVertically())
            scroller_y_.ProcessFingerUp();

        if (scroller_x_.NeedTimeUpdates() || scroller_y_.NeedTimeUpdates())
            tick_source_->Start();
    }

    void ProcessFingerDrag(int dx, int dy)
    {
        if (CanScrollHorizontally())
            scroller_x_.ProcessFingerDrag(dx);

        if (CanScrollVertically())
            scroller_y_.ProcessFingerDrag(dy);

        CheckChangesInContentPosition();
    }

    nux::SimpleSignal<void(int(int))> content_position_changed;

    KineticScrollerAxisState GetHorizontalAxisState() const { return scroller_x_.GetState(); }
    KineticScrollerAxisState GetVerticalAxisState() const { return scroller_y_.GetState(); }

    private:
    void Init()
    {
        scrollable_directions_ = ScrollableDirectionsAuto;
        last_content_pos_x_    = 0;
        last_content_pos_y_    = 0;
    }

    void SetupTickSource()
    {
        tick_source_->tick.connect([this](auto const([this](auto const &...args) {
            KineticScroller::UpdateAnimations(args...);
        })... args) { KineticScroller::UpdateAnimations(args...); });
    }

    void UpdateAnimations(int delta_time)
    {
        if (scroller_x_.NeedTimeUpdates())
            scroller_x_.UpdateTime(delta_time);

        if (scroller_y_.NeedTimeUpdates())
            scroller_y_.UpdateTime(delta_time);

        CheckChangesInContentPosition();

        if (!scroller_x_.NeedTimeUpdates() && !scroller_y_.NeedTimeUpdates())
            tick_source_->Stop();
    }

    void CheckChangesInContentPosition()
    {
        int curr_x = scroller_x_.GetContentPosition();
        int curr_y = scroller_y_.GetContentPosition();
        if (last_content_pos_x_ != curr_x || last_content_pos_y_ != curr_y) {
            content_position_changed.emit(curr_x, curr_y);
        }
        last_content_pos_x_ = curr_x;
        last_content_pos_y_ = curr_y;
    }

    bool CanScrollHorizontally() const
    {
        return scrollable_directions_ == ScrollableDirectionsHorizontal
               || scrollable_directions_ == ScrollableDirectionsHorizontalAndVertical
               || (scrollable_directions_ == ScrollableDirectionsAuto
                   && scroller_x_.GetViewportLength() < scroller_x_.GetContentLength());
    }

    bool CanScrollVertically() const
    {
        return scrollable_directions_ == ScrollableDirectionsVertical
               || scrollable_directions_ == ScrollableDirectionsHorizontalAndVertical
               || (scrollable_directions_ == ScrollableDirectionsAuto
                   && scroller_y_.GetViewportLength() < scroller_y_.GetContentLength());
    }

    ScrollableDirections scrollable_directions_;
    std::unique_ptr<kinetic_scrolling::TickSourceInterface> tick_source_;
    KineticAxisScroller scroller_x_;
    KineticAxisScroller scroller_y_;
    int last_content_pos_x_;
    int last_content_pos_y_;
};

}

#endif
