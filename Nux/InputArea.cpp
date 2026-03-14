#include "InputArea.h"
#include "/home/talles/Documentos/code/c++/unity/NuxCore/Math/Point.h"
#include "Area.h"
#include "../NuxGraphics/Events.h"
#include "../NuxGraphics/GraphicsEngine.h"
#include <glib.h>

namespace nux
{

InputArea::InputArea()
    : area_color_(1, 1, 1) 
{
    Area::SetGeometry(0, 0, 1, 1);

    mouse_in_                          = false;
    _capture_mouse_down_any_where_else = false;
    _double_click                      = false;

    _dnd_enabled_as_source = false;
    _dnd_enabled_as_target = false;

    _keyboard_receiver_ignore_mouse_down_outside = false;
}

InputArea::~InputArea()
{
    // GTK4 liberta os recursos nativos de input.
}

void InputArea::OnDraw(GraphicsEngine &, bool) {}

bool InputArea::HasKeyboardFocus()
{ return true;}

bool InputArea::IsMouseInside() { return mouse_in_; }

bool InputArea::MouseFocusOnOtherArea() { return false; }

void InputArea::CaptureMouseDownAnyWhereElse(bool b) { _capture_mouse_down_any_where_else = b; }

bool InputArea::IsCaptureMouseDownAnyWhereElse() const
{ return _capture_mouse_down_any_where_else; }

Area *InputArea::FindAreaUnderMouse(const Point2D<float> &mouse_position, NuxEventType event_type)
{
    if (TestMousePointerInclusion(mouse_position, event_type)) {
        return this;
    }
    return nullptr;
}

Area *InputArea::FindKeyFocusArea(unsigned int key_symbol, unsigned long x11_key_code,
                                  unsigned long special_keys_state)
{
    if (has_key_focus_) {
        return this;
    } else if (next_object_to_key_focus_area_) {
        return next_object_to_key_focus_area_->FindKeyFocusArea(key_symbol, x11_key_code,
                                                                special_keys_state);
    }
    return nullptr;
}

bool InputArea::AcceptKeyNavFocus() { return false; }

bool InputArea::AcceptKeyNavFocusOnMouseDown() const
{ return accept_key_nav_focus_on_mouse_down_; }

bool InputArea::AcceptKeyNavFocusOnMouseEnter() const
{ return accept_key_nav_focus_on_mouse_enter_; }

void InputArea::SetAcceptKeyNavFocusOnMouseDown(bool accept)
{ accept_key_nav_focus_on_mouse_down_ = accept; }

void InputArea::SetAcceptKeyNavFocusOnMouseEnter(bool accept)
{ accept_key_nav_focus_on_mouse_enter_ = accept; }

bool InputArea::AcceptKeyNavFocus() const
{
    if (GetInputEventSensitivity() == false)
        return false;
    return true;
}

void InputArea::SetTrackChildMouseEvents(bool enable) { is_tracking_child_mouse_events_ = enable; }

bool InputArea::IsTrackingChildMouseEvents() const { return is_tracking_child_mouse_events_; }

bool InputArea::ChildMouseEvent(const Event &event) { return false; }

void InputArea::SetKeyboardReceiverIgnoreMouseDownOutside(bool ignore_mouse_down_outside)
{ _keyboard_receiver_ignore_mouse_down_outside = ignore_mouse_down_outside; }

// ========================================================
// GRABS: O GTK4 GERE O INPUT, DEIXAMOS VAZIO PARA COMPILAR
// ========================================================
void InputArea::GrabPointer() {}
void InputArea::UnGrabPointer() {}
void InputArea::GrabKeyboard() {}
void InputArea::UnGrabKeyboard() {}
bool InputArea::OwnsPointerGrab() { return false; }
bool InputArea::OwnsKeyboardGrab() { return false; }
bool InputArea::IsMouseOwner() { return false; }
void InputArea::ProcessDndMove(int, int, std::list<char*>) {}
void InputArea::ProcessDndDrop(int, int) {}
void InputArea::ProcessDndEnter() {}
void InputArea::ProcessDndLeave() {}
void InputArea::EmitMouseDownSignal(int, int, unsigned long, unsigned long) {}
void InputArea::EmitMouseUpSignal(int, int, unsigned long, unsigned long) {}
void InputArea::EmitMouseMoveSignal(int, int, int, int, unsigned long, unsigned long) {}
void InputArea::EmitMouseWheelSignal(int, int, int, unsigned long, unsigned long) {}
void InputArea::EmitKeyDownSignal(unsigned int, unsigned long, unsigned long) {}
void InputArea::EmitKeyUpSignal(unsigned int, unsigned long, unsigned long) {}
void InputArea::EmitKeyEventSignal(unsigned long, unsigned int, unsigned long, const char*, int) {}
void InputArea::EmitMouseDragSignal(int, int, int, int, unsigned long, unsigned long) {}
void InputArea::EmitMouseEnterSignal(int, int, unsigned long, unsigned long) {}
void InputArea::EmitMouseLeaveSignal(int, int, unsigned long, unsigned long) {}
void InputArea::EmitMouseClickSignal(int, int, unsigned long, unsigned long) {}
void InputArea::EmitMouseDoubleClickSignal(int, int, unsigned long, unsigned long) {}
void InputArea::EmitMouseDownOutsideArea(int, int, unsigned long, unsigned long) {}
void InputArea::EmitMouseCancelSignal() {}
} // namespace nux