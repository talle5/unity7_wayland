

#ifndef RGBGEVALUATOR_H
#define RGBGEVALUATOR_H

#include "DoubleValidator.h"
#include "HexRegExpValidator.h"
#include "IntegerValidator.h"
#include "NuxCore/color/Color.h"

namespace nux
{

class ToggleButton;
class VLayout;
class HLayout;
class EditTextBox;
class AbstractButton;

class RGBValuator : public View
{

    public:
    RGBValuator();
    RGBValuator(RGB const &color, );

    RGBValuator(color::Model colorModel, float x, float y, float z, float alpha, );

    ~RGBValuator();


    void SetColorModel(color::Model cm);
    void SetColorFormat(color::Format cf);
    [[nodiscard]] RGB GetColor() const;

    void SetRGB(RGB const &color);
    void SetRGB(float r, float g, float b);
    void SetAlpha(float alpha);
    void SetRGBA(RGB const &color);
    void SetRGBA(float r, float g, float b, float a);

    void SetHSV(float h, float s, float v);
    void SetHLS(float h, float l, float s);


    void OnReceiveMouseDown_Red(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void OnReceiveMouseDown_Green(int x, int y, unsigned long button_flags,
                                  unsigned long key_flags);
    void OnReceiveMouseDown_Blue(int x, int y, unsigned long button_flags,
                                 unsigned long key_flags);
    void OnReceiveMouseDown_Alpha(int x, int y, unsigned long button_flags,
                                  unsigned long key_flags);
    void OnReceiveMouseDrag_Red(int x, int y, int dx, int dy, unsigned long button_flags,
                                unsigned long key_flags);
    void OnReceiveMouseDrag_Green(int x, int y, int dx, int dy, unsigned long button_flags,
                                  unsigned long key_flags);
    void OnReceiveMouseDrag_Blue(int x, int y, int dx, int dy, unsigned long button_flags,
                                 unsigned long key_flags);
    void OnReceiveMouseDrag_Alpha(int x, int y, int dx, int dy, unsigned long button_flags,
                                  unsigned long key_flags);
    void OnChangeColorModel(AbstractButton *button);
    void OnChangeColorFormat(AbstractButton *button);
    void RecvMouseDownColorModel(int x, int y, unsigned long button_flags,
                                 unsigned long key_flags);

    void OnReceiveMouseUp_Red(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void OnReceiveMouseUp_Green(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void OnReceiveMouseUp_Blue(int x, int y, unsigned long button_flags, unsigned long key_flags);

    void OnComponentInput(EditTextBox *textbox, const std::string &s, int componentIndex);
    void OnChannelKeyboardFocus();
    void OnChannelLostKeyboardFocus();
    void OnChannelValidateKeyboardEntry();
    void OnChannelCharacter(unsigned int character, int componentIndex);



    void EmitColorChangedSignal();



    sigc::signal<void, float, float, float, float> sigColorChanged;

    protected:
    virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw);
    virtual void DrawContent(GraphicsEngine &graphics_engine, bool force_draw);
    virtual void PreLayoutManagement();

    void InitializeWidgets();
    void InitializeLayout();

    virtual bool AcceptKeyNavFocus();

    private:


    virtual void SetMinimumHeight(int h) {};



    virtual void SetMaximumHeight(int h) {};

    void DrawRedMarker(GraphicsEngine &graphics_engine);
    void DrawGreenMarker(GraphicsEngine &graphics_engine);
    void DrawBlueMarker(GraphicsEngine &graphics_engine);
    void DrawAlphaMarker(GraphicsEngine &graphics_engine);

    void DrawRGB(GraphicsEngine &graphics_engine);
    void DrawHSV(GraphicsEngine &graphics_engine);
    void DrawHLS(GraphicsEngine &graphics_engine);

    HLayout *hlayout;
    HLayout *redlayout;
    HLayout *greenlayout;
    HLayout *bluelayout;
    HLayout *alphalayout;
    VLayout *vlayout;
    VLayout *colormodel_layout;

    EditTextBox *red_caption_;
    EditTextBox *green_caption_;
    EditTextBox *blue_caption_;
    EditTextBox *alpha_caption_;
    BasicView *red_valuator_;
    BasicView *green_valuator_;
    BasicView *blue_valuator_;
    BasicView *alpha_valuator_;
    BasicView *color_square_;

    BasicView *m_ComponentLabel0;
    BasicView *m_ComponentLabel1;
    BasicView *m_ComponentLabel2;
    BasicView *m_ComponentAlpha;

    TextureLayer *m_CheckboardLayer;

    color::RedGreenBlue rgb_;
    color::HueSaturationValue hsv_;
    color::HueLightnessSaturation hls_;
    float alpha_;

    ToggleButton *m_ColorModel;
    ToggleButton *m_ColorFormat;

    color::Model m_color_model;
    color::Format m_color_format;

    HexRegExpValidator m_HexRegExp;
    IntegerValidator m_IntRegExp;
    DoubleValidator m_DoubleRegExp;
};

}

#endif
