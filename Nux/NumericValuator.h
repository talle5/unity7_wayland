

#ifndef NUMERICVALUATOR_H
#define NUMERICVALUATOR_H

#include "SpinBox_Logic.h"

namespace nux
{

class HLayout;
class EditTextBox;

class NumericValuator : public SpinBox_Logic
{
    public:
    NumericValuator();
    ~NumericValuator() override;

    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;

    void ImplementIncrementBtn() override;
    void ImplementDecrementBtn() override;
    void ImplementValidateEntry() override;

    void SetValue(float value);
    [[nodiscard]] float GetValue() const;
    void SetStep(float f);
    float GetStep();

    nux::SimpleSignal<void()> sigIncrement;
    nux::SimpleSignal<void()> sigDecrement;
    nux::SimpleSignal<void(float)> sigValueChanged;

    protected:
    void InitializeWidgets();
    void InitializeLayout();

    private:
    HLayout *hlayout;

    DoubleValidator m_DoubleValidator;
    float m_fValue;
    float m_Step{0.1f};
};

}

#endif
