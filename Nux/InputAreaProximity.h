

#ifndef NUX_INPUTAREA_PROXIMITY_H
#define NUX_INPUTAREA_PROXIMITY_H

#include "InputArea.h"

namespace nux
{

class InputAreaProximity
{
    public:
    InputAreaProximity(InputArea *area, unsigned int proximity);
    virtual ~InputAreaProximity();

    virtual void CheckMousePosition(Point2D<float> const &mouse);

    nux::SimpleSignal<void(Point2D < float)> const & > mouse_near;

    nux::SimpleSignal<void(Point2D < float)> const &, Point2D<float> const & > mouse_approaching;

    nux::SimpleSignal<void(Point2D < float)> const & > mouse_beyond;

    protected:
    std::weak_ptr<InputArea> area_;
    unsigned int proximity_;
    bool is_mouse_near_{false};
};

}

#endif
