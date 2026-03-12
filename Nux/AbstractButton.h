

#ifndef ABSTRACTBUTTON_H
#define ABSTRACTBUTTON_H

#include "../NuxCore/Property.h"
#include "../NuxCore/color/Colors.h"
#include "View.h"
#include <string>

namespace nux
{
class StaticText;

enum ButtonVisualState {
    VISUAL_STATE_PRESSED  = 0,
    VISUAL_STATE_NORMAL   = 1,
    VISUAL_STATE_PRELIGHT = 2,
    VISUAL_STATE_DISABLED = 3
};



class AbstractButton : public View
{
    protected:

    bool active_;

    bool mouse_pressed_;


    ButtonVisualState visual_state_{VISUAL_STATE_NORMAL};


    std::string label_;
    RGB label_color_;
    StaticText *static_text_;
    int label_font_size_;
    bool same_size_as_content_;
    int pre_layout_width_;
    int pre_layout_height_;

    public:
    AbstractButton()  
    {
        active_               = false;
        mouse_pressed_        = false;
        static_text_          = nullptr;
        label_color_          = color::White;
        same_size_as_content_ = false;
        label_font_size_      = 0;

        mouse_click.connect([this](auto const([this](auto const&... args) { RecvClick(args...); })... args) { RecvClick(args...); });
        mouse_down.connect([this](auto const([this](auto const&... args) { RecvMouseDown(args...); })... args) { RecvMouseDown(args...); });
        mouse_double_click.connect([this](auto const([this](auto const&... args) { RecvMouseDown(args...); })... args) { RecvMouseDown(args...); });
        mouse_up.connect([this](auto const([this](auto const&... args) { RecvMouseUp(args...); })... args) { RecvMouseUp(args...); });
        mouse_move.connect([this](auto const([this](auto const&... args) { RecvMouseMove(args...); })... args) { RecvMouseMove(args...); });
        mouse_enter.connect([this](auto const([this](auto const&... args) { RecvMouseEnter(args...); })... args) { RecvMouseEnter(args...); });
        mouse_leave.connect([this](auto const([this](auto const&... args) { RecvMouseLeave(args...); })... args) { RecvMouseLeave(args...); });
    }

    ~AbstractButton() override = default;

    [[nodiscard]] bool Active() const { return active_; }

    void SetActive(bool active)
    {
        if (active)
            Activate();
        else
            Deactivate();
    }

    sigc::signal<void(AbstractButton *)> visual_state_change;



    ButtonVisualState GetVisualState() { return visual_state_; }

    void RecvMouseUp(int , int , unsigned long ,
                     unsigned long )
    {
        if (IsMousePointerInside()) {
            visual_state_ = VISUAL_STATE_PRELIGHT;
        } else {
            visual_state_ = VISUAL_STATE_NORMAL;
        }

        mouse_pressed_ = false;
        visual_state_change.emit(this);
    }

    void RecvMouseDown(int , int , unsigned long ,
                       unsigned long )
    {
        visual_state_  = VISUAL_STATE_PRESSED;
        mouse_pressed_ = true;
        visual_state_change.emit(this);
    }

    void RecvMouseMove(int , int , int , int ,
                       unsigned long , unsigned long )
    {
    }

    void RecvMouseEnter(int , int , unsigned long ,
                        unsigned long )
    {
        if (mouse_pressed_) {
            visual_state_ = VISUAL_STATE_PRESSED;
        } else {
            visual_state_ = VISUAL_STATE_PRELIGHT;
        }

        visual_state_change.emit(this);
    }

    void RecvMouseLeave(int , int , unsigned long ,
                        unsigned long )
    {
        visual_state_ = VISUAL_STATE_NORMAL;
        visual_state_change.emit(this);
    }

    void SetLabelColor(const RGB &color)
    {
        label_color_ = color;
        if (static_text_)
            static_text_->SetTextColor(label_color_);
    }

    RGB GetLabelColor() { return label_color_; }

    [[nodiscard]] ButtonVisualState GetVisualState() const { return visual_state_; }

    void SetLabelFontSize(int point)
    {
        if (point < 0)
            return;

        label_font_size_ = point;
        if (static_text_) {
            static_text_->SetTextPointSize(label_font_size_);
            ComputeContentSize();
        }
    }

    [[nodiscard]] int GetLabelFontSize() const { return label_font_size_; }
};
}

#endif
