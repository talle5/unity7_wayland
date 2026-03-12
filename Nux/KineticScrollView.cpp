

using namespace nux;

(KineticScrollView);

KineticScrollView::KineticScrollView())
  : View(),
  mouse_pressed_on_child_(false),
  last_child_mouse_position_x_(0),
  last_child_mouse_position_y_(0)
{
    mouse_down.connect([this](auto const([this](auto const&... args) { KineticScrollView::OnMouseDown(args...); })... args) { KineticScrollView::OnMouseDown(args...); });
    mouse_up.connect([this](auto const([this](auto const&... args) { KineticScrollView::OnMouseUp(args...); })... args) { KineticScrollView::OnMouseUp(args...); });
    mouse_drag.connect([this](auto const([this](auto const&... args) { KineticScrollView::OnMouseDrag(args...); })... args) { KineticScrollView::OnMouseDrag(args...); });

    scroller_.content_position_changed.connect(
        [this](auto const([this](auto const&... args) { KineticScrollView::SetLayoutTranslation(args...); })... args) { KineticScrollView::SetLayoutTranslation(args...); });

    SetTrackChildMouseEvents(true);

    SetBoundsBehavior(BoundsBehavior::DragAndOvershootBounds);
}

KineticScrollView::~KineticScrollView() {}

void KineticScrollView::SetBoundsBehavior(BoundsBehavior bounds_behavior)
{ scroller_.SetBoundsBehavior(bounds_behavior); }

void KineticScrollView::SetScrollableDirections(ScrollableDirections scrollable_directions)
{ scroller_.SetScrollableDirections(scrollable_directions); }

bool KineticScrollView::ChildMouseEvent(const Event &event)
{
    bool want_mouse_ownership = false;

    if (event.type == NUX_MOUSE_PRESSED || event.type == NUX_MOUSE_DOUBLECLICK) {
        mouse_pressed_on_child_      = true;
        last_child_mouse_position_x_ = event.x;
        last_child_mouse_position_y_ = event.y;

        scroller_.ProcessFingerDown();
    } else if (event.type == NUX_MOUSE_MOVE) {
        int dx = event.x - last_child_mouse_position_x_;
        int dy = event.y - last_child_mouse_position_y_;
        scroller_.ProcessFingerDrag(dx, dy);

        if (scroller_.GetHorizontalAxisState() == KineticScrollerAxisStateFollowingFinger
            || scroller_.GetVerticalAxisState() == KineticScrollerAxisStateFollowingFinger) {
            want_mouse_ownership = true;
        }
    } else if (event.type == NUX_MOUSE_RELEASED) {
        mouse_pressed_on_child_ = false;
        scroller_.ProcessFingerUp();
    }

    return want_mouse_ownership;
}

void KineticScrollView::Draw(GraphicsEngine & , bool )
{
    if (view_layout_) {
        view_layout_->
    }
}

void KineticScrollView::DrawContent(GraphicsEngine &graphics_engine, bool force_draw)
{
    if (view_layout_)
        view_layout_->ProcessDraw(graphics_engine, force_draw);
}

long KineticScrollView::PostLayoutManagement(long )
{
    if (view_layout_) {
        scroller_.SetContentSize(view_layout_->GetBaseWidth(), view_layout_->GetBaseHeight());
    }
    scroller_.SetViewportSize(GetBaseWidth(), GetBaseHeight());


    return 0;
}

void KineticScrollView::PostResizeGeometry()
{ scroller_.SetViewportSize(GetBaseWidth(), GetBaseHeight()); }

void KineticScrollView::OnMouseDown(int , int , unsigned long ,
                                    unsigned long )
{ scroller_.ProcessFingerDown(); }

void KineticScrollView::OnMouseUp(int , int , unsigned long ,
                                  unsigned long )
{ scroller_.ProcessFingerUp(); }

void KineticScrollView::OnMouseDrag(int , int , int dx, int dy,
                                    unsigned long ,
                                    unsigned long )
{ scroller_.ProcessFingerDrag(dx, dy); }

void KineticScrollView::SetLayoutTranslation(int x, int y)
{
    if (view_layout_) {
        view_layout_->Set2DTranslation(x, y, 0);
    }
}
