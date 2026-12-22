

#include "RadioButton.h"
#include "AbstractCheckedButton.h"
#include "AbstractPaintLayer.h"
#include "/home/talles/Documentos/code/c++/nux/NuxCore/color/Color.h"
#include "GraphicsEngine.h"

#include "Painter.h"
#include "RadioButtonGroup.h"
#include "Rect.h"
#include <memory>
#include <string>

namespace nux
{
(RadioButton);

RadioButton::RadioButton(const std::string &str, bool state) : AbstractCheckedButton(str, state)
{
    block_changed_signal_ = false;
    radio_group_index_    = -1;
}

RadioButton::~RadioButton()
{
    if (radio_button_group_.IsValid() && radio_group_index_ != -1) {
        radio_button_group_->DisconnectButton(this);

        if (radio_button_group_->GetNumButtons() == 0) {

            radio_button_group_->
        }
    }
}

void RadioButton::Draw(GraphicsEngine &graphics_engine, bool )
{
    Geometry base = GetGeometry();
    graphics_engine.PushClippingRectangle(base);

    InteractState is;
    is.is_on = active_;

    if (visual_state_ == VISUAL_STATE_PRESSED) {
        is.is_focus = true;
    } else if (visual_state_ == VISUAL_STATE_PRELIGHT) {
        is.is_prelight = true;
    } else {
        is.is_focus    = false;
        is.is_prelight = false;
    }

    GetPainter().PushPaintLayerStack();
    {
        GetPainter().PaintRadioButton(graphics_engine, check_area_->GetGeometry(), is,
                                      RGB(0xff000000));
        static_text_->ProcessDraw(graphics_engine, true);
    }
    GetPainter().PopPaintLayerStack();

    graphics_engine.PopClippingRectangle();
}

void RadioButton::RecvClick(int , int , unsigned long ,
                            unsigned long )
{
    if (radio_button_group_.IsValid()) {
        block_changed_signal_ = true;
        radio_button_group_->NotifyClick(this);
        block_changed_signal_ = false;

        state_change.emit(this);
        click.emit(this);
    } else {
        active_ = !active_;
        click.emit(this);
    }
}

void RadioButton::Activate()
{
    if (radio_button_group_.IsValid()) {
        radio_button_group_->SetActiveButton(this, true);
        return;
    }
    SetStatePrivate(true);
}

void RadioButton::Deactivate()
{
    if (radio_button_group_.IsValid()) {


        return;
    }
    SetStatePrivate(false);
}

void RadioButton::SetRadioButtonGroup(RadioButtonGroup *radio_button_group)
{
    if (radio_button_group_.IsValid() && radio_button_group_.get() == radio_button_group)
        return;

    if (radio_button_group_.IsValid()) {
        radio_button_group_.Release();
    }

    if (radio_button_group) {
        radio_button_group_ = std::weak_ptr<RadioButtonGroup>(radio_button_group);
    }
}

std::weak_ptr<RadioButtonGroup> RadioButton::GetRadioButtonGroup() { return radio_button_group_; }

void RadioButton::SetStatePrivate(bool state) { active_ = state; }

void RadioButton::SetStatePrivate(bool state, bool emit_signal)
{
    active_ = state;
    if (emit_signal && !block_changed_signal_) {
        state_change.emit(this);
    }
}
}
