

#include "ColorEditor.h"
#include "../NuxCore/Size.h"
#include "/home/talles/Documentos/code/c++/nux/NuxCore/color/Color.h"
#include "CheckBox.h"
#include "EditTextBox.h"
#include "HLayout.h"
#include "RadioButton.h"
#include "Size.h"
#include "ToggleButton.h"
#include "VLayout.h"

namespace nux
{
Size ColorEditor::picker_area_size  = Size(200, 200);
int ColorEditor::channel_area_width = 12;

static void ThreadColorEditorDialog(NThread *thread, void *InitData)
{
    auto *MainLayout(new VLayout());
    auto *coloreditor(new ColorEditor());
    coloreditor->ComputeContentSize();

    auto *coloreditorproxy = static_cast<ColorDialogProxy *>(InitData);

    if (coloreditorproxy) {
        coloreditor->SetRGB(coloreditorproxy->GetColor());
        coloreditor->SetColorModel(coloreditorproxy->GetColorModel(),
                                   coloreditorproxy->GetColorChannel());
        coloreditor->sigChange.connect(
            sigc::mem_fun(coloreditorproxy, &ColorDialogProxy::RecvDialogChange));
    }

    HLayout *ButtonLayout(new HLayout("Dialog Buttons"));

    ToggleButton *OkButton(new ToggleButton("OK"));
    OkButton->SetMinimumWidth(60);
    OkButton->SetMinimumHeight(20);

    ToggleButton *CancelButton(new ToggleButton("Cancel"));
    CancelButton->SetMinimumWidth(60);
    CancelButton->SetMinimumHeight(20);

    ButtonLayout->SetHorizontalInternalMargin(6);
    ButtonLayout->SetVerticalExternalMargin(2);
    ButtonLayout->AddView(OkButton, 0);
    ButtonLayout->AddView(CancelButton, 0);

    MainLayout->AddView(coloreditor);
    MainLayout->AddLayout(ButtonLayout, 0);
    static_cast<WindowThread *>(thread)->SetLayout(MainLayout);

    MainLayout->SetBaseWidth(1);
    MainLayout->SetBaseHeight(1);
    MainLayout->ComputeContentSize();
    static_cast<WindowThread *>(thread)->SetWindowSize(MainLayout->GetBaseWidth(),
                                                       MainLayout->GetBaseHeight());
}

ColorDialogProxy::ColorDialogProxy(bool ModalWindow)
{
    m_bDialogChange  = false;
    m_bDialogRunning = false;
    m_ModalWindow    = ModalWindow;
    m_RGBColor       = RGB(1.0f, 1.0f, 1.0f, 1.0f);
    m_ColorModel     = color::RGB;
    color_channel_   = color::RED;
}

ColorDialogProxy::~ColorDialogProxy() {}

void ColorDialogProxy::Start()
{
    m_PreviousRGBColor = m_RGBColor;

    int Width  = 290;
    int Height = 230;
    m_Thread   = CreateModalWindowThread(WINDOWSTYLE_TOOL, "RGB Editor", Width, Height,
                                         GetWindowThread(), ThreadColorEditorDialog, this);

    if (m_Thread) {

        m_Thread->Start(0);
    }

    m_bDialogRunning = true;
}

bool ColorDialogProxy::IsActive()
{ return (m_Thread && (m_Thread->GetThreadState() != THREADSTOP) && m_bDialogRunning); }

void ColorDialogProxy::RecvDialogOk(ColorEditor *coloreditor)
{
    m_RGBColor         = coloreditor->GetRGBColor();
    m_PreviousRGBColor = m_RGBColor;
    m_bDialogChange    = true;
    m_bDialogRunning   = false;
}

void ColorDialogProxy::RecvDialogCancel(ColorEditor *)
{
    m_RGBColor       = m_PreviousRGBColor;
    m_bDialogChange  = true;
    m_bDialogRunning = false;
}

void ColorDialogProxy::RecvDialogChange(ColorEditor *coloreditor)
{
    m_RGBColor      = coloreditor->GetRGBColor();
    m_bDialogChange = true;
}

void ColorDialogProxy::StopThreadMonitoring()
{
    m_RGBColor       = m_PreviousRGBColor;
    m_bDialogChange  = true;
    m_bDialogRunning = false;
    m_Thread         = 0;
    m_DialogThreadID = 0;
}

void ColorDialogProxy::SetColor(RGB color) { m_RGBColor = color; }

RGB ColorDialogProxy::GetColor() { return m_RGBColor; }

void ColorDialogProxy::SetPreviousColor(RGB color) { m_PreviousRGBColor = color; }

RGB ColorDialogProxy::GetPreviousColor() { return m_PreviousRGBColor; }

void ColorDialogProxy::SetColorModel(color::Model color_model) { m_ColorModel = color_model; }

color::Model ColorDialogProxy::GetColorModel() { return m_ColorModel; }

void ColorDialogProxy::SetColorChannel(color::Channel color_channel)
{ color_channel_ = color_channel; }

color::Channel ColorDialogProxy::GetColorChannel() { return color_channel_; }

ColorEditor::ColorEditor())
    : View(), rgb_(1.0f, 1.0f, 0.0f), hsv_(rgb_)
{
    m_ColorModel         = color::RGB;
    color_channel_       = color::RED;
    m_MarkerPosition     = Point2D<float>(0, 0);
    m_VertMarkerPosition = Point2D<float>(0, 0);

    m_Validator.SetMinimum(0.0);
    m_Validator.SetMaximum(1.0);
    m_Validator.SetDecimals(2);

    picker_area_         = new BasicView();
    channel_area_        = new BasicView();
    selected_color_area_ = new BasicView();
    m_hlayout            = new HLayout();

    channel_area_->mouse_down.connect([this](auto const([this](auto const &...args) {
        ColorEditor::RecvMouseDown(args...);
    })... args) { ColorEditor::RecvMouseDown(args...); });
    channel_area_->mouse_up.connect([this](auto const([this](auto const &...args) {
        ColorEditor::RecvMouseUp(args...);
    })... args) { ColorEditor::RecvMouseUp(args...); });
    channel_area_->mouse_drag.connect([this](auto const([this](auto const &...args) {
        ColorEditor::RecvMouseDrag(args...);
    })... args) { ColorEditor::RecvMouseDrag(args...); });

    picker_area_->mouse_down.connect([this](auto const([this](auto const &...args) {
        ColorEditor::RecvPickerMouseDown(args...);
    })... args) { ColorEditor::RecvPickerMouseDown(args...); });
    picker_area_->mouse_up.connect([this](auto const([this](auto const &...args) {
        ColorEditor::RecvPickerMouseUp(args...);
    })... args) { ColorEditor::RecvPickerMouseUp(args...); });
    picker_area_->mouse_drag.connect([this](auto const([this](auto const &...args) {
        ColorEditor::RecvPickerMouseDrag(args...);
    })... args) { ColorEditor::RecvPickerMouseDrag(args...); });

    selected_color_area_->SetMinMaxSize(62, 32);
    picker_area_->SetMinMaxSize(picker_area_size.width, picker_area_size.height);
    channel_area_->SetMaximumHeight(picker_area_size.height);
    channel_area_->SetMinimumWidth(channel_area_width);
    channel_area_->SetMaximumWidth(channel_area_width);

    m_hlayout->AddView(picker_area_, 1);
    m_hlayout->AddLayout(new SpaceLayout(5, 5, 20, 20), 0);
    m_hlayout->AddView(channel_area_, 0, MINOR_POSITION_START, MINOR_SIZE_FULL);
    SetCompositionLayout(m_hlayout);

    {
        redlayout = new HLayout();
        {

            redcheck = new RadioButton("R");
            redcheck->SetMinimumWidth(32);
            redtext = new EditTextBox("");
            redtext->SetMinimumWidth(36);
            redlayout->AddView(redcheck, 0);
            redlayout->AddView(redtext, 0);
            redcheck->click.connect(
                sigc::bind(sigc::bind([this](auto const([this](auto const &...args) {
                                          ColorEditor::RecvCheckColorModel0(args...);
                                      })... args) { ColorEditor::RecvCheckColorModel0(args...); },
                                      color::RED),
                           color::RGB));
        }
        greenlayout = new HLayout();
        {

            greencheck = new RadioButton("G");
            greencheck->SetMinimumWidth(32);
            greentext = new EditTextBox("");
            greentext->SetMinimumWidth(36);
            greenlayout->AddView(greencheck, 0);
            greenlayout->AddView(greentext, 0);
            greencheck->click.connect(
                sigc::bind(sigc::bind([this](auto const([this](auto const &...args) {
                                          ColorEditor::RecvCheckColorModel0(args...);
                                      })... args) { ColorEditor::RecvCheckColorModel0(args...); },
                                      color::GREEN),
                           color::RGB));
        }
        bluelayout = new HLayout();
        {

            bluecheck = new RadioButton("B");
            bluecheck->SetMinimumWidth(32);
            bluetext = new EditTextBox("");
            bluetext->SetMinimumWidth(36);
            bluelayout->AddView(bluecheck, 0);
            bluelayout->AddView(bluetext, 0);
            bluecheck->click.connect(
                sigc::bind(sigc::bind([this](auto const([this](auto const &...args) {
                                          ColorEditor::RecvCheckColorModel0(args...);
                                      })... args) { ColorEditor::RecvCheckColorModel0(args...); },
                                      color::BLUE),
                           color::RGB));
        }
    }

    {
        huelayout = new HLayout();
        {
            huecheck = new RadioButton("H");
            huecheck->SetMinimumWidth(32);
            hue_text_entry_ = new EditTextBox("");
            hue_text_entry_->SetMinimumWidth(36);
            huelayout->AddView(huecheck, 0);
            huelayout->AddView(hue_text_entry_, 0);
            huecheck->click.connect(
                sigc::bind(sigc::bind([this](auto const([this](auto const &...args) {
                                          ColorEditor::RecvCheckColorModel0(args...);
                                      })... args) { ColorEditor::RecvCheckColorModel0(args...); },
                                      color::HUE),
                           color::HSV));
        }
        saturationlayout = new HLayout();
        {
            saturationcheck = new RadioButton("S");
            saturationcheck->SetMinimumWidth(32);
            saturation_text_entry_ = new EditTextBox("");
            saturation_text_entry_->SetMinimumWidth(36);
            saturationlayout->AddView(saturationcheck, 0);
            saturationlayout->AddView(saturation_text_entry_, 0);
            saturationcheck->click.connect(
                sigc::bind(sigc::bind([this](auto const([this](auto const &...args) {
                                          ColorEditor::RecvCheckColorModel0(args...);
                                      })... args) { ColorEditor::RecvCheckColorModel0(args...); },
                                      color::SATURATION),
                           color::HSV));
        }
        valuelayout = new HLayout();
        {
            valuecheck = new RadioButton("V");
            valuecheck->SetMinimumWidth(32);
            value_text_entry_ = new EditTextBox("");
            value_text_entry_->SetMinimumWidth(36);
            valuelayout->AddView(valuecheck, 0);
            valuelayout->AddView(value_text_entry_, 0);
            valuecheck->click.connect(
                sigc::bind(sigc::bind([this](auto const([this](auto const &...args) {
                                          ColorEditor::RecvCheckColorModel0(args...);
                                      })... args) { ColorEditor::RecvCheckColorModel0(args...); },
                                      color::VALUE),
                           color::HSV));
        }
    }

    ctrllayout = new VLayout();
    ctrllayout->AddView(selected_color_area_);
    ctrllayout->AddView(new SpaceLayout(20, 20, 10, 10), 1);
    ctrllayout->AddLayout(redlayout, 0);
    ctrllayout->AddLayout(greenlayout, 0);
    ctrllayout->AddLayout(bluelayout, 0);
    ctrllayout->AddLayout(new SpaceLayout(10, 10, 10, 10));
    ctrllayout->AddLayout(huelayout, 0);
    ctrllayout->AddLayout(saturationlayout, 0);
    ctrllayout->AddLayout(valuelayout, 0);
    ctrllayout->SetHorizontalExternalMargin(2);
    ctrllayout->SetVerticalInternalMargin(2);

    m_hlayout->AddLayout(ctrllayout, 0);

    radiogroup = new RadioButtonGroup();
    radiogroup->ConnectButton(redcheck);
    radiogroup->ConnectButton(greencheck);
    radiogroup->ConnectButton(bluecheck);
    radiogroup->ConnectButton(huecheck);
    radiogroup->ConnectButton(saturationcheck);
    radiogroup->ConnectButton(valuecheck);

    m_RedShader        = new GLSh_ColorPicker(color::RED);
    m_GreenShader      = new GLSh_ColorPicker(color::GREEN);
    m_BlueShader       = new GLSh_ColorPicker(color::BLUE);
    m_HueShader        = new GLSh_ColorPicker(color::HUE);
    m_SaturationShader = new GLSh_ColorPicker(color::SATURATION);
    m_ValueShader      = new GLSh_ColorPicker(color::VALUE);

    redtext->SetText(m_Validator.ToString(255 * rgb_.r));
    greentext->SetText(m_Validator.ToString(255 * rgb_.g));
    bluetext->SetText(m_Validator.ToString(255 * rgb_.b));
    hue_text_entry_->SetText(m_Validator.ToString(360 * hsv_.hue));
    saturation_text_entry_->SetText(m_Validator.ToString(100 * hsv_.saturation));
    value_text_entry_->SetText(m_Validator.ToString(100 * hsv_.value));
}

ColorEditor::~ColorEditor()
{
    delete m_RedShader;
    delete m_GreenShader;
    delete m_BlueShader;
    delete m_HueShader;
    delete m_SaturationShader;
    delete m_ValueShader;
    radiogroup->
}

void ColorEditor::PreLayoutManagement()
{
    View::PreLayoutManagement();
    if (view_layout_) {

        view_layout_->SetBaseWidth(1);
        view_layout_->SetBaseHeight(1);
    }
}

void ColorEditor::Draw(GraphicsEngine &graphics_engine, bool force_draw)
{
    Geometry base = GetGeometry();

    base.OffsetPosition(1, 1);
    base.OffsetSize(-2, -2);

    graphics_engine.PushClippingRectangle(base);
    GetPainter().PushDrawShapeLayer(graphics_engine, base, eSHAPE_CORNER_ROUND4, RGB(0xFF000000),
                                    eAllCorners, true);

    if (m_ColorModel == color::RGB) {
        DrawRGB(graphics_engine, force_draw);
    } else {
        DrawHSV(graphics_engine, force_draw);
    }

    GetPainter().PopBackground();
    graphics_engine.PopClippingRectangle();
}

void ColorEditor::DrawContent(GraphicsEngine &graphics_engine, bool force_draw)
{
    Geometry base = GetGeometry();
    GetPainter().PushShapeLayer(graphics_engine, base, eSHAPE_CORNER_ROUND4, RGB(0xFF000000),
                                eAllCorners, true);

    bool force = force_draw || IsFullRedraw();
    redcheck->ProcessDraw(graphics_engine, force);
    redtext->ProcessDraw(graphics_engine, force);
    greencheck->ProcessDraw(graphics_engine, force);
    greentext->ProcessDraw(graphics_engine, force);
    bluecheck->ProcessDraw(graphics_engine, force);
    bluetext->ProcessDraw(graphics_engine, force);

    huecheck->ProcessDraw(graphics_engine, force);
    hue_text_entry_->ProcessDraw(graphics_engine, force);
    saturationcheck->ProcessDraw(graphics_engine, force);
    saturation_text_entry_->ProcessDraw(graphics_engine, force);
    valuecheck->ProcessDraw(graphics_engine, force);
    value_text_entry_->ProcessDraw(graphics_engine, force);

    GetPainter().PopBackground();
}

void ColorEditor::DrawBaseChannelMarker(GraphicsEngine &graphics_engine)
{
    int marker_position_x;
    int marker_position_y;

    graphics_engine.PushClippingRectangle(channel_area_->GetGeometry());

    marker_position_x = channel_area_->GetBaseX();
    marker_position_y = channel_area_->GetBaseY() + m_VertMarkerPosition.y;
    GetPainter().Draw2DTriangleColor(graphics_engine, marker_position_x, marker_position_y - 5,
                                     marker_position_x + 5, marker_position_y, marker_position_x,
                                     marker_position_y + 5, RGB(0.0f, 0.0f, 0.0f, 1.0f));

    GetPainter().Draw2DTriangleColor(graphics_engine, marker_position_x, marker_position_y - 4,
                                     marker_position_x + 4, marker_position_y, marker_position_x,
                                     marker_position_y + 4, RGB(0.7f, 0.7f, 0.7f, 1.0f));

    marker_position_x = channel_area_->GetBaseX() + channel_area_->GetBaseWidth();
    marker_position_y = channel_area_->GetBaseY() + m_VertMarkerPosition.y;
    GetPainter().Draw2DTriangleColor(graphics_engine, marker_position_x, marker_position_y - 5,
                                     marker_position_x - 5, marker_position_y, marker_position_x,
                                     marker_position_y + 5, RGB(0.0f, 0.0f, 0.0f, 1.0f));

    GetPainter().Draw2DTriangleColor(graphics_engine, marker_position_x, marker_position_y - 4,
                                     marker_position_x - 4, marker_position_y, marker_position_x,
                                     marker_position_y + 4, RGB(0.7f, 0.7f, 0.7f, 1.0f));
    graphics_engine.PopClippingRectangle();
}

void ColorEditor::DrawRGB(GraphicsEngine &graphics_engine, bool)
{
    if (m_ColorModel == color::RGB) {
        GetPainter().Paint2DQuadColor(graphics_engine, selected_color_area_->GetGeometry(),
                                      RGB(rgb_));
        RGB BaseChannelTop;
        RGB BaseChannelBottom;

        if (color_channel_ == color::RED) {
            m_RedShader->SetColor(rgb_.r, rgb_.g, rgb_.b, 1.0f);
            m_RedShader->SetScreenPositionOffset(graphics_engine.GetViewportX(),
                                                 graphics_engine.GetViewportY());
            BaseChannelTop    = RGB(1.0f, rgb_.g, rgb_.b, 1.0f);
            BaseChannelBottom = RGB(0.0f, rgb_.g, rgb_.b, 1.0f);
            m_RedShader->Render(picker_area_->GetBaseX(), picker_area_->GetBaseY(), 0,
                                picker_area_->GetBaseWidth(), picker_area_->GetBaseHeight(),
                                graphics_engine.GetViewportWidth(),
                                graphics_engine.GetViewportHeight());
        } else if (color_channel_ == color::GREEN) {
            m_GreenShader->SetColor(rgb_.r, rgb_.g, rgb_.b, 1.0f);
            m_GreenShader->SetScreenPositionOffset(graphics_engine.GetViewportX(),
                                                   graphics_engine.GetViewportY());
            BaseChannelTop    = RGB(rgb_.r, 1.0f, rgb_.b, 1.0f);
            BaseChannelBottom = RGB(rgb_.r, 0.0f, rgb_.b, 1.0f);
            m_GreenShader->Render(picker_area_->GetBaseX(), picker_area_->GetBaseY(), 0,
                                  picker_area_->GetBaseWidth(), picker_area_->GetBaseHeight(),
                                  graphics_engine.GetViewportWidth(),
                                  graphics_engine.GetViewportHeight());
        } else if (color_channel_ == color::BLUE) {
            m_BlueShader->SetColor(rgb_.r, rgb_.g, rgb_.b, 1.0f);
            m_BlueShader->SetScreenPositionOffset(graphics_engine.GetViewportX(),
                                                  graphics_engine.GetViewportY());
            BaseChannelTop    = RGB(rgb_.r, rgb_.g, 1.0f, 1.0f);
            BaseChannelBottom = RGB(rgb_.r, rgb_.g, 0.0f, 1.0f);
            m_BlueShader->Render(picker_area_->GetBaseX(), picker_area_->GetBaseY(), 0,
                                 picker_area_->GetBaseWidth(), picker_area_->GetBaseHeight(),
                                 graphics_engine.GetViewportWidth(),
                                 graphics_engine.GetViewportHeight());
        }

        Geometry pickermarker = Geometry(GetBaseX() + m_MarkerPosition.x - 2,
                                         GetBaseY() + m_MarkerPosition.y - 2, 5, 5);

        RGB color(rgb_.r, rgb_.g, rgb_.b);
        float luma
            = color::LumaRed * rgb_.r + color::LumaGreen * rgb_.g + color::LumaBlue * rgb_.b;
        RGB one_minus_luma(1.0f - luma, 1.0f - luma, 1.0f - luma);

        GetPainter().Paint2DQuadWireframe(graphics_engine, pickermarker, one_minus_luma);

        GetPainter().Paint2DQuadColor(graphics_engine, channel_area_->GetGeometry(),
                                      BaseChannelTop, BaseChannelBottom, BaseChannelBottom,
                                      BaseChannelTop);

        DrawBaseChannelMarker(graphics_engine);
    }
}

void ColorEditor::DrawHSV(GraphicsEngine &graphics_engine, bool)
{
    if (m_ColorModel == color::HSV) {
        color::RedGreenBlue rgb(hsv_);
        GetPainter().Paint2DQuadColor(graphics_engine, selected_color_area_->GetGeometry(),
                                      RGB(rgb));

        RGB BaseChannelTop;
        RGB BaseChannelBottom;

        if (color_channel_ == color::HUE) {
            m_HueShader->SetColor(hsv_.hue, hsv_.saturation, hsv_.value, 1.0f);
            m_HueShader->SetScreenPositionOffset(graphics_engine.GetViewportX(),
                                                 graphics_engine.GetViewportY());
            m_HueShader->Render(picker_area_->GetBaseX(), picker_area_->GetBaseY(), 0,
                                picker_area_->GetBaseWidth(), picker_area_->GetBaseHeight(),
                                graphics_engine.GetViewportWidth(),
                                graphics_engine.GetViewportHeight());

            Geometry P = channel_area_->GetGeometry();

            float s  = 1.0f - 1.0f;
            float v  = 1.0f;
            float fw = P.GetHeight() / 6;

            Geometry p = Geometry(P.x, P.y, P.GetWidth(), fw);
            GetPainter().Paint2DQuadVGradient(graphics_engine, p, RGB(1.0f * v, s * v, s * v),
                                              RGB(1.0f * v, s * v, 1.0f * v));
            p.SetY(P.y + fw);
            GetPainter().Paint2DQuadVGradient(graphics_engine, p, RGB(1.0f * v, s * v, 1.0f * v),
                                              RGB(s * v, s * v, 1.0f * v));
            p.SetY(P.y + 2 * fw);
            GetPainter().Paint2DQuadVGradient(graphics_engine, p, RGB(s * v, s * v, 1.0f * v),
                                              RGB(s * v, 1.0f * v, 1.0f * v));
            p.SetY(P.y + 3 * fw);
            GetPainter().Paint2DQuadVGradient(graphics_engine, p, RGB(s * v, 1.0f * v, 1.0f * v),
                                              RGB(s * v, 1.0f * v, s * v));
            p.SetY(P.y + 4 * fw);
            GetPainter().Paint2DQuadVGradient(graphics_engine, p, RGB(s * v, 1.0f * v, s * v),
                                              RGB(1.0f * v, 1.0f * v, s * v));
            p.SetY(P.y + 5 * fw);
            p.SetHeight(P.GetHeight() - 5 * fw);
            GetPainter().Paint2DQuadVGradient(graphics_engine, p, RGB(1.0f * v, 1.0f * v, s * v),
                                              RGB(1.0f * v, s * v, s * v));

            Geometry pickermarker = Geometry(GetBaseX() + m_MarkerPosition.x - 2,
                                             GetBaseY() + m_MarkerPosition.y - 2, 5, 5);

            float luma
                = color::LumaRed * rgb_.r + color::LumaGreen * rgb_.g + color::LumaBlue * rgb_.b;
            RGB one_minus_luma(1.0f - luma, 1.0f - luma, 1.0f - luma);
            GetPainter().Paint2DQuadWireframe(graphics_engine, pickermarker, one_minus_luma);
        } else if (color_channel_ == color::SATURATION) {
            float value = hsv_.value;
            if (value < 0.3f)
                value = 0.3f;

            m_SaturationShader->SetColor(hsv_.hue, hsv_.saturation, hsv_.value, 1.0f);
            m_SaturationShader->SetScreenPositionOffset(graphics_engine.GetViewportX(),
                                                        graphics_engine.GetViewportY());
            BaseChannelTop
                = RGB(color::RedGreenBlue(color::HueSaturationValue(hsv_.hue, 1.0f, value)));
            BaseChannelBottom = RGB(value, value, value, 1.0f);
            m_SaturationShader->Render(picker_area_->GetBaseX(), picker_area_->GetBaseY(), 0,
                                       picker_area_->GetBaseWidth(), picker_area_->GetBaseHeight(),
                                       graphics_engine.GetViewportWidth(),
                                       graphics_engine.GetViewportHeight());

            Geometry pickermarker = Geometry(GetBaseX() + m_MarkerPosition.x - 2,
                                             GetBaseY() + m_MarkerPosition.y - 2, 5, 5);

            float luma
                = color::LumaRed * rgb_.r + color::LumaGreen * rgb_.g + color::LumaBlue * rgb_.b;
            RGB one_minus_luma(1.0f - luma, 1.0f - luma, 1.0f - luma);

            GetPainter().Paint2DQuadWireframe(graphics_engine, pickermarker, one_minus_luma);
            GetPainter().Paint2DQuadColor(graphics_engine, channel_area_->GetGeometry(),
                                          BaseChannelTop, BaseChannelBottom, BaseChannelBottom,
                                          BaseChannelTop);
        } else if (color_channel_ == color::VALUE) {
            m_ValueShader->SetColor(hsv_.hue, hsv_.saturation, hsv_.value, 1.0f);
            m_ValueShader->SetScreenPositionOffset(graphics_engine.GetViewportX(),
                                                   graphics_engine.GetViewportY());
            BaseChannelTop = RGB(
                color::RedGreenBlue(color::HueSaturationValue(hsv_.hue, hsv_.saturation, 1.0f)));
            BaseChannelBottom = RGB(
                color::RedGreenBlue(color::HueSaturationValue(hsv_.hue, hsv_.saturation, 0.0f)));
            m_ValueShader->Render(picker_area_->GetBaseX(), picker_area_->GetBaseY(), 0,
                                  picker_area_->GetBaseWidth(), picker_area_->GetBaseHeight(),
                                  graphics_engine.GetViewportWidth(),
                                  graphics_engine.GetViewportHeight());

            Geometry pickermarker = Geometry(GetBaseX() + m_MarkerPosition.x - 2,
                                             GetBaseY() + m_MarkerPosition.y - 2, 5, 5);

            float luma
                = color::LumaRed * rgb_.r + color::LumaGreen * rgb_.g + color::LumaBlue * rgb_.b;
            RGB one_minus_luma(1.0f - luma, 1.0f - luma, 1.0f - luma);

            GetPainter().Paint2DQuadWireframe(graphics_engine, pickermarker, one_minus_luma);
            GetPainter().Paint2DQuadColor(graphics_engine, channel_area_->GetGeometry(),
                                          BaseChannelTop, BaseChannelBottom, BaseChannelBottom,
                                          BaseChannelTop);
        }

        DrawBaseChannelMarker(graphics_engine);
    }
}

void ColorEditor::RecvMouseDown(int x, int y, unsigned long, unsigned long)
{
    float BaseValue;

    if (m_ColorModel == color::RGB) {
        if (y < 0)
            BaseValue = 1.0f;
        else if (y > channel_area_->GetBaseHeight())
            BaseValue = 0.0f;
        else
            BaseValue = 1.0f - (float)y / (float)channel_area_->GetBaseHeight();

        if (color_channel_ == color::RED)
            rgb_.r = BaseValue;
        else if (color_channel_ == color::GREEN)
            rgb_.g = BaseValue;
        else if (color_channel_ == color::BLUE)
            rgb_.b = BaseValue;

        hsv_ = color::HueSaturationValue(rgb_);
    }

    if (m_ColorModel == color::HSV) {
        if (y < 0)
            BaseValue = 1.0f;
        else if (y > channel_area_->GetBaseHeight())
            BaseValue = 0.0f;
        else
            BaseValue = 1.0f - (float)y / (float)channel_area_->GetBaseHeight();

        if (color_channel_ == color::HUE) {
            hsv_.hue = BaseValue;

            if (hsv_.hue >= 1.0f)
                hsv_.hue = 0.0f;
        } else if (color_channel_ == color::SATURATION)
            hsv_.saturation = BaseValue;
        else if (color_channel_ == color::VALUE)
            hsv_.value = BaseValue;

        rgb_ = color::RedGreenBlue(hsv_);
    }

    redtext->SetText(m_Validator.ToString(255 * rgb_.r));
    greentext->SetText(m_Validator.ToString(255 * rgb_.g));
    bluetext->SetText(m_Validator.ToString(255 * rgb_.b));
    hue_text_entry_->SetText(m_Validator.ToString(360 * hsv_.hue));
    saturation_text_entry_->SetText(m_Validator.ToString(100 * hsv_.saturation));
    value_text_entry_->SetText(m_Validator.ToString(100 * hsv_.value));
    m_VertMarkerPosition = Point2D<float>(Clamp<int>(x, 0, channel_area_->GetBaseWidth() - 1),
                                          Clamp<int>(y, 0, channel_area_->GetBaseHeight() - 1));

    sigChange.emit(this);
}

void ColorEditor::RecvMouseUp(int, int, unsigned long, unsigned long) {}

void ColorEditor::RecvMouseDrag(int x, int y, int, int, unsigned long button_flags,
                                unsigned long key_flags)
{ RecvMouseDown(x, y, button_flags, key_flags); }

void ColorEditor::RecvPickerMouseDown(int x, int y, unsigned long, unsigned long)
{
    if (m_ColorModel == color::RGB) {
        if (color_channel_ == color::RED) {
            if (y < 0)
                rgb_.g = 1.0f;
            else if (y > picker_area_->GetBaseHeight())
                rgb_.g = 0.0f;
            else
                rgb_.g = 1.0f - (float)y / (float)picker_area_->GetBaseHeight();

            if (x < 0)
                rgb_.b = 0.0f;
            else if (x > picker_area_->GetBaseWidth())
                rgb_.b = 1.0f;
            else
                rgb_.b = (float)x / (float)picker_area_->GetBaseWidth();
        }

        if (color_channel_ == color::GREEN) {
            if (y < 0)
                rgb_.r = 1.0f;
            else if (y > picker_area_->GetBaseHeight())
                rgb_.r = 0.0f;
            else
                rgb_.r = 1.0f - (float)y / (float)picker_area_->GetBaseHeight();

            if (x < 0)
                rgb_.b = 0.0f;
            else if (x > picker_area_->GetBaseWidth())
                rgb_.b = 1.0f;
            else
                rgb_.b = (float)x / (float)picker_area_->GetBaseWidth();
        }

        if (color_channel_ == color::BLUE) {
            if (x < 0)
                rgb_.r = 0.0f;
            else if (x > picker_area_->GetBaseWidth())
                rgb_.r = 1.0f;
            else
                rgb_.r = (float)x / (float)picker_area_->GetBaseWidth();

            if (y < 0)
                rgb_.g = 1.0f;
            else if (y > picker_area_->GetBaseHeight())
                rgb_.g = 0.0f;
            else
                rgb_.g = 1.0f - (float)y / (float)picker_area_->GetBaseHeight();
        }

        hsv_             = color::HueSaturationValue(rgb_);
        m_MarkerPosition = Point2D<float>(Clamp<int>(x, 0, picker_area_->GetBaseWidth() - 1),
                                          Clamp<int>(y, 0, picker_area_->GetBaseHeight() - 1));
    }

    if (m_ColorModel == color::HSV) {
        if (color_channel_ == color::HUE) {
            if (y < 0)
                hsv_.value = 1.0f;
            else if (y > picker_area_->GetBaseHeight())
                hsv_.value = 0.0f;
            else
                hsv_.value = 1.0f - (float)y / (float)picker_area_->GetBaseHeight();

            if (x < 0)
                hsv_.saturation = 0.0f;
            else if (x > picker_area_->GetBaseWidth())
                hsv_.saturation = 1.0f;
            else
                hsv_.saturation = (float)x / (float)picker_area_->GetBaseWidth();
        }

        if (color_channel_ == color::SATURATION) {
            if (y < 0)
                hsv_.value = 1.0f;
            else if (y > picker_area_->GetBaseHeight())
                hsv_.value = 0.0f;
            else
                hsv_.value = 1.0f - (float)y / (float)picker_area_->GetBaseHeight();

            if (x < 0)
                hsv_.hue = 0.0f;
            else if (x >= picker_area_->GetBaseWidth())
                hsv_.hue = 0.0f;
            else
                hsv_.hue = (float)x / (float)picker_area_->GetBaseWidth();
        }

        if (color_channel_ == color::VALUE) {
            if (x < 0)
                hsv_.hue = 0.0f;
            else if (x >= picker_area_->GetBaseWidth())
                hsv_.hue = 0.0f;
            else
                hsv_.hue = (float)x / (float)picker_area_->GetBaseWidth();

            if (y < 0)
                hsv_.saturation = 1.0f;
            else if (y > picker_area_->GetBaseHeight())
                hsv_.saturation = 0.0f;
            else
                hsv_.saturation = 1.0f - (float)y / (float)picker_area_->GetBaseHeight();
        }

        rgb_             = color::RedGreenBlue(hsv_);
        m_MarkerPosition = Point2D<float>(Clamp<int>(x, 0, picker_area_->GetBaseWidth() - 1),
                                          Clamp<int>(y, 0, picker_area_->GetBaseHeight() - 1));
    }

    redtext->SetText(m_Validator.ToString(255 * rgb_.r));
    greentext->SetText(m_Validator.ToString(255 * rgb_.g));
    bluetext->SetText(m_Validator.ToString(255 * rgb_.b));
    hue_text_entry_->SetText(m_Validator.ToString(360 * hsv_.hue));
    saturation_text_entry_->SetText(m_Validator.ToString(100 * hsv_.saturation));
    value_text_entry_->SetText(m_Validator.ToString(100 * hsv_.value));

    sigChange.emit(this);
}

void ColorEditor::RecvPickerMouseUp(int, int, unsigned long, unsigned long) {}

void ColorEditor::RecvPickerMouseDrag(int x, int y, int, int, unsigned long button_flags,
                                      unsigned long key_flags)
{ RecvPickerMouseDown(x, y, button_flags, key_flags); }

void ColorEditor::RecvCheckColorModel0(AbstractButton *, color::Model color_mode,
                                       color::Channel color_channel)
{ RecvCheckColorModel(true, color_mode, color_channel); }

void ColorEditor::RecvCheckColorModel(bool b, color::Model color_mode,
                                      color::Channel color_channel)
{
    if (b) {
        if ((color_mode == color::HSV) && (m_ColorModel == color::RGB)) {
            hsv_ = color::HueSaturationValue(rgb_);
        }

        if ((color_mode == color::RGB) && (m_ColorModel == color::HSV)) {
            rgb_ = color::RedGreenBlue(hsv_);
        }

        m_ColorModel   = color_mode;
        color_channel_ = color_channel;
    }

    if (b && (color_mode == color::RGB)) {
        int x = 0;
        int y = 0;
        int z = 1;

        if (color_channel_ == color::RED) {
            z = (1.0f - rgb_.r) * picker_area_->GetBaseHeight();
            y = (1.0f - rgb_.g) * picker_area_->GetBaseHeight();
            x = rgb_.b * picker_area_->GetBaseWidth();
        }

        if (color_channel_ == color::GREEN) {
            z = (1.0f - rgb_.g) * picker_area_->GetBaseHeight();
            y = (1.0f - rgb_.r) * picker_area_->GetBaseHeight();
            x = rgb_.b * picker_area_->GetBaseWidth();
        }

        if (color_channel_ == color::BLUE) {
            z = (1.0f - rgb_.b) * picker_area_->GetBaseHeight();
            y = (1.0f - rgb_.g) * picker_area_->GetBaseHeight();
            x = rgb_.r * picker_area_->GetBaseWidth();
        }

        m_VertMarkerPosition
            = Point2D<float>(Clamp<int>(0, 0, channel_area_->GetBaseWidth() - 1),
                             Clamp<int>(z, 0, channel_area_->GetBaseHeight() - 1));
        m_MarkerPosition = Point2D<float>(Clamp<int>(x, 0, picker_area_->GetBaseWidth() - 1),
                                          Clamp<int>(y, 0, picker_area_->GetBaseHeight() - 1));

        redtext->SetText(m_Validator.ToString(255 * rgb_.r));
        greentext->SetText(m_Validator.ToString(255 * rgb_.g));
        bluetext->SetText(m_Validator.ToString(255 * rgb_.b));
    }

    if (b && (color_mode == color::HSV)) {
        int x = 0;
        int y = 0;
        int z = 1;

        if (color_channel_ == color::HUE) {
            z = (1.0f - hsv_.hue) * picker_area_->GetBaseHeight();
            y = (1.0f - hsv_.value) * picker_area_->GetBaseHeight();
            x = hsv_.saturation * picker_area_->GetBaseWidth();
        }

        if (color_channel_ == color::SATURATION) {
            z = (1.0f - hsv_.saturation) * picker_area_->GetBaseHeight();
            y = (1.0f - hsv_.value) * picker_area_->GetBaseHeight();
            x = hsv_.hue * picker_area_->GetBaseWidth();
        }

        if (color_channel_ == color::VALUE) {
            z = (1.0f - hsv_.value) * picker_area_->GetBaseHeight();
            y = (1.0f - hsv_.saturation) * picker_area_->GetBaseHeight();
            x = hsv_.hue * picker_area_->GetBaseWidth();
        }

        m_VertMarkerPosition
            = Point2D<float>(Clamp<int>(0, 0, channel_area_->GetBaseWidth() - 1),
                             Clamp<int>(z, 0, channel_area_->GetBaseHeight() - 1));
        m_MarkerPosition = Point2D<float>(Clamp<int>(x, 0, picker_area_->GetBaseWidth() - 1),
                                          Clamp<int>(y, 0, picker_area_->GetBaseHeight() - 1));

        hue_text_entry_->SetText(m_Validator.ToString(360 * hsv_.hue));
        saturation_text_entry_->SetText(m_Validator.ToString(100 * hsv_.saturation));
        value_text_entry_->SetText(m_Validator.ToString(100 * hsv_.value));
    }
}

RGB ColorEditor::GetRGBColor() const { return RGB(rgb_); }

void ColorEditor::SetRGB(RGB const &rgb) { SetRGB(rgb.r, rgb.g, rgb.b); }

void ColorEditor::SetRGB(double r, double g, double b)
{
    rgb_ = color::RedGreenBlue(Clamp<double>(r, 0.0, 1.0), Clamp<double>(g, 0.0, 1.0),
                               Clamp<double>(b, 0.0, 1.0));
    hsv_ = color::HueSaturationValue(rgb_);
    RecvCheckColorModel(true, m_ColorModel, color_channel_);
    sigChange.emit(this);
}

void ColorEditor::SetHSV(double h, double s, double v)
{
    hsv_ = color::HueSaturationValue(Clamp<double>(h, 0.0, 1.0), Clamp<double>(s, 0.0, 1.0),
                                     Clamp<double>(v, 0.0, 1.0));
    rgb_ = color::RedGreenBlue(hsv_);
    RecvCheckColorModel(true, m_ColorModel, color_channel_);
    sigChange.emit(this);
}

void ColorEditor::SetRed(double red) { SetRGB(red, rgb_.g, rgb_.b); }

void ColorEditor::SetGreen(double green) { SetRGB(rgb_.r, green, rgb_.b); }

void ColorEditor::SetBlue(double blue) { SetRGB(rgb_.r, rgb_.g, blue); }

void ColorEditor::SetHue(double hue) { SetHSV(hue, hsv_.saturation, hsv_.value); }

void ColorEditor::SetSaturation(double saturation) { SetHSV(hsv_.hue, saturation, hsv_.value); }

void ColorEditor::SetValue(double value) { SetHSV(hsv_.hue, hsv_.saturation, value); }

void ColorEditor::SetColorModel(color::Model colormodel, color::Channel colorchannel)
{
    if (colormodel == color::HSV) {
        if ((colorchannel != color::HUE) && (colorchannel != color::SATURATION)
            && (colorchannel != color::VALUE)) {
            nuxDebugMsg("[ColorEditor::SetColorModel] The color model(HSV) and the "
                        "color channel don't match.");
            return;
        }
    }

    if (colormodel == color::RGB) {
        if ((colorchannel != color::RED) && (colorchannel != color::GREEN)
            && (colorchannel != color::BLUE)) {
            nuxDebugMsg("[ColorEditor::SetColorModel] The color model(RGB) and the "
                        "color channel don't match.");
            return;
        }
    }

    m_ColorModel   = colormodel;
    color_channel_ = colorchannel;
    RecvCheckColorModel(true, m_ColorModel, color_channel_);
}

color::Model ColorEditor::GetColorModel() const { return m_ColorModel; }

color::Channel ColorEditor::GetColorChannel() const { return color_channel_; }

bool ColorEditor::AcceptKeyNavFocus() { return false; }
}
