

#ifndef RANGEVALUE_H
#define RANGEVALUE_H

namespace nux
{

class HLayout;
class EditTextBox;

class RangeValue : public View
{

    public:
    RangeValue(float Value = 0, float MinValue = 0.0f, float MaxValue = 1.0f, );
    virtual ~RangeValue();

    void DrawMarker(GraphicsEngine &graphics_engine);
    virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw);
    virtual void DrawContent(GraphicsEngine &graphics_engine, bool force_draw);

    void SetRange(float min_value, float max_value);
    void SetValue(float value);
    [[nodiscard]] float GetValue() const;
    [[nodiscard]] float GetMinValue() const { return m_min; }
    [[nodiscard]] float GetMaxValue() const { return m_max; }

    void SetBackgroundColor(const RGB &color);
    [[nodiscard]] const RGB GetBackgroundColor() const;

    void setStartToEndColor(RGB color_start, RGB color_end)
    {
        m_StartColor = color_start;
        m_EndColor   = color_end;
    }
    void setStartColor(RGB color) { m_StartColor = color; }
    void setEndColor(RGB color) { m_EndColor = color; }
    void setProgressColor(RGB color) { m_ProgressColor = color; }
    void EnableDrawProgress(bool b) { m_EnableDrawProgress = b; }

    void OnReceiveMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void OnReceiveMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void OnReceiveMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                            unsigned long key_flags);
    void OnKeyboardFocus();
    void OnLostKeyboardFocus();
    void OnValidateKeyboardEntry(EditTextBox *textbox, const std::string &text);

    [[nodiscard]] bool IsCtrlKeyPressed() const { return m_CTRL_KEY; }

    nux::SimpleSignal<void(RangeValue *)> sigValueChanged;
    nux::SimpleSignal<void(float)> sigFloatChanged;
    nux::SimpleSignal<void(float)> sigMouseDown;
    nux::SimpleSignal<void(float)> sigMouseUp;
    nux::SimpleSignal<void(float)> sigMouseDrag;
    nux::SimpleSignal<void(float)> sigSetTypedValue;

    void EmitFloatChangedSignal();

    protected:
    void InitializeWidgets();
    void InitializeLayout();

    protected:
    HLayout *hlayout;
    EditTextBox *m_ValueString;
    BasicView *m_Percentage;
    RGB m_StartColor;
    RGB m_EndColor;
    RGB m_ProgressColor;
    RGB m_BackgroundColor;
    bool m_EnableDrawProgress;

    long m_CTRL_KEY;

    float m_Value;
    float m_min, m_max;
};

}

#endif
