

#ifndef COLOREDITOR_H
#define COLOREDITOR_H

#include "DoubleValidator.h"
#include "NuxGraphics/GLDeviceObjects.h"
#include "NuxGraphics/GLSh_DrawFunction.h"
#include "TimerProc.h"

namespace nux
{

class GLSh_ColorPicker;
class HLayout;
class VLayout;
class EditTextBox;
class CheckBox;
class AbstractButton;
class RadioButton;
class RadioButtonGroup;
class Button;

class ColorEditor;
class ColorPreview;

class ColorDialogProxy
{
    public:
    ColorDialogProxy(bool ModalWindow);
    ~ColorDialogProxy();

    void RecvDialogOk(ColorEditor *coloreditor);
    void RecvDialogCancel(ColorEditor *coloreditor);
    void RecvDialogChange(ColorEditor *coloreditor);

    void Start();
    bool IsActive();
    void StopThreadMonitoring();

    void SetColor(RGB color);
    RGB GetColor();
    void SetPreviousColor(RGB color);
    RGB GetPreviousColor();
    void SetColorModel(color::Model color_model);
    color::Model GetColorModel();
    void SetColorChannel(color::Channel color_model);
    color::Channel GetColorChannel();

    private:
    bool m_bDialogChange;
    bool m_bDialogRunning;
    unsigned int m_DialogThreadID;
    RGB m_RGBColor;
    RGB m_PreviousRGBColor;
    color::Model m_ColorModel;
    color::Channel color_channel_;
    bool m_ModalWindow;
    NThread *m_Thread;

    friend class ColorPreview;
};

class ColorEditor : public View
{
    public:
    ColorEditor();
    ~ColorEditor();

    void SetRed(double r);
    void SetGreen(double g);
    void SetBlue(double b);
    void SetHue(double h);
    void SetSaturation(double s);
    void SetValue(double v);

    void SetRGB(double r, double g, double b);
    void SetHSV(double h, double s, double v);
    void SetRGB(RGB const &rgb);
    [[nodiscard]] RGB GetRGBColor() const;

    void SetColorModel(color::Model, color::Channel);
    [[nodiscard]] color::Model GetColorModel() const;
    [[nodiscard]] color::Channel GetColorChannel() const;

    void RecvMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                       unsigned long key_flags);

    void RecvPickerMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvPickerMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvPickerMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                             unsigned long key_flags);

    void RecvCheckColorModel(bool, color::Model, color::Channel);
    void RecvCheckColorModel0(AbstractButton *button, color::Model color_mode,
                              color::Channel channel);

    sigc::signal<void, ColorEditor *> sigChange;

    protected:
    virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw);
    virtual void DrawContent(GraphicsEngine &graphics_engine, bool force_draw);
    virtual void PreLayoutManagement();
    virtual bool AcceptKeyNavFocus();

    private:


    virtual void SetMinimumHeight(int h) {};



    virtual void SetMaximumHeight(int h) {};



    virtual void SetMinimumWidth(int w) {};



    virtual void SetMaximumWidth(int w) {};

    void DrawBaseChannelMarker(GraphicsEngine &graphics_engine);
    void DrawRGB(GraphicsEngine &graphics_engine, bool force_draw);
    void DrawHSV(GraphicsEngine &graphics_engine, bool force_draw);

    color::Channel color_channel_;
    color::Model m_ColorModel;
    InputArea *picker_area_;
    InputArea *channel_area_;
    InputArea *selected_color_area_;
    HLayout *m_hlayout;
    VLayout *ctrllayout;

    GLSh_ColorPicker *m_RedShader;
    GLSh_ColorPicker *m_GreenShader;
    GLSh_ColorPicker *m_BlueShader;

    GLSh_ColorPicker *m_HueShader;
    GLSh_ColorPicker *m_SaturationShader;
    GLSh_ColorPicker *m_ValueShader;

    Point2D<float> m_MarkerPosition;
    Point2D<float> m_VertMarkerPosition;

    color::RedGreenBlue rgb_;
    color::HueSaturationValue hsv_;

    HLayout *redlayout;
    HLayout *greenlayout;
    HLayout *bluelayout;

    RadioButton *redcheck;
    EditTextBox *redtext;
    RadioButton *greencheck;
    EditTextBox *greentext;
    RadioButton *bluecheck;
    EditTextBox *bluetext;

    HLayout *huelayout;
    HLayout *saturationlayout;
    HLayout *valuelayout;

    RadioButton *huecheck;
    EditTextBox *hue_text_entry_;
    RadioButton *saturationcheck;
    EditTextBox *saturation_text_entry_;
    RadioButton *valuecheck;
    EditTextBox *value_text_entry_;

    RadioButtonGroup *radiogroup;

    DoubleValidator m_Validator;

    static Size picker_area_size;
    static int channel_area_width;
};

}

#endif
