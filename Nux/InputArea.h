#ifndef INPUTAREA_H
#define INPUTAREA_H

#include "Area.h"

#include "../NuxGraphics/Events.h"
#include "../NuxGraphics/GraphicsEngine.h"
#include "NuxCore/color/Color.h"

namespace nux
{
    class InputArea;

    using CoreArea = InputArea;

    class InputArea : public Area
    {
    public:
        InputArea();
        ~InputArea() override;

        virtual void OnDraw(GraphicsEngine& graphics_engine, bool force_draw);

        virtual void OverlayDrawing(GraphicsEngine&)
        {
        }

        bool HasKeyboardFocus();

        bool MouseFocusOnOtherArea();
        void CaptureMouseDownAnyWhereElse(bool b);
        [[nodiscard]] bool IsCaptureMouseDownAnyWhereElse() const;

        Area* FindAreaUnderMouse(const Point2D<float>& mouse_position,
                                 NuxEventType event_type) override;
        Area* FindKeyFocusArea(unsigned int key_symbol, unsigned long x11_key_code,
                               unsigned long special_keys_state) override;

        [[nodiscard]] virtual bool AcceptKeyNavFocus() const;

        void SetTrackChildMouseEvents(bool enable);

        [[nodiscard]] bool IsTrackingChildMouseEvents() const;

        virtual bool ChildMouseEvent(const Event& event);

    protected:
    private:
        bool _dnd_enabled_as_source;
        bool _dnd_enabled_as_target;

    public:
        void SetKeyboardReceiverIgnoreMouseDownOutside(bool ignore_mouse_down_outside);

        void SetAcceptKeyNavFocusOnMouseDown(bool accept);
        void SetAcceptKeyNavFocusOnMouseEnter(bool accept);

        bool KeyboardReceiverIgnoreMouseDownOutside();

        [[nodiscard]] bool IsArea() const override { return true; }

        void GrabPointer();
        void GrabKeyboard();
        void UnGrabPointer();
        void UnGrabKeyboard();
        bool OwnsPointerGrab();
        bool OwnsKeyboardGrab();

        bool IsMouseOwner();

        bool IsMouseInside();

        void EnableDoubleClick(bool double_click);

        [[nodiscard]] bool DoubleClickEnabled() const;

        bool mouse_in_;

        void HandleDndEnter() { ProcessDndEnter(); }
        void HandleDndLeave() { ProcessDndLeave(); }

    private:
        long ProcessEventInExclusiveMode(Event& event, long TraverseInfo, long ProcessEventInfo);

        void HandleDndMove(Event& event);
        void HandleDndDrop(Event& event);

        RGB area_color_;

        int _dnd_safety_x;
        int _dnd_safety_y;

    protected:
        bool _capture_mouse_down_any_where_else;
        bool _double_click;

        bool _keyboard_receiver_ignore_mouse_down_outside;

        bool accept_key_nav_focus_on_mouse_down_{true};
        bool accept_key_nav_focus_on_mouse_enter_{false};

        virtual void ProcessDndMove(int x, int y, std::list<char*> mimes);
        virtual void ProcessDndDrop(int x, int y);
        virtual void ProcessDndEnter();
        virtual void ProcessDndLeave();

        void SetDndEnabled(bool as_source, bool as_target);

        void StartDragAsSource();

    public:
        sigc::signal<void(int ,int ,int ,int ,unsigned long ,unsigned long)> mouse_move;

        sigc::signal<void(int ,int ,unsigned long,unsigned long)> mouse_down;

        sigc::signal<void(int ,int ,unsigned long,unsigned long)> mouse_up;

        sigc::signal<void(int ,int ,unsigned long,unsigned long)> mouse_enter;

        sigc::signal<void(int ,int ,unsigned long,unsigned long)> mouse_leave;

        sigc::signal<void(int ,int ,unsigned long,unsigned long)> mouse_click;

        sigc::signal<void(int ,int ,unsigned long,unsigned long)> mouse_double_click;

        sigc::signal<void(int (int (int (int (unsigned long (unsigned long))))))> mouse_drag;

        sigc::signal<void(int, int, int,
                          unsigned long,
                          unsigned long)>
        mouse_wheel; // send(current X, current Y, delta X, delta Y)

        //! Signal emitted when the InputArea loses ownership over a pressed mouse.
        /*!
          Any actions or changes caused by the previous mouse_down should be reverted.
         */
        sigc::signal<void()> mouse_cancel;

        //! Signal emitted when the InputArea receives a key release event.
        sigc::signal<void(unsigned int (unsigned long (unsigned long)))> key_up;

        //! Signal emitted when the area gets the keyboard focus. The is a result of a
        //! mouse down event or a call to ForceStartFocus.
        sigc::signal<void()> begin_key_focus;
        //! Signal emitted when the area looses the keyboard focus.
        sigc::signal<void()> end_key_focus;

        sigc::signal<void(unsigned long, /*event type*/
                     unsigned long, /*event keysym*/
                     unsigned long, /*event state*/
                     const char*, /*character*/
                     unsigned short) /*key repeat count*/>
        key_down;

        //! Signal emitted when a mouse down event occurs outside of this area
        /*!
            If this area is inside the main layout, then the position is relative to
           the top left corner of the window. If this area is a BaseWindow, then the
           position is relative to the top left corner of the window. If this area is
           inside a BaseWindow, then the position is relative to the top left corner
           of the BaseWIndow.

            @param int    Position of the mouse down event.
            @param int    Position of the mouse down event.
            @param ulong  Mouse button states.
            @param ulong  Keyboard modifiers states.
        */
        sigc::signal<void(int ,int ,unsigned long,unsigned long)>
        mouse_down_outside_pointer_grab_area;

        sigc::signal<void(InputArea*)> start_keyboard_grab;
        sigc::signal<void(InputArea*)> end_keyboard_grab;

    protected:
        virtual bool AcceptKeyNavFocus();
        [[nodiscard]] virtual bool AcceptKeyNavFocusOnMouseDown() const;
        [[nodiscard]] virtual bool AcceptKeyNavFocusOnMouseEnter() const;

        // == Signals with 1 to 1 mapping to input device ==
        virtual void EmitMouseDownSignal(int x, int y, unsigned long mouse_button_state,
                                         unsigned long special_keys_state);
        virtual void EmitMouseUpSignal(int x, int y, unsigned long mouse_button_state,
                                       unsigned long special_keys_state);
        virtual void EmitMouseMoveSignal(int x, int y, int dx, int dy,
                                         unsigned long mouse_button_state,
                                         unsigned long special_keys_state);
        virtual void EmitMouseWheelSignal(int x, int y, int wheel_delta,
                                          unsigned long mouse_button_state,
                                          unsigned long special_keys_state);
        virtual void EmitKeyDownSignal(unsigned int key_symbol, unsigned long x11_key_code,
                                       unsigned long special_keys_state);
        virtual void EmitKeyUpSignal(unsigned int key_symbol, unsigned long x11_key_code,
                                     unsigned long special_keys_state);
        virtual void EmitKeyEventSignal(unsigned long event_type, unsigned int key_symbol,
                                        unsigned long special_keys_state, const char* text,
                                        int key_repeat_count);

        // == Interpreted signals ==

        // Mouse down + mouse move on an area
        virtual void EmitMouseDragSignal(int x, int y, int dx, int dy,
                                         unsigned long mouse_button_state,
                                         unsigned long special_keys_state);
        virtual void EmitMouseEnterSignal(int x, int y, unsigned long mouse_button_state,
                                          unsigned long special_keys_state);
        virtual void EmitMouseLeaveSignal(int x, int y, unsigned long mouse_button_state,
                                          unsigned long special_keys_state);

        virtual void EmitMouseClickSignal(int x, int y, unsigned long mouse_button_state,
                                          unsigned long special_keys_state);
        virtual void EmitMouseDoubleClickSignal(int x, int y, unsigned long mouse_button_state,
                                                unsigned long special_keys_state);

        virtual void EmitMouseDownOutsideArea(int x, int y, unsigned long mouse_button_state,
                                              unsigned long special_keys_state);

        virtual void EmitMouseCancelSignal();

    private:
        bool is_tracking_child_mouse_events_{false};
    };
} // namespace nux

#endif // INPUTAREA_H
