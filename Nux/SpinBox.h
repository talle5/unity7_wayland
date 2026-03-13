

#ifndef SPINBOX_H
#define SPINBOX_H

#include "IntegerValidator.h"
#include "SpinBox_Logic.h"

namespace nux
{

class SpinBox : public SpinBox_Logic
{
    public:
    SpinBox(int Value = 0, int Step = 1, int MinValue = 0, int MaxValue = 100);
    ~SpinBox() override;

    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;

    void ImplementIncrementBtn() override;
    void ImplementDecrementBtn() override;
    void ImplementValidateEntry() override;

    void SetValue(int value);
    [[nodiscard]] int GetValue() const;
    void SetStep(int i);
    [[nodiscard]] int GetStep() const;
    [[nodiscard]] int GetMinValue() const;
    [[nodiscard]] int GetMaxValue() const;
    void SetRange(int MinValue, int Maxvalue);

    nux::SimpleSignal<void(SpinBox *)> sigIncrement;
    nux::SimpleSignal<void(SpinBox *)> sigDecrement;
    nux::SimpleSignal<void(SpinBox *)> sigValueChanged;
    nux::SimpleSignal<void(int)> sigValue;

    protected:
    void InitializeWidgets();
    void InitializeLayout();

    private:
    HLayout *hlayout;
    VLayout *vlayout;

    IntegerValidator m_IntValidator;
    int m_iValue;
    int m_Step;
};

}

#endif
