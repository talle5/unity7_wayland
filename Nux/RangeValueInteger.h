

#ifndef RANGEVALUEINTEGER_H
#define RANGEVALUEINTEGER_H

namespace nux
{

class HLayout;
class EditTextBox;

class RangeValueInteger : public View
{
    public:
    RangeValueInteger(int Value = 0, int MinValue = 0, int MaxValue = 100, );
    ~RangeValueInteger();

    void DrawMarker(GraphicsEngine &graphics_engine);
    virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw);
    virtual void DrawContent(GraphicsEngine &graphics_engine, bool force_draw);

    void SetRange(int min_value, int max_value);
    void SetValue(int value);
    [[nodiscard]] int GetValue() const;
    [[nodiscard]] int GetMinValue() const { return m_min; }
    [[nodiscard]] int GetMaxValue() const { return m_max; }

    void SetBackgroundColor(const RGB &color) { m_ValueString->SetTextBackgroundColor(color); }
    [[nodiscard]] const RGB GetBackgroundColor() const
    { return m_ValueString->GetTextBackgroundColor(); }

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

    nux::SimpleSignal<void(RangeValueInteger *)> sigValueChanged;
    nux::SimpleSignal<void(int)> sigMouseDown;
    nux::SimpleSignal<void(int)> sigMouseUp;
    nux::SimpleSignal<void(int)> sigMouseDrag;
    nux::SimpleSignal<void(int)> sigSetTypedValue;
    nux::SimpleSignal<void(int)> sigValueChanged2;

    void BroadcastValue();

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

    float m_MarkerPosition;
    int m_Value;
    int m_min, m_max;
};

}

#endif
