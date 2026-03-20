

#include "../NuxGraphics/Events.h"
#include "VirtualKeyCodes.h"
#include <cstring>

namespace nux
{
MouseButton GetEventButton(unsigned long button_state)
{
    if ((button_state & NUX_EVENT_BUTTON1_DOWN) || (button_state & NUX_EVENT_BUTTON1_UP))
        return NUX_MOUSE_BUTTON1;
    else if ((button_state & NUX_EVENT_BUTTON2_DOWN) || (button_state & NUX_EVENT_BUTTON2_UP))
        return NUX_MOUSE_BUTTON2;
    else if ((button_state & NUX_EVENT_BUTTON3_DOWN) || (button_state & NUX_EVENT_BUTTON3_UP))
        return NUX_MOUSE_BUTTON3;
    else if ((button_state & NUX_EVENT_BUTTON4_DOWN) || (button_state & NUX_EVENT_BUTTON4_UP))
        return NUX_MOUSE_BUTTON4;

    return NUX_INVALID_MOUSE_BUTTON;
}

bool GetButtonState(unsigned long button_state, MouseButton button)
{
    if (button == NUX_MOUSE_BUTTON1)
        return (button_state & NUX_STATE_BUTTON1_DOWN);
    else if (button == NUX_MOUSE_BUTTON2)
        return (button_state & NUX_STATE_BUTTON2_DOWN);
    else if (button == NUX_MOUSE_BUTTON3)
        return (button_state & NUX_STATE_BUTTON3_DOWN);
    else if (button == NUX_MOUSE_BUTTON4)
        return (button_state & NUX_STATE_BUTTON4_DOWN);

    return false;
}

bool GetKeyModifierState(unsigned long key_modifiers_states, KeyModifier key_modifier)
{ return ((key_modifiers_states & key_modifier) != 0); }

Event::Event()
{
    memset(text, 0, sizeof(text));
    dtext = nullptr;

    for (unsigned long &i : VirtualKeycodeState) {
        i = 0;
    }

    ascii_code       = 0;
    virtual_code     = 0;
    key_modifiers    = 0;
    key_repeat_count = 0;
    mouse_state      = 0;
    x                = -1;
    y                = -1;
    x_root           = 0;
    y_root           = 0;
    dx               = 0;
    dy               = 0;
    clicks           = 0;
    is_click         = 0;
    wheel_delta      = 0;
}

void Event::Reset()
{
    type = NUX_NO_EVENT;
    memset(text, 0, sizeof(text));

    delete[] dtext;
    dtext = nullptr;

    key_repeat_count = 0;
    key_modifiers    = 0;
    wheel_delta      = 0;
}

int Event::GetX() const { return x; }
int Event::GetY() const { return y; }
int Event::GetRootX() const { return x_root; }
int Event::GetRootY() const { return y_root; }
int Event::GetDeltaX() const { return dx; }
int Event::GetDeltaY() const { return dy; }

unsigned long Event::GetKeyState() const { return key_modifiers; }

unsigned long Event::GetMouseState() const { return mouse_state; }

MouseButton Event::GetEventButton() const
{
    if ((mouse_state & NUX_EVENT_BUTTON1_DOWN) || (mouse_state & NUX_EVENT_BUTTON1_UP))
        return NUX_MOUSE_BUTTON1;
    else if ((mouse_state & NUX_EVENT_BUTTON2_DOWN) || (mouse_state & NUX_EVENT_BUTTON2_UP))
        return NUX_MOUSE_BUTTON2;
    else if ((mouse_state & NUX_EVENT_BUTTON3_DOWN) || (mouse_state & NUX_EVENT_BUTTON3_UP))
        return NUX_MOUSE_BUTTON3;
    else if ((mouse_state & NUX_EVENT_BUTTON4_DOWN) || (mouse_state & NUX_EVENT_BUTTON4_UP))
        return NUX_MOUSE_BUTTON4;

    return NUX_INVALID_MOUSE_BUTTON;
}

bool Event::GetButtonState(MouseButton button) const
{
    if (button == 1)
        return (mouse_state & NUX_STATE_BUTTON1_DOWN);
    else if (button == 2)
        return (mouse_state & NUX_STATE_BUTTON2_DOWN);
    else if (button == 3)
        return (mouse_state & NUX_STATE_BUTTON3_DOWN);
    else if (button == 4)
        return (mouse_state & NUX_STATE_BUTTON4_DOWN);

    return false;
}

bool Event::GetKeyModifierState(KeyModifier key_modifier) const
{ return ((key_modifiers & key_modifier) != 0); }

unsigned long Event::GetKeySym() const { return 0; }

unsigned short Event::GetKeyRepeatCount() const { return key_repeat_count; }

const char *Event::GetText() const { return dtext; }

unsigned long Event::GetVirtualKeyState(unsigned long VirtualKey) const
{
    if (VirtualKey >= NUX_MAX_VK)
        return 0;

    if (VirtualKey <= 0)
        return 0;

    return VirtualKeycodeState[VirtualKey];
}

bool Event::IsShiftDown() const { return (key_modifiers & NUX_STATE_SHIFT); }

bool Event::IsconstrolDown() const { return (key_modifiers & NUX_STATE_CTRL); }

bool Event::IsCapsLockDown() const { return (key_modifiers & NUX_STATE_CAPS_LOCK); }

bool Event::IsAltDown() const { return (key_modifiers & NUX_STATE_ALT); }

bool Event::IsNumLockDown() const { return (key_modifiers & NUX_STATE_NUMLOCK); }

bool Event::IsScrollLockDown() const { return (key_modifiers & NUX_STATE_SCROLLLOCK); }

bool Event::IsSuperKeyDown() const { return (key_modifiers & NUX_STATE_SCROLLLOCK); }

}
