

#include "RangeValue.h"

namespace nux
{
(RangeValue);

RangeValue::RangeValue(float Value, float MinValue, float MaxValue,
                       ))
    : View()
{
    m_min                = MinValue;
    m_max                = MaxValue;
    m_StartColor         = RGB(0xff202020);
    m_EndColor           = RGB(0xff202020);
    m_ProgressColor      = RGB(0xff606060);
    m_EnableDrawProgress = true;
    m_CTRL_KEY           = 0;

    InitializeLayout();
    InitializeWidgets();
    SetValue(Value);
}

RangeValue::~RangeValue() {}

void RangeValue::InitializeWidgets()
{



    m_Percentage->mouse_down.connect([this](auto const([this](auto const&... args) { RangeValue::OnReceiveMouseDown(args...); })... args) { RangeValue::OnReceiveMouseDown(args...); });
    m_Percentage->mouse_up.connect([this](auto const([this](auto const&... args) { RangeValue::OnReceiveMouseUp(args...); })... args) { RangeValue::OnReceiveMouseUp(args...); });
    m_Percentage->mouse_drag.connect([this](auto const([this](auto const&... args) { RangeValue::OnReceiveMouseDrag(args...); })... args) { RangeValue::OnReceiveMouseDrag(args...); });

    m_ValueString->sigValidateKeyboardEntry.connect(
        [this](auto const([this](auto const&... args) { RangeValue::OnValidateKeyboardEntry(args...); })... args) { RangeValue::OnValidateKeyboardEntry(args...); });




    m_ValueString->SetMinimumSize(DEFAULT_WIDGET_WIDTH, DEFAULT_WIDGET_HEIGHT);
    m_ValueString->SetGeometry(Geometry(0, 0, DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT));

    m_Percentage->SetMinimumSize(2 * DEFAULT_WIDGET_WIDTH, DEFAULT_WIDGET_HEIGHT);
    m_Percentage->SetGeometry(Geometry(0, 0, DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT));



    SetMinimumSize(DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);

    hlayout->AddView(m_ValueString, 0, eCenter, MINOR_SIZE_FULL);
    hlayout->AddView(m_Percentage, 4, eCenter, MINOR_SIZE_FULL);

    hlayout->SetHorizontalExternalMargin(0);
    hlayout->SetHorizontalInternalMargin(2);
    hlayout->SetVerticalExternalMargin(0);
    SetCompositionLayout(hlayout);
}

void RangeValue::InitializeLayout()
{
    hlayout       = new HLayout();
    m_Percentage  = new BasicView();
    m_ValueString = new EditTextBox("");
}

void RangeValue::DrawMarker(GraphicsEngine &graphics_engine)
{
    int marker_position_x;
    int marker_position_y;

    graphics_engine.PushClippingRectangle(m_Percentage->GetGeometry());

    marker_position_x = m_Percentage->GetBaseX()
                        + (m_Value - m_min) * m_Percentage->GetBaseWidth() * 1 / (m_max - m_min);
    marker_position_y = m_Percentage->GetBaseY() + m_Percentage->GetBaseHeight();
    GetPainter().Draw2DTriangleColor(graphics_engine, marker_position_x - 5, marker_position_y,
                                     marker_position_x, marker_position_y - 5,
                                     marker_position_x + 5, marker_position_y,
                                     RGB(0.0f, 0.0f, 0.0f, 1.0f));

    GetPainter().Draw2DTriangleColor(graphics_engine, marker_position_x - 4, marker_position_y,
                                     marker_position_x, marker_position_y - 4,
                                     marker_position_x + 4, marker_position_y,
                                     RGB(0.7f, 0.7f, 0.7f, 1.0f));

    graphics_engine.PopClippingRectangle();
}

void RangeValue::Draw(GraphicsEngine &graphics_engine, bool )
{

    Geometry P = m_Percentage->GetGeometry();
    GetPainter().Paint2DQuadColor(graphics_engine, P, m_StartColor, m_StartColor, m_EndColor,
                                  m_EndColor);

    if (m_EnableDrawProgress) {
        P.SetWidth((m_Value - m_min) * (float)P.GetWidth() / (m_max - m_min));
        GetPainter().Paint2DQuadColor(graphics_engine, P, m_ProgressColor);
    }

    m_ValueString->ProcessDraw(graphics_engine, true);

    DrawMarker(graphics_engine);
}

void RangeValue::DrawContent(GraphicsEngine &graphics_engine, bool force_draw)
{ m_ValueString->ProcessDraw(graphics_engine, force_draw); }




void RangeValue::SetRange(float min_value, float max_value)
{
    if (min_value < max_value) {
        m_min = min_value;
        m_max = max_value;
    } else {
        m_min = max_value;
        m_max = min_value;
    }

    if (m_Value < m_min)
        m_Value = m_min;
    else if (m_Value > m_max)
        m_Value = m_max;

    SetValue(m_Value);
}

void RangeValue::SetValue(float value)
{
    if (value < m_min)
        m_Value = m_min;
    else if (value > m_max)
        m_Value = m_max;
    else
        m_Value = value;

    m_ValueString->SetText(std::to_string((long double)m_Value));
}

float RangeValue::GetValue() const { return m_Value; }




void RangeValue::OnReceiveMouseDown(int x, int , unsigned long ,
                                    unsigned long )
{
    if (x < 0)
        m_Value = m_min;
    else if (x > m_Percentage->GetBaseWidth())
        m_Value = m_max;
    else
        m_Value = m_min + (m_max - m_min) * (float)x / (float)m_Percentage->GetBaseWidth();

    m_ValueString->SetText(std::to_string((long double)m_Value));
    sigValueChanged.emit(this);
    sigFloatChanged.emit(m_Value);
    sigMouseDown.emit(m_Value);
}

void RangeValue::OnReceiveMouseUp(int x, int , unsigned long ,
                                  unsigned long )
{

    if (x < 0)
        m_Value = m_min;
    else if (x > m_Percentage->GetBaseWidth())
        m_Value = m_max;
    else
        m_Value = m_min + (m_max - m_min) * (float)x / (float)m_Percentage->GetBaseWidth();

    std::stringstream s;
    s << std::setprecision(3) << m_Value;
    m_ValueString->SetText(s.str());
    sigValueChanged.emit(this);
    sigFloatChanged.emit(m_Value);
    sigMouseUp.emit(m_Value);
}

void RangeValue::OnReceiveMouseDrag(int x, int , int , int ,
                                    unsigned long ,
                                    unsigned long )
{
    if (x < 0)
        m_Value = m_min;
    else if (x > m_Percentage->GetBaseWidth())
        m_Value = m_max;
    else
        m_Value = m_min + (m_max - m_min) * (float)x / (float)m_Percentage->GetBaseWidth();

    std::stringstream s;
    s << std::setprecision(3) << m_Value;
    m_ValueString->SetText(s.str());
    sigValueChanged.emit(this);
    sigFloatChanged.emit(m_Value);
    sigMouseDrag.emit(m_Value);
}

void RangeValue::OnKeyboardFocus() {}

void RangeValue::OnLostKeyboardFocus() {}

void RangeValue::OnValidateKeyboardEntry(EditTextBox * , const std::string &text)
{
    float f;
    f = CharToDouble(text.c_str());
    SetValue(f);
    sigValueChanged.emit(this);
    sigFloatChanged.emit(m_Value);
    sigSetTypedValue.emit(f);
}

void RangeValue::EmitFloatChangedSignal() { sigFloatChanged.emit(m_Value); }

void RangeValue::SetBackgroundColor(const RGB &color)
{ m_ValueString->SetTextBackgroundColor(color); }

const RGB RangeValue::GetBackgroundColor() const
{ return m_ValueString->GetTextBackgroundColor(); }

}
