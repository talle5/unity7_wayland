

#ifndef RADIOBUTTONLOGIC_H
#define RADIOBUTTONLOGIC_H

namespace nux
{

class RadioButton;



class RadioButtonGroup : public InitiallyUnownedObject
{
    public:
    RadioButtonGroup();
    ~RadioButtonGroup();



    void ConnectButton(RadioButton *radio);



    void DisconnectButton(RadioButton *radio);



    void SetActiveButton(RadioButton *radio, bool emit_signal = true);

    private:


    int GetNumButtons();
    void NotifyClick(RadioButton *radio);
    std::vector<std::weak_ptr<RadioButton> > radio_button_array_;
    int active_button_index_;

    friend class RadioButton;
};

}

#endif
