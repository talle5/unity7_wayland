

#ifndef SPINBOXDOUBLE_H
#define SPINBOXDOUBLE_H

#include "EditTextBox.h"

namespace nux
{

class SpinBoxDouble : public SpinBox_Logic
{
    public:
    SpinBoxDouble(double Value = 0, double Step = 1, double MinValue = 0, double MaxValue = 100, );
    virtual ~SpinBoxDouble();

    virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw);
    virtual void DrawContent(GraphicsEngine &graphics_engine, bool force_draw);

    virtual void ImplementIncrementBtn();
    virtual void ImplementDecrementBtn();
    virtual void ImplementValidateEntry();

    void SetValue(double value);
    [[nodiscard]] double GetValue() const;
    void SetStep(double i);
    [[nodiscard]] double GetStep() const;
    [[nodiscard]] double GetMinValue() const;
    [[nodiscard]] double GetMaxValue() const;
    void SetRange(double MinValue, double Maxvalue);

    nux::SimpleSignal<void(SpinBoxDouble *)> sigIncrement;
    nux::SimpleSignal<void(SpinBoxDouble *)> sigDecrement;
    nux::SimpleSignal<void(SpinBoxDouble *)> sigValueChanged;
    nux::SimpleSignal<void(double)> sigValue;

    protected:
    void InitializeWidgets();
    void InitializeLayout();

    private:
    HLayout *m_hlayout;
    VLayout *m_vlayout;

    DoubleValidator m_DoubleValidator;
    double m_Value;
    double m_Step;
};

}

#endif
