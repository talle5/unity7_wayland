

#ifndef RADIO_BUTTON_H
#define RADIO_BUTTON_H

#include "AbstractCheckedButton.h"

namespace nux
{
class HLayout;
class InputArea;
class StaticText;
class RadioButtonGroup;



class RadioButton : public AbstractCheckedButton
{
    public:
    RadioButton(const std::string &str, bool state = false);
    ~RadioButton() override;


    sigc::signal<void, RadioButton *> click;



    sigc::signal<void, RadioButton *> state_change;



    void Activate() override;



    void Deactivate() override;

    protected:
    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void RecvClick(int x, int y, unsigned long button_flags, unsigned long key_flags) override;

    bool block_changed_signal_;

    void SetRadioButtonGroup(RadioButtonGroup *radio_button_group);
    std::weak_ptr<RadioButtonGroup> GetRadioButtonGroup();


    void SetStatePrivate(bool state);

    void SetStatePrivate(bool state, bool emit_signal);
    std::weak_ptr<RadioButtonGroup> radio_button_group_;
    int radio_group_index_;

    private:


    void SetMinimumHeight(int h) override {};



    void SetMaximumHeight(int h) override {};

    friend class RadioButtonGroup;
};
}

#endif
