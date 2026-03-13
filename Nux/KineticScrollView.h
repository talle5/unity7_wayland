

#ifndef NUX_KINETIC_SCROLL_VIEW_H
#define NUX_KINETIC_SCROLL_VIEW_H

#include "../Nux/KineticScrolling/KineticScroller.h"
#include "../Nux/KineticScrolling/KineticScrollingEnums.h"
#include "../Nux/View.h"
#include "../NuxGraphics/Events.h"
#include "../NuxGraphics/GraphicsEngine.h"

namespace nux
{

class KineticScrollView : public View
{
    public:
    KineticScrollView();
    virtual ~KineticScrollView();

    void SetScrollableDirections(ScrollableDirections scrollable_directions);

    void SetBoundsBehavior(BoundsBehavior bounds_behavior);

    virtual bool ChildMouseEvent(const Event &event);

    protected:
    virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw);
    virtual void DrawContent(GraphicsEngine &graphics_engine, bool force_draw);
    virtual long PostLayoutManagement(long LayoutResult);
    virtual void PostResizeGeometry();

    private:
    void OnMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void OnMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void OnMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                     unsigned long key_flags);
    void SetLayoutTranslation(int x, int y);

    KineticScroller scroller_;

    bool mouse_pressed_on_child_;
    int last_child_mouse_position_x_;
    int last_child_mouse_position_y_;
};

}

#endif
