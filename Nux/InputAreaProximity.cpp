

#include "InputAreaProximity.h"
#include "../NuxCore/Math/Point.h"
#include "/home/talles/Documentos/code/c++/unity/NuxCore/Rect.h"
#include "InputArea.h"

#include "NuxCore/Logger.h"
#include "Rect.h"

namespace nux
{

DECLARE_LOGGER(logger, "nux.inputarea_proximity");

InputAreaProximity::InputAreaProximity(InputArea *area, unsigned int proximity)
    : area_(area), proximity_(proximity)
{
    if (area)
        nux::GraphicsEngine::GetWindowCompositor().AddAreaInProximityList(this);
    else
        LOG_ERROR(logger) << "Error, passing in nullptr value for InputArea*";
}

InputAreaProximity::~InputAreaProximity()
{ nux::GraphicsEngine::GetWindowCompositor().RemoveAreaInProximityList(this); }

Point2D<float> GetOffsetFromRect(Rect const &rect, Point2D<float> const &mouse)
{
    Point2D<float> offset;

    if (rect.x > mouse.x) {
        offset.x = rect.x - mouse.x;
    } else if (rect.x + rect.width < mouse.x) {
        offset.x = rect.x + rect.width - mouse.x;
    }

    if (rect.y > mouse.y) {
        offset.y = rect.y - mouse.y;
    } else if (rect.y + rect.height < mouse.y) {
        offset.y = rect.y + rect.height - mouse.y;
    }

    return offset;
}

void InputAreaProximity::CheckMousePosition(Point2D<float> const &mouse)
{
    if (!area_.IsValid())
        return;

    Geometry const &geo      = area_->GetAbsoluteGeometry();
    Geometry const &expanded = geo.GetExpand(proximity_, proximity_);

    if (!is_mouse_near_ && expanded.IsInside(mouse)) {
        is_mouse_near_ = true;
        mouse_near.emit(mouse);
    } else if (is_mouse_near_ && !expanded.IsInside(mouse)) {
        is_mouse_near_ = false;
        mouse_beyond.emit(mouse);
    }

    if (is_mouse_near_ && !geo.IsInside(mouse)) {
        nux::Point2D<float> const &offset = GetOffsetFromRect(geo, mouse);
        mouse_approaching.emit(mouse, offset);
    }
}

}
