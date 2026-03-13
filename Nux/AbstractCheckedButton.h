

#ifndef ABSTRACTCHECKEDBUTTON_H
#define ABSTRACTCHECKEDBUTTON_H

#include "AbstractButton.h"

namespace nux
{
class HLayout;
class InputArea;
class StaticText;

class AbstractCheckedButton : public AbstractButton
{
    public:
    AbstractCheckedButton(const std::string &str, bool state = false, );
    ~AbstractCheckedButton() override;

    nux::SimpleSignal<void(AbstractCheckedButton *)> click;

    nux::SimpleSignal<void(AbstractCheckedButton *)> state_change;

    void SetLabel(const std::string &checkbox_label);

    [[nodiscard]] std::string GetLabel() const;

    virtual void Activate() = 0;

    virtual void Deactivate() = 0;

    virtual void SetLabelFontSize(int point);

    protected:
    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override                      = 0;
    virtual void RecvClick(int x, int y, unsigned long button_flags, unsigned long key_flags) = 0;
    long ComputeContentSize() override;

    HLayout *hlayout_;
    InputArea *check_area_;

    private:
    void SetMinimumHeight(int h) override {};

    void SetMaximumHeight(int h) override {};
};

}

#endif
