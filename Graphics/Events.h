

#ifndef EVENTS_H
#define EVENTS_H

#include "VirtualKeyCodes.h"

    namespace nux
{
const long I_ExposureMask           = (1L << 15);
const long I_StructureNotifyMask    = (1L << 17);
const long I_SubstructureNotifyMask = (1L << 19);

#define NUX_BackSpace NUX_VK_BACK
#define NUX_Tab       NUX_VK_TAB
#define NUX_Clear     NUX_VK_CLEAR
#define NUX_Enter     NUX_VK_ENTER
#define NUX_Shift_L   NUX_VK_SHIFT
#define NUX_Control_L NUX_VK_CONTROL
#define NUX_Alt_L     NUX_VK_MENU
#define NUX_Pause     NUX_VK_PAUSE
#define NUX_Caps_Lock NUX_VK_CAPITAL
#define NUX_Escape    NUX_VK_ESCAPE
#define NUX_SpaceBar  NUX_VK_SPACE
#define NUX_Page_Up   NUX_VK_PAGE_UP
#define NUX_Page_Down NUX_VK_PAGE_DOWN
#define NUX_End       NUX_VK_END
#define NUX_Home      NUX_VK_HOME
#define NUX_Left      NUX_VK_LEFT
#define NUX_Up        NUX_VK_UP
#define NUX_Right     NUX_VK_RIGHT
#define NUX_Down      NUX_VK_DOWN
#define NUX_Print     NUX_VK_SNAPSHOT
#define NUX_Insert    NUX_VK_INSERT
#define NUX_Delete    NUX_VK_DELETE
#define NUX_LWin      NUX_VK_LWIN
#define NUX_RWin      NUX_VK_RWIN
#define NUX_APPS      NUX_VK_APPS
#define NUX_Multiply  NUX_VK_MULTIPLY
#define NUX_Add       NUX_VK_ADD
#define NUX_Subtract  NUX_VK_SUBTRACT
#define NUX_Decimal   NUX_VK_DECIMAL
#define NUX_Divide    NUX_VK_DIVIDE
#define NUX_Numlock   NUX_VK_NUMLOCK
#define NUX_Scroll    NUX_VK_SCROLL

#define NUX_Shift_R   (0xff00 | NUX_VK_SHIFT)
#define NUX_Control_R (0xff00 | NUX_VK_CONTROL)
#define NUX_Alt_R     (0xff00 | NUX_VK_MENU)

#define NUX_KP_DOWN  0xFF99
#define NUX_KP_UP    0xFF97
#define NUX_KP_LEFT  0xFF96
#define NUX_KP_RIGHT 0xFF98

#define NUX_F1  NUX_VK_F1
#define NUX_F2  NUX_VK_F2
#define NUX_F3  NUX_VK_F3
#define NUX_F4  NUX_VK_F4
#define NUX_F5  NUX_VK_F5
#define NUX_F6  NUX_VK_F6
#define NUX_F7  NUX_VK_F7
#define NUX_F8  NUX_VK_F8
#define NUX_F9  NUX_VK_F9
#define NUX_F10 NUX_VK_F10
#define NUX_F11 NUX_VK_F11
#define NUX_F12 NUX_VK_F12
#define NUX_F13 NUX_VK_F13
#define NUX_F14 NUX_VK_F14
#define NUX_F15 NUX_VK_F15
#define NUX_F16 NUX_VK_F16
#define NUX_F17 NUX_VK_F17
#define NUX_F18 NUX_VK_F18
#define NUX_F19 NUX_VK_F19
#define NUX_F20 NUX_VK_F20
#define NUX_F21 NUX_VK_F21
#define NUX_F22 NUX_VK_F22
#define NUX_F23 NUX_VK_F23
#define NUX_F24 NUX_VK_F24

#define NUX_EVENT_BUTTON1_UP 0x00001000
#define NUX_EVENT_BUTTON2_UP 0x00002000
#define NUX_EVENT_BUTTON3_UP 0x00004000
#define NUX_EVENT_BUTTON4_UP 0x00008000

#define NUX_EVENT_BUTTON1_DOWN 0x00010000
#define NUX_EVENT_BUTTON2_DOWN 0x00020000
#define NUX_EVENT_BUTTON3_DOWN 0x00040000
#define NUX_EVENT_BUTTON4_DOWN 0x00080000

#define NUX_EVENT_BUTTON1 0x00010000
#define NUX_EVENT_BUTTON2 0x00020000
#define NUX_EVENT_BUTTON3 0x00040000
#define NUX_EVENT_BUTTON4 0x00080000

#define NUX_EVENT_MOUSEWHEEL 0x00100000

#define NUX_STATE_FIRST_EVENT 0x00200000

#define NUX_STATE_BUTTON1_DOWN 0x01000000
#define NUX_STATE_BUTTON2_DOWN 0x02000000
#define NUX_STATE_BUTTON3_DOWN 0x04000000
#define NUX_STATE_BUTTON4_DOWN 0x08000000

#define NUX_EVENT_BUTTON1_DBLCLICK 0x10000000
#define NUX_EVENT_BUTTON2_DBLCLICK 0x20000000
#define NUX_EVENT_BUTTON3_DBLCLICK 0x40000000

#define NUX_MOUSEWHEEL_DELTA 120

        using uchar = unsigned char;
    using ulong     = unsigned long;

    struct EventToNameStruct {
        int event;
        const char *EventName;
    };

    enum MouseButton {
        MOUSE_BUTTON_INVALID = 0,
        MOUSE_BUTTON1        = 1,
        MOUSE_BUTTON2        = 2,
        MOUSE_BUTTON3        = 3,
        MOUSE_BUTTON4        = 4,
        MOUSE_BUTTON5        = 5,
        MOUSE_BUTTON6        = 6,
        MOUSE_BUTTON7        = 7,

        NUX_INVALID_MOUSE_BUTTON = MOUSE_BUTTON_INVALID,
        NUX_MOUSE_BUTTON1        = MOUSE_BUTTON1,
        NUX_MOUSE_BUTTON2        = MOUSE_BUTTON2,
        NUX_MOUSE_BUTTON3        = MOUSE_BUTTON3,
        NUX_MOUSE_BUTTON4        = MOUSE_BUTTON4,
        NUX_MOUSE_BUTTON5        = MOUSE_BUTTON5,
        NUX_MOUSE_BUTTON6        = MOUSE_BUTTON6,
        NUX_LEFT_MOUSE           = NUX_MOUSE_BUTTON1,
        NUX_MIDDLE_MOUSE         = NUX_MOUSE_BUTTON2,
        NUX_RIGHT_MOUSE          = NUX_MOUSE_BUTTON3,
    };

enum KeyModifier {
    KEY_MODIFIER_SHIFT      = 0x00010000,
    KEY_MODIFIER_CAPS_LOCK  = 0x00020000,
    KEY_MODIFIER_CTRL       = 0x00040000,
    KEY_MODIFIER_ALT        = 0x00080000,
    KEY_MODIFIER_NUMLOCK    = 0x00100000,
    KEY_MODIFIER_SUPER      = 0x00200000,
    KEY_MODIFIER_SCROLLLOCK = 0x00400000,

        NUX_STATE_SHIFT      = KEY_MODIFIER_SHIFT,
        NUX_STATE_CAPS_LOCK  = KEY_MODIFIER_CAPS_LOCK,
        NUX_STATE_CTRL       = KEY_MODIFIER_CTRL,
        NUX_STATE_ALT        = KEY_MODIFIER_ALT,
        NUX_STATE_NUMLOCK    = KEY_MODIFIER_NUMLOCK,
        NUX_STATE_SUPER      = KEY_MODIFIER_SUPER,
        NUX_STATE_SCROLLLOCK = KEY_MODIFIER_SCROLLLOCK,
    };

    enum EventType {
        EVENT_NONE = 0,
        EVENT_MOUSE_DOWN,
        EVENT_MOUSE_UP,
        EVENT_MOUSE_MOVE,
        EVENT_MOUSE_DOUBLECLICK,
        EVENT_MOUSE_WHEEL,
        EVENT_MOUSE_CANCEL,
        EVENT_KEY_DOWN,
        EVENT_KEY_UP,
        EVENT_WINDOW_SIZE_CONFIGURATION,
        EVENT_WINDOW_MAP,
        EVENT_WINDOW_UNMAP,
        EVENT_NC_WINDOW_CONFIGURATION,
        EVENT_WINDOW_ENTER_FOCUS,
        EVENT_WINDOW_EXIT_FOCUS,
        EVENT_WINDOW_DIRTY,
        EVENT_WINDOW_MOUSELEAVE,
        EVENT_DESTROY_WINDOW,
        EVENT_TERMINATE_APP,
        EVENT_TAKE_FOCUS,

        EVENT_DND_MOVE,
        EVENT_DND_DROP,
        EVENT_DND_ENTER,

        EVENT_DND_LEAVE,

        EVENT_DND_ENTER_WINDOW,

        EVENT_DND_LEAVE_WINDOW,

        NUX_NO_EVENT                = EVENT_NONE,
        NUX_MOUSE_PRESSED           = EVENT_MOUSE_DOWN,
        NUX_MOUSE_RELEASED          = EVENT_MOUSE_UP,
        NUX_MOUSE_MOVE              = EVENT_MOUSE_MOVE,
        NUX_MOUSE_DOUBLECLICK       = EVENT_MOUSE_DOUBLECLICK,
        NUX_MOUSE_WHEEL             = EVENT_MOUSE_WHEEL,
        NUX_MOUSEWHEEL              = EVENT_MOUSE_WHEEL,
        NUX_KEYDOWN                 = EVENT_KEY_DOWN,
        NUX_KEYUP                   = EVENT_KEY_UP,
        NUX_SIZE_CONFIGURATION      = EVENT_WINDOW_SIZE_CONFIGURATION,
        NUX_WINDOW_MAP              = EVENT_WINDOW_MAP,
        NUX_WINDOW_UNMAP            = EVENT_WINDOW_UNMAP,
        NUX_NC_WINDOW_CONFIGURATION = EVENT_NC_WINDOW_CONFIGURATION,
        NUX_WINDOW_ENTER_FOCUS      = EVENT_WINDOW_ENTER_FOCUS,
        NUX_WINDOW_EXIT_FOCUS       = EVENT_WINDOW_EXIT_FOCUS,
        NUX_WINDOW_DIRTY            = EVENT_WINDOW_DIRTY,
        NUX_WINDOW_MOUSELEAVE       = EVENT_WINDOW_MOUSELEAVE,
        NUX_DESTROY_WINDOW          = EVENT_DESTROY_WINDOW,
        NUX_TERMINATE_APP           = EVENT_TERMINATE_APP,
        NUX_TAKE_FOCUS              = EVENT_TAKE_FOCUS,

        NUX_DND_MOVE  = EVENT_DND_MOVE,
        NUX_DND_DROP  = EVENT_DND_DROP,
        NUX_DND_ENTER = EVENT_DND_ENTER,

        NUX_DND_LEAVE = EVENT_DND_LEAVE,

        NUX_DND_ENTER_WINDOW = EVENT_DND_ENTER_WINDOW,

        NUX_DND_LEAVE_WINDOW = EVENT_DND_LEAVE_WINDOW,

    };

    using NuxEventType = EventType;

    MouseButton GetEventButton(unsigned long button_state);

    bool GetButtonState(unsigned long button_state, MouseButton button);

    bool GetKeyModifierState(unsigned long key_modifiers_states, KeyModifier key_modifier);

#define NUX_EVENT__BUFFER_SIZE 16

        class Event
    {
        public:
        Event();

        void Reset();

        [[nodiscard]] int GetX() const;
        [[nodiscard]] int GetY() const;
        [[nodiscard]] int GetRootX() const;
        [[nodiscard]] int GetRootY() const;
        [[nodiscard]] int GetDeltaX() const;
        [[nodiscard]] int GetDeltaY() const;
        [[nodiscard]] unsigned long GetKeyState() const;
        [[nodiscard]] unsigned long GetMouseState() const;

        [[nodiscard]] bool IsShiftDown() const;
        [[nodiscard]] bool IsconstrolDown() const;
        [[nodiscard]] bool IsCapsLockDown() const;
        [[nodiscard]] bool IsAltDown() const;
        [[nodiscard]] bool IsNumLockDown() const;
        [[nodiscard]] bool IsScrollLockDown() const;
        [[nodiscard]] bool IsSuperKeyDown() const;

        [[nodiscard]] MouseButton GetEventButton() const;

        [[nodiscard]] bool GetButtonState(MouseButton button) const;

        [[nodiscard]] bool GetKeyModifierState(KeyModifier key_modifier) const;

        [[nodiscard]] unsigned long GetKeySym() const;
        [[nodiscard]] unsigned short GetKeyRepeatCount() const;
        [[nodiscard]] const char *GetText() const;

        [[nodiscard]] unsigned long GetVirtualKeyState(unsigned long VirtualKey) const;

        unsigned long VirtualKeycodeState[NUX_MAX_VK];
        int width, height;
        unsigned int ascii_code;
        int virtual_code;

        int x;
        int y;
        int x_root;
        int y_root;
        int dx;
        int dy;
        int clicks;
        int is_click;

        int wheel_delta;

        char text[NUX_EVENT__BUFFER_SIZE];
        char *dtext;
        unsigned long key_modifiers;

        unsigned long mouse_state;
        unsigned short key_repeat_count;
        EventType type;
    };

    enum DndAction {
        DNDACTION_NONE,
        DNDACTION_COPY,
        DNDACTION_MOVE,
        DNDACTION_LINK,
        DNDACTION_ASK,
        DNDACTION_PRIVATE
    };

    class GraphicsDisplay
    {
        public:
        struct LastEvent {
            unsigned long x11_timestamp = 0;
        };
        LastEvent GetCurrentEvent() { return {}; }
    };

    inline GraphicsDisplay *GetGraphicsDisplay()
    {
        static GraphicsDisplay display;
        return &display;
    }
};

#endif
