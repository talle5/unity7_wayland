

#include "SpinBox.h"

namespace nux
{

const RGB SPINBOX_BUTTON_COLOR           = RGB(0xFF4D4D4D);
const RGB SPINBOX_BUTTON_MOUSEOVER_COLOR = RGB(0xFF222222);

SpinBox::SpinBox(int Value, int Step, int MinValue, int MaxValue,
                 ))
    : SpinBox_Logic(), m_IntValidator(MinValue, MaxValue),
      m_Step(Step)
{
    hlayout = new HLayout();
    vlayout = new VLayout();

    m_EditLine->SetValidator(&m_IntValidator);
    m_EditLine->SetSuffix("");
    m_EditLine->SetPrefix("");
    m_EditLine->SetText(std::to_string((long long)m_IntValidator.GetMinimum()));

    m_EditLine->SetMinimumSize(1.5 * DEFAULT_WIDGET_WIDTH, DEFAULT_WIDGET_HEIGHT);
    m_EditLine->SetGeometry(Geometry(0, 0, DEFAULT_WIDGET_WIDTH, DEFAULT_WIDGET_HEIGHT));

    m_SpinnerUpBtn->SetMinimumSize(15, 10);
    m_SpinnerUpBtn->SetGeometry(Geometry(0, 0, 15, 10));
    m_SpinnerDownBtn->SetMinimumSize(15, 10);
    m_SpinnerDownBtn->SetGeometry(Geometry(0, 0, 15, 10));



    SetMinimumSize(DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);

    hlayout->AddView(m_EditLine, 1);

    vlayout->AddView(m_SpinnerUpBtn, 1);
    vlayout->AddView(m_SpinnerDownBtn, 1);
    hlayout->AddLayout(vlayout, 0);

    SetLayout(hlayout);

    SetValue(Value);
}

SpinBox::~SpinBox() {}

void SpinBox::InitializeWidgets() {}

void SpinBox::InitializeLayout() {}

void SpinBox::Draw(GraphicsEngine &graphics_engine, bool )
{
    Geometry base = GetGeometry();
    GetPainter().PaintBackground(graphics_engine, base);

    if (m_EditLine->IsMouseInside() || m_SpinnerUpBtn->IsMouseInside()
        || m_SpinnerDownBtn->IsMouseInside()) {

        GetPainter().PaintShapeCorner(graphics_engine, m_SpinnerUpBtn->GetGeometry(),
                                      SPINBOX_BUTTON_MOUSEOVER_COLOR, eSHAPE_CORNER_ROUND4,
                                      eCornerTopRight, false);
        GetPainter().PaintShapeCorner(graphics_engine, m_SpinnerDownBtn->GetGeometry(),
                                      SPINBOX_BUTTON_MOUSEOVER_COLOR, eSHAPE_CORNER_ROUND4,
                                      eCornerBottomRight, false);
    } else {
        GetPainter().PaintShapeCorner(graphics_engine, m_SpinnerUpBtn->GetGeometry(),
                                      SPINBOX_BUTTON_COLOR, eSHAPE_CORNER_ROUND4, eCornerTopRight,
                                      false);
        GetPainter().PaintShapeCorner(graphics_engine, m_SpinnerDownBtn->GetGeometry(),
                                      SPINBOX_BUTTON_COLOR, eSHAPE_CORNER_ROUND4,
                                      eCornerBottomRight, false);
    }

    GeometryPositioning gp(eHACenter, eVACenter);
    Geometry GeoPo = ComputeGeometryPositioning(m_SpinnerUpBtn->GetGeometry(),
                                                GetTheme().GetImageGeometry(eSPINER_UP), gp);

    if (m_SpinnerUpBtn->IsMouseInside())
        GetPainter().PaintShape(graphics_engine, GeoPo, RGB(0xFFFFFFFF), eSPINER_UP);
    else
        GetPainter().PaintShape(graphics_engine, GeoPo, RGB(0xFFFFFFFF), eSPINER_UP);

    gp.SetAlignment(eHACenter, eVACenter);
    GeoPo = ComputeGeometryPositioning(m_SpinnerDownBtn->GetGeometry(),
                                       GetTheme().GetImageGeometry(eSPINER_DOWN), gp);

    if (m_SpinnerDownBtn->IsMouseInside())
        GetPainter().PaintShape(graphics_engine, GeoPo, RGB(0xFFFFFFFF), eSPINER_DOWN);
    else
        GetPainter().PaintShape(graphics_engine, GeoPo, RGB(0xFFFFFFFF), eSPINER_DOWN);

    m_EditLine->
}

void SpinBox::DrawContent(GraphicsEngine &graphics_engine, bool force_draw)
{ m_EditLine->ProcessDraw(graphics_engine, force_draw); }

void SpinBox::SetValue(int value)
{
    m_iValue = m_IntValidator.GetClampedValue(value);
    m_EditLine->SetText(std::to_string((long long)m_iValue));
    sigValueChanged.emit(this);
    sigValue.emit(m_iValue);
}

int SpinBox::GetValue() const { return m_iValue; }

void SpinBox::SetStep(int i)
{
    m_Step = i;

    if (m_Step <= 0)
        m_Step = 1;
}

int SpinBox::GetStep() const { return m_Step; }

int SpinBox::GetMinValue() const { return m_IntValidator.GetMinimum(); }

int SpinBox::GetMaxValue() const { return m_IntValidator.GetMaximum(); }

void SpinBox::SetRange(int MinValue, int Maxvalue)
{
    m_IntValidator.SetMinimum(MinValue);
    m_IntValidator.SetMaximum(Maxvalue);
    m_iValue = m_IntValidator.GetClampedValue(m_iValue);
    sigValueChanged.emit(this);
    sigValue.emit(m_iValue);
}

void SpinBox::ImplementIncrementBtn()
{
    SetValue(m_iValue + m_Step);

    if (m_iValue < m_IntValidator.GetMaximum()) {
        if (m_UpTimerHandler.IsValid())
            m_UpTimerHandler = GetTimer().AddOneShotTimer(100, m_UpTimerCallback, 0);
        else
            m_UpTimerHandler = GetTimer().AddOneShotTimer(800, m_UpTimerCallback, 0);
    }

    sigValueChanged.emit(this);
    sigIncrement.emit(this);
    sigValue.emit(m_iValue);
}

void SpinBox::ImplementDecrementBtn()
{
    SetValue(m_iValue - m_Step);

    if (m_iValue > m_IntValidator.GetMinimum()) {
        if (m_DownTimerHandler.IsValid())
            m_DownTimerHandler = GetTimer().AddOneShotTimer(100, m_DownTimerCallback, 0);
        else
            m_DownTimerHandler = GetTimer().AddOneShotTimer(800, m_DownTimerCallback, 0);
    }

    sigValueChanged.emit(this);
    sigDecrement.emit(this);
    sigValue.emit(m_iValue);
}

void SpinBox::ImplementValidateEntry()
{
    double ret = 0;
    ret        = CharToDouble(m_EditLine->GetCleanText().c_str());
    {
        m_iValue = m_IntValidator.GetClampedValue(ret);
        m_EditLine->SetText(std::to_string((long long)m_iValue));
        sigValueChanged.emit(this);
        sigValue.emit(m_iValue);











    }






}

}
