

#include "RadioButtonGroup.h"

namespace nux
{
(RadioButtonGroup);

RadioButtonGroup::RadioButtonGroup())
    : InitiallyUnownedObject(
          )
      ,
      active_button_index_(0)
{
}

RadioButtonGroup::~RadioButtonGroup()
{
    std::vector<std::weak_ptr<RadioButton> >::iterator it;

    for (it = radio_button_array_.begin(); it != radio_button_array_.end(); it++) {
        if ((*it).IsValid()) {
            (*it)->SetRadioButtonGroup(nullptr);
            (*it)->radio_group_index_ = -1;
        }
    }
}

void RadioButtonGroup::ConnectButton(RadioButton *radio)
{
    if (radio == nullptr) {
        return;
    }

    if (!radio->Type().IsDerivedFromType(RadioButton::StaticObjectType)) {
        return;
    }

    std::vector<std::weak_ptr<RadioButton> >::iterator it;

    for (it = radio_button_array_.begin(); it != radio_button_array_.end(); it++) {
        if ((*it).IsValid() && ((*it).get() == radio)) {

            return;
        }
    }

    size_t index = (unsigned int)radio_button_array_.size();

    if (index == 0) {

        if (radio->GetRadioButtonGroup().IsValid()) {

            radio->GetRadioButtonGroup()->DisconnectButton(radio);
        }

        radio->SetRadioButtonGroup(this);
        radio->radio_group_index_ = 0;
        radio->SetStatePrivate(true);
        radio_button_array_.push_back(std::weak_ptr<RadioButton>(radio));
        active_button_index_ = 0;
    } else {
        if (radio->GetRadioButtonGroup().IsValid()) {

            radio->GetRadioButtonGroup()->DisconnectButton(radio);
        }

        radio->SetRadioButtonGroup(this);
        radio->radio_group_index_ = index;


        radio->SetStatePrivate(false);
        radio_button_array_.push_back(std::weak_ptr<RadioButton>(radio));
    }
}

void RadioButtonGroup::DisconnectButton(RadioButton *radio)
{
    bool found        = false;
    size_t array_size = (unsigned int)radio_button_array_.size();
    std::vector<std::weak_ptr<RadioButton> >::iterator it;
    it = radio_button_array_.begin();
    size_t i;

    for (i = 0; i < array_size; i++, it++) {
        if (radio_button_array_[i] == radio) {
            radio->radio_group_index_ = -1;
            radio->SetStatePrivate(false);
            radio_button_array_.erase(it);
            found = true;
            break;
        }
    }

    if (found && (i - 1 > 0) && (!radio_button_array_.empty())) {

        radio_button_array_[i]->SetStatePrivate(true);
    }
}

int RadioButtonGroup::GetNumButtons()
{
    int count = 0;
    std::vector<std::weak_ptr<RadioButton> >::iterator it;
    for (it = radio_button_array_.begin(); it != radio_button_array_.end(); ++it) {
        if ((*it).IsValid()) {
            ++count;
        }
    }
    return count;
}

void RadioButtonGroup::NotifyClick(RadioButton *radio)
{
    std::vector<std::weak_ptr<RadioButton> >::iterator it;

    for (it = radio_button_array_.begin(); it != radio_button_array_.end(); ++it) {
        if ((*it).get() != radio) {
            if ((*it).IsValid()) {
                (*it)->SetStatePrivate(false, true);
            }
        } else {
            if ((*it).IsValid()) {
                (*it)->SetStatePrivate(true, true);
            }
        }
    }
}

void RadioButtonGroup::SetActiveButton(RadioButton *radio, bool emit_signal)
{
    std::vector<std::weak_ptr<RadioButton> >::iterator it
        = find(radio_button_array_.begin(), radio_button_array_.end(), radio);

    if (it == radio_button_array_.end())
        return;

    if ((*it).IsValid() == false) {


        radio_button_array_.erase(it);
        return;
    }

    for (it = radio_button_array_.begin(); it != radio_button_array_.end(); ++it) {
        if ((*it).IsValid() && ((*it).get() != radio)) {
            (*it)->SetStatePrivate(false, emit_signal);
        }
    }

    radio->SetStatePrivate(true, emit_signal);
}
}
