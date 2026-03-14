

#include "RGBValuator.h"

#include "/home/talles/Documentos/code/c++/unity/NuxCore/Rect.h"
#include "Area.h"
#include "/home/talles/Documentos/code/c++/nux/NuxGraphics/Events.h"

#include <epoxy/gl_generated.h>
#include <string>
#include <sstream>
#include <ios>

namespace nux
{

RGBValuator::RGBValuator()
    : View(), rgb_(1, 1, 1), hsv_(rgb_), hls_(rgb_), m_color_model(color::RGB),
      m_color_format(color::float)
{
    InitializeLayout();
    SetColorModel(m_color_model);
    SetColorFormat(m_color_format);
    SetRGBA(1.0f, 1.0f, 1.0f, 1.0f);
    InitializeWidgets();
}

RGBValuator::RGBValuator(RGB const &color)
    : View(), rgb_(1, 1, 1), hsv_(rgb_), hls_(rgb_), m_color_model(color::RGB),
      m_color_format(color::float)
{
    InitializeLayout();
    SetColorModel(m_color_model);
    SetColorFormat(m_color_format);
    SetRGBA(color);
    InitializeWidgets();
}

RGBValuator::RGBValuator(color::Model colorModel, float x, float y, float z, float alpha)
    : View(), rgb_(1, 1, 1), hsv_(rgb_), hls_(rgb_), m_color_model(colorModel),
      m_color_format(color::float)
{
    InitializeLayout();

    switch (m_color_model) {
    case color::HSV: {
        SetColorModel(color::HSV);
        SetHSV(x, y, z);
        SetAlpha(alpha);
        break;
    }
    case color::HLS: {
        SetColorModel(color::HLS);
        SetHLS(x, y, z);
        SetAlpha(alpha);
        break;
    }
    default:
    case color::RGB: {
        SetColorModel(color::RGB);
        SetRGBA(x, y, z, alpha);
    }
    }

    SetColorFormat(m_color_format);

    InitializeWidgets();
}
void RGBValuator::InitializeLayout()
{
    hlayout           = new HLayout("RGBValuatorLayout");
    redlayout         = new HLayout("RedLayout");
    greenlayout       = new HLayout("GreenLayout");
    bluelayout        = new HLayout("BlueLayout");
    alphalayout       = new HLayout("AlphaLayout");
    vlayout           = new VLayout("RGBVLayout");
    colormodel_layout = new VLayout("ColorModel");

    m_ColorModel  = new ToggleButton();
    m_ColorFormat = new ToggleButton();

    red_caption_   = new EditTextBox("");
    green_caption_ = new EditTextBox("");
    blue_caption_  = new EditTextBox("");
    alpha_caption_ = new EditTextBox("");

    red_valuator_   = new BasicView();
    green_valuator_ = new BasicView();
    blue_valuator_  = new BasicView();
    alpha_valuator_ = new BasicView();
    color_square_   = new BasicView();

    m_ComponentLabel0 = new BasicView();
    m_ComponentLabel1 = new BasicView();
    m_ComponentLabel2 = new BasicView();
    m_ComponentAlpha  = new BasicView();
}

void RGBValuator::InitializeWidgets()
{
    m_HexRegExp.SetMaximum(255);
    m_HexRegExp.SetMinimum(0);
    m_IntRegExp.SetMaximum(255);
    m_IntRegExp.SetMinimum(0);
    m_DoubleRegExp.SetMaximum(1.0);
    m_DoubleRegExp.SetMinimum(0);


    red_valuator_->mouse_down.connect([this](auto const([this](auto const&... args) { RGBValuator::OnReceiveMouseDown_Red(args...); })... args) { RGBValuator::OnReceiveMouseDown_Red(args...); });
    green_valuator_->mouse_down.connect(
        [this](auto const([this](auto const&... args) { RGBValuator::OnReceiveMouseDown_Green(args...); })... args) { RGBValuator::OnReceiveMouseDown_Green(args...); });
    blue_valuator_->mouse_down.connect([this](auto const([this](auto const&... args) { RGBValuator::OnReceiveMouseDown_Blue(args...); })... args) { RGBValuator::OnReceiveMouseDown_Blue(args...); });
    alpha_valuator_->mouse_down.connect(
        [this](auto const([this](auto const&... args) { RGBValuator::OnReceiveMouseDown_Alpha(args...); })... args) { RGBValuator::OnReceiveMouseDown_Alpha(args...); });
    red_valuator_->mouse_drag.connect([this](auto const([this](auto const&... args) { RGBValuator::OnReceiveMouseDrag_Red(args...); })... args) { RGBValuator::OnReceiveMouseDrag_Red(args...); });
    green_valuator_->mouse_drag.connect(
        [this](auto const([this](auto const&... args) { RGBValuator::OnReceiveMouseDrag_Green(args...); })... args) { RGBValuator::OnReceiveMouseDrag_Green(args...); });
    blue_valuator_->mouse_drag.connect([this](auto const([this](auto const&... args) { RGBValuator::OnReceiveMouseDrag_Blue(args...); })... args) { RGBValuator::OnReceiveMouseDrag_Blue(args...); });
    alpha_valuator_->mouse_drag.connect(
        [this](auto const([this](auto const&... args) { RGBValuator::OnReceiveMouseDrag_Alpha(args...); })... args) { RGBValuator::OnReceiveMouseDrag_Alpha(args...); });
    m_ColorModel->click.connect([this](auto const([this](auto const&... args) { RGBValuator::OnChangeColorModel(args...); })... args) { RGBValuator::OnChangeColorModel(args...); });
    m_ColorFormat->click.connect([this](auto const([this](auto const&... args) { RGBValuator::OnChangeColorFormat(args...); })... args) { RGBValuator::OnChangeColorFormat(args...); });

    m_ColorModel->SetFont(GetSysBoldFont());
    m_ColorFormat->SetFont(GetSysBoldFont());

    red_valuator_->mouse_up.connect([this](auto const([this](auto const&... args) { RGBValuator::OnReceiveMouseUp_Red(args...); })... args) { RGBValuator::OnReceiveMouseUp_Red(args...); });
    green_valuator_->mouse_up.connect([this](auto const([this](auto const&... args) { RGBValuator::OnReceiveMouseUp_Green(args...); })... args) { RGBValuator::OnReceiveMouseUp_Green(args...); });
    blue_valuator_->mouse_up.connect([this](auto const([this](auto const&... args) { RGBValuator::OnReceiveMouseUp_Blue(args...); })... args) { RGBValuator::OnReceiveMouseUp_Blue(args...); });

    red_caption_->sigValidateKeyboardEntry.connect(
        sigc::bind([this](auto const([this](auto const&... args) { RGBValuator::OnComponentInput(args...); })... args) { RGBValuator::OnComponentInput(args...); }, 0));
    green_caption_->sigValidateKeyboardEntry.connect(
        sigc::bind([this](auto const([this](auto const&... args) { RGBValuator::OnComponentInput(args...); })... args) { RGBValuator::OnComponentInput(args...); }, 1));
    blue_caption_->sigValidateKeyboardEntry.connect(
        sigc::bind([this](auto const([this](auto const&... args) { RGBValuator::OnComponentInput(args...); })... args) { RGBValuator::OnComponentInput(args...); }, 2));
    alpha_caption_->sigValidateKeyboardEntry.connect(
        sigc::bind([this](auto const([this](auto const&... args) { RGBValuator::OnComponentInput(args...); })... args) { RGBValuator::OnComponentInput(args...); }, 3));



    red_caption_->SetGeometry(Geometry(0, 0, 42, DEFAULT_WIDGET_HEIGHT));
    red_caption_->SetMaximumHeight(15);

    green_caption_->SetGeometry(Geometry(0, 0, 42, DEFAULT_WIDGET_HEIGHT));
    green_caption_->SetMaximumHeight(15);

    blue_caption_->SetGeometry(Geometry(0, 0, 42, DEFAULT_WIDGET_HEIGHT));
    blue_caption_->SetMaximumHeight(15);

    alpha_caption_->SetGeometry(Geometry(0, 0, 42, DEFAULT_WIDGET_HEIGHT));
    alpha_caption_->SetMaximumHeight(15);

    m_ComponentLabel0->SetMinimumSize(10, DEFAULT_WIDGET_HEIGHT);
    m_ComponentLabel0->SetMaximumHeight(15);


    m_ComponentLabel1->SetMinimumSize(10, DEFAULT_WIDGET_HEIGHT);
    m_ComponentLabel1->SetMaximumHeight(15);


    m_ComponentLabel2->SetMinimumSize(10, DEFAULT_WIDGET_HEIGHT);
    m_ComponentLabel2->SetMaximumHeight(15);


    m_ComponentAlpha->SetMinimumSize(10, DEFAULT_WIDGET_HEIGHT);
    m_ComponentAlpha->SetMaximumHeight(15);


    red_valuator_->SetMinimumSize(3 * DEFAULT_WIDGET_WIDTH, 15);
    red_valuator_->SetMaximumHeight(15);
    red_valuator_->SetGeometry(Geometry(0, 0, DEFAULT_WIDGET_WIDTH, DEFAULT_WIDGET_HEIGHT));

    green_valuator_->SetMinimumSize(3 * DEFAULT_WIDGET_WIDTH, 15);
    green_valuator_->SetMaximumHeight(15);
    green_valuator_->SetGeometry(Geometry(0, 0, DEFAULT_WIDGET_WIDTH, DEFAULT_WIDGET_HEIGHT));

    blue_valuator_->SetMinimumSize(3 * DEFAULT_WIDGET_WIDTH, 15);
    blue_valuator_->SetMaximumHeight(15);
    blue_valuator_->SetGeometry(Geometry(0, 0, DEFAULT_WIDGET_WIDTH, DEFAULT_WIDGET_HEIGHT));

    alpha_valuator_->SetMinimumSize(3 * DEFAULT_WIDGET_WIDTH, 15);
    alpha_valuator_->SetMaximumHeight(15);
    alpha_valuator_->SetGeometry(Geometry(0, 0, DEFAULT_WIDGET_WIDTH, DEFAULT_WIDGET_HEIGHT));

    color_square_->SetMinimumSize(32, 32);
    color_square_->SetGeometry(Geometry(0, 0, 32, 32));
    m_ColorModel->SetMinimumSize(20, 16);
    m_ColorModel->SetLayoutPadding(0, 0, 0, 0);
    m_ColorFormat->SetMinimumSize(20, 16);
    m_ColorFormat->SetLayoutPadding(0, 0, 0, 0);

    redlayout->AddView(m_ComponentLabel0, 0, MINOR_POSITION_CENTER, MINOR_SIZE_MATCHCONTENT);
    redlayout->AddView(red_caption_, 0);
    redlayout->AddView(red_valuator_, 1);
    redlayout->SetSpaceBetweenChildren(4);

    greenlayout->AddView(m_ComponentLabel1, 0, MINOR_POSITION_CENTER, MINOR_SIZE_MATCHCONTENT);
    greenlayout->AddView(green_caption_, 0);
    greenlayout->AddView(green_valuator_, 1);
    greenlayout->SetSpaceBetweenChildren(4);

    bluelayout->AddView(m_ComponentLabel2, 0, MINOR_POSITION_CENTER, MINOR_SIZE_MATCHCONTENT);
    bluelayout->AddView(blue_caption_, 0);
    bluelayout->AddView(blue_valuator_, 1);
    bluelayout->SetSpaceBetweenChildren(4);

    alphalayout->AddView(m_ComponentAlpha, 0, MINOR_POSITION_CENTER, MINOR_SIZE_MATCHCONTENT);
    alphalayout->AddView(alpha_caption_, 0);
    alphalayout->AddView(alpha_valuator_, 1);
    alphalayout->SetSpaceBetweenChildren(4);


    colormodel_layout->AddView(color_square_, 0, eCenter, eFix);
    colormodel_layout->AddView(m_ColorModel, 0, eCenter, MINOR_SIZE_FULL);
    colormodel_layout->AddView(m_ColorFormat, 0, eCenter, MINOR_SIZE_FULL);
    colormodel_layout->SetSpaceBetweenChildren(2);

    hlayout->AddView(colormodel_layout, 0, MINOR_POSITION_START, MINOR_SIZE_MATCHCONTENT);

    vlayout->AddLayout(redlayout, 0);
    vlayout->AddLayout(greenlayout, 0);
    vlayout->AddLayout(bluelayout, 0);
    vlayout->AddLayout(alphalayout, 0);
    vlayout->SetSpaceBetweenChildren(2);
    vlayout->SetTopAndBottomPadding(4);
    vlayout->SetLeftAndRightPadding(4);
    vlayout->SetContentDistribution(MAJOR_POSITION_CENTER);

    hlayout->AddLayout(vlayout, 1, MINOR_POSITION_CENTER, MINOR_SIZE_FULL);
    hlayout->SetSpaceBetweenChildren(2);
    hlayout->SetLeftAndRightPadding(6, 6);
    hlayout->SetTopAndBottomPadding(0);

    SetCompositionLayout(hlayout);

    NTextureData image;
    MakeCheckBoardImage(image.GetSurface(0), 64, 64, RGB(0xff000000), RGB(0xff323232), 4, 4);
    IOpenGLBaseTexture *CheckboardPattern
        = nux::GraphicsEngine::GetPtr().GetGpuDevice()->CreateSystemCapableTexture();
    CheckboardPattern->Update(&image);

    TexCoordXForm texxform;
    texxform.SetTexCoordType(TexCoordXForm::OFFSET_COORD);
    texxform.SetWrap(TEXWRAP_REPEAT, TEXWRAP_REPEAT);
    m_CheckboardLayer
        = new TextureLayer(CheckboardPattern->GetDeviceTexture(), texxform, color::White);

    CheckboardPattern->
}

RGBValuator::~RGBValuator() { delete (m_CheckboardLayer); }

void RGBValuator::DrawRedMarker(GraphicsEngine &graphics_engine)
{
    int marker_position_x;
    int marker_position_y;

    float percent = 0.0f;

    if (m_color_model == color::RGB)
        percent = rgb_.r;

    if (m_color_model == color::HSV)
        percent = hsv_.hue;

    if (m_color_model == color::HLS)
        percent = hls_.hue;

    graphics_engine.PushClippingRectangle(red_valuator_->GetGeometry());

    marker_position_x = red_valuator_->GetBaseX() + percent * red_valuator_->GetBaseWidth();
    marker_position_y = red_valuator_->GetBaseY() + red_valuator_->GetBaseHeight();
    GetPainter().Draw2DTriangleColor(graphics_engine, marker_position_x - 5, marker_position_y,
                                     marker_position_x, marker_position_y - 5,
                                     marker_position_x + 5, marker_position_y, RGB(0xFF000000));

    GetPainter().Draw2DTriangleColor(graphics_engine, marker_position_x - 4, marker_position_y,
                                     marker_position_x, marker_position_y - 4,
                                     marker_position_x + 4, marker_position_y,
                                     RGB(0.7f, 0.7f, 0.7f, 1.0f));

    graphics_engine.PopClippingRectangle();
}

void RGBValuator::DrawGreenMarker(GraphicsEngine &graphics_engine)
{
    int marker_position_x;
    int marker_position_y;

    float percent = 0.0f;

    if (m_color_model == color::RGB)
        percent = rgb_.g;

    if (m_color_model == color::HSV)
        percent = hsv_.saturation;

    if (m_color_model == color::HLS)
        percent = hls_.lightness;

    graphics_engine.PushClippingRectangle(green_valuator_->GetGeometry());

    marker_position_x = green_valuator_->GetBaseX() + percent * green_valuator_->GetBaseWidth();
    marker_position_y = green_valuator_->GetBaseY() + green_valuator_->GetBaseHeight();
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

void RGBValuator::DrawBlueMarker(GraphicsEngine &graphics_engine)
{
    int marker_position_x;
    int marker_position_y;

    float percent = 0.0f;

    if (m_color_model == color::RGB)
        percent = rgb_.b;

    if (m_color_model == color::HSV)
        percent = hsv_.value;

    if (m_color_model == color::HLS)
        percent = hls_.saturation;

    graphics_engine.PushClippingRectangle(blue_valuator_->GetGeometry());

    marker_position_x = blue_valuator_->GetBaseX() + percent * blue_valuator_->GetBaseWidth();
    marker_position_y = blue_valuator_->GetBaseY() + blue_valuator_->GetBaseHeight();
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

void RGBValuator::DrawAlphaMarker(GraphicsEngine &graphics_engine)
{
    int marker_position_x;
    int marker_position_y;

    graphics_engine.PushClippingRectangle(alpha_valuator_->GetGeometry());

    marker_position_x = alpha_valuator_->GetBaseX() + alpha_ * alpha_valuator_->GetBaseWidth();
    marker_position_y = alpha_valuator_->GetBaseY() + alpha_valuator_->GetBaseHeight();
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

void RGBValuator::Draw(GraphicsEngine &graphics_engine, bool )
{
    Geometry base = GetGeometry();

    graphics_engine.PushClippingRectangle(base);
    GetPainter().PushDrawShapeLayer(graphics_engine, vlayout->GetGeometry(), eSHAPE_CORNER_ROUND4,
                                    RGB(0xFF000000), eAllCorners, true);

    if (m_color_model == color::RGB) {
        DrawRGB(graphics_engine);
    } else if (m_color_model == color::HSV) {
        DrawHSV(graphics_engine);
    } else if (m_color_model == color::HLS) {
        DrawHLS(graphics_engine);
    }

    GetPainter().PaintTextLineStatic(graphics_engine, GetSysBoldFont(),
                                     m_ComponentLabel0->GetGeometry(),
                                     m_ComponentLabel0->GetBaseString(), RGB(0xFFFFFFFF));
    GetPainter().PaintTextLineStatic(graphics_engine, GetSysBoldFont(),
                                     m_ComponentLabel1->GetGeometry(),
                                     m_ComponentLabel1->GetBaseString(), RGB(0xFFFFFFFF));
    GetPainter().PaintTextLineStatic(graphics_engine, GetSysBoldFont(),
                                     m_ComponentLabel2->GetGeometry(),
                                     m_ComponentLabel2->GetBaseString(), RGB(0xFFFFFFFF));
    GetPainter().PaintTextLineStatic(graphics_engine, GetSysBoldFont(),
                                     m_ComponentAlpha->GetGeometry(),
                                     m_ComponentAlpha->GetBaseString(), RGB(0xFFFFFFFF));

    DrawRedMarker(graphics_engine);
    DrawGreenMarker(graphics_engine);
    DrawBlueMarker(graphics_engine);
    DrawAlphaMarker(graphics_engine);

    GetPainter().PopBackground();
    graphics_engine.PopClippingRectangle();
}

void RGBValuator::DrawContent(GraphicsEngine &graphics_engine, bool force_draw)
{
    Geometry base = GetGeometry();
    graphics_engine.PushClippingRectangle(base);

    red_caption_->ProcessDraw(graphics_engine, force_draw);
    green_caption_->ProcessDraw(graphics_engine, force_draw);
    blue_caption_->ProcessDraw(graphics_engine, force_draw);
    alpha_caption_->ProcessDraw(graphics_engine, force_draw);

    m_ColorModel->ProcessDraw(graphics_engine,
                              force_draw);

    m_ColorFormat->ProcessDraw(graphics_engine,
                               force_draw);

    graphics_engine.PopClippingRectangle();
}

void RGBValuator::DrawRGB(GraphicsEngine &graphics_engine)
{

    Geometry P = red_valuator_->GetGeometry();
    GetPainter().Paint2DQuadColor(graphics_engine, P, RGB(0.0f, rgb_.g, rgb_.b),
                                  RGB(0.0f, rgb_.g, rgb_.b), RGB(1.0f, rgb_.g, rgb_.b),
                                  RGB(1.0f, rgb_.g, rgb_.b));


    P = green_valuator_->GetGeometry();
    GetPainter().Paint2DQuadColor(graphics_engine, P, RGB(rgb_.r, 0.0f, rgb_.b),
                                  RGB(rgb_.r, 0.0f, rgb_.b), RGB(rgb_.r, 1.0f, rgb_.b),
                                  RGB(rgb_.r, 1.0f, rgb_.b));


    P = blue_valuator_->GetGeometry();
    GetPainter().Paint2DQuadColor(graphics_engine, P, RGB(rgb_.r, rgb_.g, 0.0f),
                                  RGB(rgb_.r, rgb_.g, 0.0f), RGB(rgb_.r, rgb_.g, 1.0f),
                                  RGB(rgb_.r, rgb_.g, 1.0f));


    P = alpha_valuator_->GetGeometry();
    m_CheckboardLayer->SetGeometry(P);
    m_CheckboardLayer->Renderlayer(graphics_engine);

    graphics_engine.GetRenderStates().SetBlend(true, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    GetPainter().Paint2DQuadColor(graphics_engine, P, RGB(0.0f, 0.0f, 0.0f, 0.0f),
                                  RGB(0.0f, 0.0f, 0.0f, 0.0f), RGB(rgb_.r, rgb_.g, rgb_.b, 1.0f),
                                  RGB(rgb_.r, rgb_.g, rgb_.b, 1.0f));
    graphics_engine.GetRenderStates().SetBlend(false);

    P = color_square_->GetGeometry();
    GetPainter().Paint2DQuadColor(graphics_engine, P, RGB(rgb_.r, rgb_.g, rgb_.b),
                                  RGB(rgb_.r, rgb_.g, rgb_.b), RGB(rgb_.r, rgb_.g, rgb_.b),
                                  RGB(rgb_.r, rgb_.g, rgb_.b));

    m_ColorModel->ProcessDraw(graphics_engine, true);
    m_ColorFormat->ProcessDraw(graphics_engine, true);
}

void RGBValuator::DrawHSV(GraphicsEngine &graphics_engine)
{

    Geometry P = red_valuator_->GetGeometry();
    float s    = 0;
    float v    = 1;
    float fw   = P.GetWidth() / 6;

    Geometry p = Geometry(P.x, P.y, fw, P.GetHeight());
    GetPainter().Paint2DQuadColor(graphics_engine, p, RGB(1.0f * v, s * v, s * v),
                                  RGB(1.0f * v, s * v, s * v), RGB(1.0f * v, 1.0f * v, s * v),
                                  RGB(1.0f * v, 1.0f * v, s * v));
    p.SetX(P.x + fw);
    GetPainter().Paint2DQuadColor(graphics_engine, p, RGB(1.0f * v, 1.0f * v, s * v),
                                  RGB(1.0f * v, 1.0f * v, s * v), RGB(s * v, 1.0f * v, s * v),
                                  RGB(s * v, 1.0f * v, s * v));

    p.SetX(P.x + 2 * fw);
    GetPainter().Paint2DQuadColor(graphics_engine, p, RGB(s * v, 1.0f * v, s * v),
                                  RGB(s * v, 1.0f * v, s * v), RGB(s * v, 1.0f * v, 1.0f * v),
                                  RGB(s * v, 1.0f * v, 1.0f * v));
    p.SetX(P.x + 3 * fw);
    GetPainter().Paint2DQuadColor(graphics_engine, p, RGB(s * v, 1.0f * v, 1.0f * v),
                                  RGB(s * v, 1.0f * v, 1.0f * v), RGB(s * v, s * v, 1.0f * v),
                                  RGB(s * v, s * v, 1.0f * v));

    p.SetX(P.x + 4 * fw);
    GetPainter().Paint2DQuadColor(graphics_engine, p, RGB(s * v, s * v, 1.0f * v),
                                  RGB(s * v, s * v, 1.0f * v), RGB(1.0f * v, s * v, 1.0f * v),
                                  RGB(1.0f * v, s * v, 1.0f * v));
    p.SetX(P.x + 5 * fw);
    p.SetWidth(P.GetWidth() - 5 * fw);
    GetPainter().Paint2DQuadColor(graphics_engine, p, RGB(1.0f * v, s * v, 1.0f * v),
                                  RGB(1.0f * v, s * v, 1.0f * v), RGB(1.0f * v, s * v, s * v),
                                  RGB(1.0f * v, s * v, s * v));

    s = 1.0f - hsv_.saturation;
    v = hsv_.value;

    float hue = hsv_.hue;
    if (hue == 1.0f)
        hue = 0.0f;

    color::RedGreenBlue rgb(color::HueSaturationValue(hue, 1, 1));
    RGB value_gray(v, v, v);
    RGB value_color(RGB(rgb) * v);

    P = green_valuator_->GetGeometry();
    GetPainter().Paint2DQuadColor(graphics_engine, P, value_gray, value_gray, value_color,
                                  value_color);

    rgb = color::RedGreenBlue(color::HueSaturationValue(hue, hsv_.saturation, 1));

    P = blue_valuator_->GetGeometry();
    GetPainter().Paint2DQuadColor(graphics_engine, P, color::Black, color::Black, RGB(rgb),
                                  RGB(rgb));

    rgb = color::RedGreenBlue(color::HueSaturationValue(hue, hsv_.saturation, hsv_.value));


    P = alpha_valuator_->GetGeometry();
    m_CheckboardLayer->SetGeometry(P);
    m_CheckboardLayer->Renderlayer(graphics_engine);

    graphics_engine.GetRenderStates().SetBlend(true, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    GetPainter().Paint2DQuadColor(graphics_engine, P, RGB(0.0f, 0.0f, 0.0f, 0.0f),
                                  RGB(0.0f, 0.0f, 0.0f, 0.0f), RGB(rgb), RGB(rgb));
    graphics_engine.GetRenderStates().SetBlend(false);

    P = color_square_->GetGeometry();
    GetPainter().Paint2DQuadColor(graphics_engine, P, RGB(rgb));

    m_ColorModel->ProcessDraw(graphics_engine, true);
    m_ColorFormat->ProcessDraw(graphics_engine, true);
}

void RGBValuator::DrawHLS(GraphicsEngine &graphics_engine)
{

    Geometry P = red_valuator_->GetGeometry();
    float s    = 0;
    float l    = 1;
    float fw   = P.GetWidth() / 6;

    Geometry p = Geometry(P.x, P.y, fw, P.GetHeight());
    GetPainter().Paint2DQuadColor(graphics_engine, p, RGB(1.0f * l, s * l, s * l),
                                  RGB(1.0f * l, s * l, s * l), RGB(1.0f * l, 1.0f * l, s * l),
                                  RGB(1.0f * l, 1.0f * l, s * l));
    p.SetX(P.x + fw);
    GetPainter().Paint2DQuadColor(graphics_engine, p, RGB(1.0f * l, 1.0f * l, s * l),
                                  RGB(1.0f * l, 1.0f * l, s * l), RGB(s * l, 1.0f * l, s * l),
                                  RGB(s * l, 1.0f * l, s * l));

    p.SetX(P.x + 2 * fw);
    GetPainter().Paint2DQuadColor(graphics_engine, p, RGB(s * l, 1.0f * l, s * l),
                                  RGB(s * l, 1.0f * l, s * l), RGB(s * l, 1.0f * l, 1.0f * l),
                                  RGB(s * l, 1.0f * l, 1.0f * l));
    p.SetX(P.x + 3 * fw);
    GetPainter().Paint2DQuadColor(graphics_engine, p, RGB(s * l, 1.0f * l, 1.0f * l),
                                  RGB(s * l, 1.0f * l, 1.0f * l), RGB(s * l, s * l, 1.0f * l),
                                  RGB(s * l, s * l, 1.0f * l));

    p.SetX(P.x + 4 * fw);
    GetPainter().Paint2DQuadColor(graphics_engine, p, RGB(s * l, s * l, 1.0f * l),
                                  RGB(s * l, s * l, 1.0f * l), RGB(1.0f * l, s * l, 1.0f * l),
                                  RGB(1.0f * l, s * l, 1.0f * l));
    p.SetX(P.x + 5 * fw);
    p.SetWidth(P.GetWidth() - 5 * fw);
    GetPainter().Paint2DQuadColor(graphics_engine, p, RGB(1.0f * l, s * l, 1.0f * l),
                                  RGB(1.0f * l, s * l, 1.0f * l), RGB(1.0f * l, s * l, s * l),
                                  RGB(1.0f * l, s * l, s * l));

    s = 1.0f - hls_.saturation;
    l = hls_.lightness;

    float Hue;

    if (hls_.hue == 1.0f)
        Hue = 0.0f;
    else
        Hue = hls_.hue;



    color::RedGreenBlue rgb(color::HueSaturationValue(Hue, 1, 1));

    float r = rgb.r;
    float g = rgb.g;
    float b = rgb.b;


    P  = green_valuator_->GetGeometry();
    fw = P.GetWidth() / 2;
    p  = Geometry(P.x, P.y, fw, P.GetHeight());
    GetPainter().Paint2DQuadColor(
        graphics_engine, p, RGB(0.0f, 0.0f, 0.0f), RGB(0.0f, 0.0f, 0.0f),
        RGB(r * (1 - s) + 0.5f * s, g * (1 - s) + 0.5f * s, b * (1 - s) + 0.5f * s),
        RGB(r * (1 - s) + 0.5f * s, g * (1 - s) + 0.5f * s, b * (1 - s) + 0.5f * s));
    p.SetX(P.x + fw);
    GetPainter().Paint2DQuadColor(
        graphics_engine, p,
        RGB(r * (1 - s) + 0.5f * s, g * (1 - s) + 0.5f * s, b * (1 - s) + 0.5f * s),
        RGB(r * (1 - s) + 0.5f * s, g * (1 - s) + 0.5f * s, b * (1 - s) + 0.5f * s),
        RGB(1.0f, 1.0f, 1.0f), RGB(1.0f, 1.0f, 1.0f));



    float cr, cg, cb;

    if (l > 0.5) {
        float factor = (l - 0.5f) / 0.5f;
        cr           = (1 - factor) * r * (1 - s) + 0.5 * s + factor * 1.0f;
        cg           = (1 - factor) * g * (1 - s) + 0.5 * s + factor * 1.0f;
        cb           = (1 - factor) * b * (1 - s) + 0.5 * s + factor * 1.0f;
    } else {
        float factor = l / 0.5f;
        cr           = (factor)*r * (1 - s) + 0.5 * s;
        cg           = (factor)*g * (1 - s) + 0.5 * s;
        cb           = (factor)*b * (1 - s) + 0.5 * s;
    }

    P = blue_valuator_->GetGeometry();
    GetPainter().Paint2DQuadColor(graphics_engine, P, RGB(l, l, l), RGB(l, l, l), RGB(cr, cg, cb),
                                  RGB(cr, cg, cb));



    rgb = color::RedGreenBlue(hls_);


    P = alpha_valuator_->GetGeometry();
    m_CheckboardLayer->SetGeometry(P);
    m_CheckboardLayer->Renderlayer(graphics_engine);

    graphics_engine.GetRenderStates().SetBlend(true, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    GetPainter().Paint2DQuadColor(graphics_engine, P, RGB(0.0f, 0.0f, 0.0f, 0.0f),
                                  RGB(0.0f, 0.0f, 0.0f, 0.0f), RGB(rgb), RGB(rgb));
    graphics_engine.GetRenderStates().SetBlend(false);

    P = color_square_->GetGeometry();
    GetPainter().Paint2DQuadColor(graphics_engine, P, RGB(rgb));

    m_ColorModel->ProcessDraw(graphics_engine, true);
    m_ColorFormat->ProcessDraw(graphics_engine, true);
}

void RGBValuator::SetRGBA(RGB const &color) { SetRGBA(color.r, color.g, color.b, color.alpha); }

void RGBValuator::SetRGBA(float r, float g, float b, float a)
{
    SetRGB(r, g, b);
    SetAlpha(a);
}

void RGBValuator::SetRGB(RGB const &color) { SetRGB(color.r, color.g, color.b); }

std::string as_hex(float f)
{
    std::ostringstream s;
    s << std::hex << static_cast<int>(f);
    return s.str();
}

std::string as_dec(float f)
{
    std::ostringstream s;
    s << static_cast<int>(f);
    return s.str();
}

std::string as_float(float f)
{
    std::ostringstream s;
    s << std::setprecision(3) << f;
    return s.str();
}

void RGBValuator::SetRGB(float r, float g, float b)
{
    rgb_.r = Clamp(r, 0.0f, 1.0f);
    rgb_.g = Clamp(g, 0.0f, 1.0f);
    rgb_.b = Clamp(b, 0.0f, 1.0f);

    bool RedEditSelected   = red_caption_->IsTextSelected();
    bool GreenEditSelected = green_caption_->IsTextSelected();
    bool BlueEditSelected  = blue_caption_->IsTextSelected();

    if (m_color_format == color::HEX) {
        red_caption_->SetText(as_hex(rgb_.r * 255));
        green_caption_->SetText(as_hex(rgb_.g * 255));
        blue_caption_->SetText(as_hex(rgb_.b * 255));
    } else if (m_color_format == color::int) {
        red_caption_->SetText(as_dec(rgb_.r * 255));
        green_caption_->SetText(as_dec(rgb_.g * 255));
        blue_caption_->SetText(as_dec(rgb_.b * 255));
    } else {
        red_caption_->SetText(as_float(rgb_.r));
        green_caption_->SetText(as_float(rgb_.g));
        blue_caption_->SetText(as_float(rgb_.b));
    }





    if (RedEditSelected)
        red_caption_->m_KeyboardHandler.SelectAllText();

    if (GreenEditSelected)
        green_caption_->m_KeyboardHandler.SelectAllText();

    if (BlueEditSelected)
        blue_caption_->m_KeyboardHandler.SelectAllText();

    sigColorChanged.emit(rgb_.r, rgb_.g, rgb_.b, alpha_);
}

void RGBValuator::SetHSV(float h, float s, float v)
{
    hsv_.hue        = Clamp(h, 0.0f, 1.0f);
    hsv_.saturation = Clamp(s, 0.0f, 1.0f);
    hsv_.value      = Clamp(v, 0.0f, 1.0f);

    bool RedEditSelected   = red_caption_->IsTextSelected();
    bool GreenEditSelected = green_caption_->IsTextSelected();
    bool BlueEditSelected  = blue_caption_->IsTextSelected();

    if (m_color_format == color::HEX) {
        red_caption_->SetText(as_hex(hsv_.hue * 255));
        green_caption_->SetText(as_hex(hsv_.saturation * 255));
        blue_caption_->SetText(as_hex(hsv_.value * 255));
    } else if (m_color_format == color::int) {
        red_caption_->SetText(as_dec(hsv_.hue * 255));
        green_caption_->SetText(as_dec(hsv_.saturation * 255));
        blue_caption_->SetText(as_dec(hsv_.value * 255));
    } else {
        red_caption_->SetText(as_float(hsv_.hue));
        green_caption_->SetText(as_float(hsv_.saturation));
        blue_caption_->SetText(as_float(hsv_.value));
    }

    if (hsv_.hue >= 1.0f) {
        hsv_.hue = 1.0f;

    }

    if (RedEditSelected)
        red_caption_->m_KeyboardHandler.SelectAllText();

    if (GreenEditSelected)
        green_caption_->m_KeyboardHandler.SelectAllText();

    if (BlueEditSelected)
        blue_caption_->m_KeyboardHandler.SelectAllText();

    rgb_ = color::RedGreenBlue(hsv_);
    sigColorChanged.emit(rgb_.r, rgb_.g, rgb_.b, alpha_);
}

void RGBValuator::SetHLS(float h, float l, float s)
{
    hls_.hue        = Clamp(h, 0.0f, 1.0f);
    hls_.lightness  = Clamp(l, 0.0f, 1.0f);
    hls_.saturation = Clamp(s, 0.0f, 1.0f);

    bool RedEditSelected   = red_caption_->IsTextSelected();
    bool GreenEditSelected = green_caption_->IsTextSelected();
    bool BlueEditSelected  = blue_caption_->IsTextSelected();

    if (m_color_format == color::HEX) {
        red_caption_->SetText(as_hex(hls_.hue * 255));
        green_caption_->SetText(as_hex(hls_.lightness * 255));
        blue_caption_->SetText(as_hex(hls_.saturation * 255));
    } else if (m_color_format == color::int) {
        red_caption_->SetText(as_dec(hls_.hue * 255));
        green_caption_->SetText(as_dec(hls_.lightness * 255));
        blue_caption_->SetText(as_dec(hls_.saturation * 255));
    } else {
        red_caption_->SetText(as_float(hls_.hue));
        green_caption_->SetText(as_float(hls_.lightness));
        blue_caption_->SetText(as_float(hls_.saturation));
    }

    if (hls_.hue >= 1.0f) {
        hls_.hue = 1.0f;

    }

    if (RedEditSelected)
        red_caption_->m_KeyboardHandler.SelectAllText();

    if (GreenEditSelected)
        green_caption_->m_KeyboardHandler.SelectAllText();

    if (BlueEditSelected)
        blue_caption_->m_KeyboardHandler.SelectAllText();

    rgb_ = color::RedGreenBlue(hls_);
    sigColorChanged.emit(rgb_.r, rgb_.g, rgb_.b, alpha_);
}

void RGBValuator::SetAlpha(float alpha)
{
    alpha_ = Clamp(alpha, 0.0f, 1.0f);

    if (m_color_format == color::HEX) {
        alpha_caption_->SetText(as_hex(alpha_ * 255));
    } else if (m_color_format == color::int) {
        alpha_caption_->SetText(as_dec(alpha_ * 255));
    } else {
        alpha_caption_->SetText(as_float(alpha_));
    }

    sigColorChanged.emit(rgb_.r, rgb_.g, rgb_.b, alpha_);
}

void RGBValuator::OnReceiveMouseDown_Red(int x, int , unsigned long ,
                                         unsigned long key_flags)
{
    if (m_color_model == color::RGB) {
        if (x < 0)
            rgb_.r = 0.0f;
        else if (x > red_valuator_->GetBaseWidth())
            rgb_.r = 1.0f;
        else
            rgb_.r = (float)x / (float)red_valuator_->GetBaseWidth();

        if (key_flags & NUX_STATE_CTRL) {
            SetRGB(rgb_.r, rgb_.r, rgb_.r);
        } else {
            SetRGB(rgb_.r, rgb_.g, rgb_.b);
        }
    } else if (m_color_model == color::HSV) {
        if (x < 0)
            hsv_.hue = 0.0f;
        else if (x > red_valuator_->GetBaseWidth())
            hsv_.hue = 1.0f;
        else
            hsv_.hue = (float)x / (float)red_valuator_->GetBaseWidth();

        if (key_flags & NUX_STATE_CTRL) {
            SetHSV(hsv_.hue, hsv_.hue, hsv_.hue);
        } else {
            SetHSV(hsv_.hue, hsv_.saturation, hsv_.value);
        }
    } else if (m_color_model == color::HLS) {
        if (x < 0)
            hls_.hue = 0.0f;
        else if (x > red_valuator_->GetBaseWidth())
            hls_.hue = 1.0f;
        else
            hls_.hue = (float)x / (float)red_valuator_->GetBaseWidth();

        if (key_flags & NUX_STATE_CTRL) {
            SetHLS(hls_.hue, hls_.hue, hls_.hue);
        } else {
            SetHLS(hls_.hue, hls_.lightness, hls_.saturation);
        }
    }
}

void RGBValuator::OnReceiveMouseDown_Green(int x, int , unsigned long ,
                                           unsigned long key_flags)
{
    if (m_color_model == color::RGB) {
        if (x < 0)
            rgb_.g = 0.0f;
        else if (x > green_valuator_->GetBaseWidth())
            rgb_.g = 1.0f;
        else
            rgb_.g = (float)x / (float)green_valuator_->GetBaseWidth();

        if (key_flags & NUX_STATE_CTRL) {
            SetRGB(rgb_.g, rgb_.g, rgb_.g);
        } else {
            SetRGB(rgb_.r, rgb_.g, rgb_.b);
        }
    } else if (m_color_model == color::HSV) {
        if (x < 0)
            hsv_.saturation = 0.0f;
        else if (x > green_valuator_->GetBaseWidth())
            hsv_.saturation = 1.0f;
        else
            hsv_.saturation = (float)x / (float)green_valuator_->GetBaseWidth();

        if (key_flags & NUX_STATE_CTRL) {
            SetHSV(hsv_.saturation, hsv_.saturation, hsv_.saturation);
        } else {
            SetHSV(hsv_.hue, hsv_.saturation, hsv_.value);
        }
    } else if (m_color_model == color::HLS) {
        if (x < 0)
            hls_.lightness = 0.0f;
        else if (x > green_valuator_->GetBaseWidth())
            hls_.lightness = 1.0f;
        else
            hls_.lightness = (float)x / (float)green_valuator_->GetBaseWidth();

        if (key_flags & NUX_STATE_CTRL) {
            SetHLS(hls_.lightness, hls_.lightness, hls_.lightness);
        } else {
            SetHLS(hls_.hue, hls_.lightness, hls_.saturation);
        }
    }
}

void RGBValuator::OnReceiveMouseDown_Blue(int x, int , unsigned long ,
                                          unsigned long key_flags)
{
    if (m_color_model == color::RGB) {
        if (x < 0)
            rgb_.b = 0.0f;
        else if (x > blue_valuator_->GetBaseWidth())
            rgb_.b = 1.0f;
        else
            rgb_.b = (float)x / (float)blue_valuator_->GetBaseWidth();

        if (key_flags & NUX_STATE_CTRL) {
            SetRGB(rgb_.b, rgb_.b, rgb_.b);
        } else {
            SetRGB(rgb_.r, rgb_.g, rgb_.b);
        }
    } else if (m_color_model == color::HSV) {
        if (x < 0)
            hsv_.value = 0.0f;
        else if (x > blue_valuator_->GetBaseWidth())
            hsv_.value = 1.0f;
        else
            hsv_.value = (float)x / (float)blue_valuator_->GetBaseWidth();

        if (key_flags & NUX_STATE_CTRL) {
            SetHSV(hsv_.value, hsv_.value, hsv_.value);
        } else {
            SetHSV(hsv_.hue, hsv_.saturation, hsv_.value);
        }
    } else if (m_color_model == color::HLS) {
        if (x < 0)
            hls_.saturation = 0.0f;
        else if (x > blue_valuator_->GetBaseWidth())
            hls_.saturation = 1.0f;
        else
            hls_.saturation = (float)x / (float)blue_valuator_->GetBaseWidth();

        if (key_flags & NUX_STATE_CTRL) {
            SetHLS(hls_.saturation, hls_.saturation, hls_.saturation);
        } else {
            SetHLS(hls_.hue, hls_.lightness, hls_.saturation);
        }
    }
}

void RGBValuator::OnReceiveMouseDown_Alpha(int x, int , unsigned long ,
                                           unsigned long )
{
    if (x < 0)
        alpha_ = 0.0f;
    else if (x > alpha_valuator_->GetBaseWidth())
        alpha_ = 1.0f;
    else
        alpha_ = (float)x / (float)alpha_valuator_->GetBaseWidth();

    SetAlpha(alpha_);
}

void RGBValuator::OnReceiveMouseDrag_Red(int x, int y, int , int ,
                                         unsigned long button_flags, unsigned long key_flags)
{ OnReceiveMouseDown_Red(x, y, button_flags, key_flags); }

void RGBValuator::OnReceiveMouseDrag_Green(int x, int y, int , int ,
                                           unsigned long button_flags, unsigned long key_flags)
{ OnReceiveMouseDown_Green(x, y, button_flags, key_flags); }

void RGBValuator::OnReceiveMouseDrag_Blue(int x, int y, int , int ,
                                          unsigned long button_flags, unsigned long key_flags)
{ OnReceiveMouseDown_Blue(x, y, button_flags, key_flags); }

void RGBValuator::OnReceiveMouseDrag_Alpha(int x, int y, int , int ,
                                           unsigned long button_flags, unsigned long key_flags)
{ OnReceiveMouseDown_Alpha(x, y, button_flags, key_flags); }

void RGBValuator::OnReceiveMouseUp_Red(int , int , unsigned long ,
                                       unsigned long )
{
    if (m_color_model == color::HSV) {
        if (hsv_.hue >= 1.0f) {
            hsv_.hue = 1.0f;

        }

        if (hsv_.saturation <= 0.0f) {

        }

        if (hsv_.value <= 0.0f) {


        }

        SetHSV(hsv_.hue, hsv_.saturation, hsv_.value);
    }

    if (m_color_model == color::HLS) {
        if (hls_.hue >= 1.0f) {
            hls_.hue = 1.0f;

        }

        if (hls_.saturation <= 0.0f) {

        }

        if (hls_.lightness <= 0.0f || hls_.lightness >= 1.0f) {


        }

        SetHLS(hls_.hue, hls_.lightness, hls_.saturation);
    }
}

void RGBValuator::OnReceiveMouseUp_Green(int , int ,
                                         unsigned long ,
                                         unsigned long )
{
    if (m_color_model == color::HSV) {
        if (hsv_.hue >= 1.0f) {
            hsv_.hue = 1.0f;

        }

        if (hsv_.saturation <= 0.0f) {

        }

        if (hsv_.value <= 0.0f) {


        }

        SetHSV(hsv_.hue, hsv_.saturation, hsv_.value);
    }

    if (m_color_model == color::HLS) {
        if (hls_.hue >= 1.0f) {
            hls_.hue = 1.0f;

        }

        if (hls_.saturation <= 0.0f) {

        }

        if (hls_.lightness <= 0.0f || hls_.lightness >= 1.0f) {


        }

        SetHLS(hls_.hue, hls_.lightness, hls_.saturation);
    }
}

void RGBValuator::OnReceiveMouseUp_Blue(int , int , unsigned long ,
                                        unsigned long )
{
    if (m_color_model == color::HSV) {
        if (hsv_.hue >= 1.0f) {
            hsv_.hue = 1.0f;

        }

        if (hsv_.saturation <= 0.0f) {

        }

        if (hsv_.value <= 0.0f) {


        }

        SetHSV(hsv_.hue, hsv_.saturation, hsv_.value);
    }

    if (m_color_model == color::HLS) {
        if (hls_.hue >= 1.0f) {
            hls_.hue = 1.0f;

        }

        if (hls_.saturation <= 0.0f) {

        }

        if (hls_.lightness <= 0.0f || hls_.lightness >= 1.0f) {


        }

        SetHLS(hls_.hue, hls_.lightness, hls_.saturation);
    }
}

void RGBValuator::RecvMouseDownColorModel(int , int ,
                                          unsigned long ,
                                          unsigned long )
{
}

void RGBValuator::OnChangeColorModel(AbstractButton * )
{
    if (m_color_model == color::RGB) {
        SetColorModel(color::HLS);
        hls_ = color::HueLightnessSaturation(rgb_);
        SetHLS(hls_.hue, hls_.lightness, hls_.saturation);
    } else if (m_color_model == color::HLS) {
        SetColorModel(color::HSV);
        rgb_ = color::RedGreenBlue(hls_);
        hsv_ = color::HueSaturationValue(rgb_);
        SetHSV(hsv_.hue, hsv_.saturation, hsv_.value);

        if (hsv_.hue == -1.0f) {
            hsv_.hue = 0;
        }
    } else if (m_color_model == color::HSV) {
        SetColorModel(color::RGB);
        rgb_ = color::RedGreenBlue(hsv_);
        SetRGB(rgb_.r, rgb_.g, rgb_.b);
    }
}

void RGBValuator::OnChangeColorFormat(AbstractButton * )
{
    if (m_color_format == color::float) {
        SetColorFormat(color::int);
    } else if (m_color_format == color::int) {
        SetColorFormat(color::HEX);
    } else if (m_color_format == color::HEX) {
        SetColorFormat(color::float);
    }
}

void RGBValuator::OnComponentInput(EditTextBox * , const std::string &s,
                                   int componentIndex)
{
    float f = 0;

    if ((m_color_format == color::HEX)
        && (m_HexRegExp.Validate(s.c_str()) == Validator::Acceptable)) {
        f = (float)m_HexRegExp.ToInteger(s.c_str()) / 255.0f;
    } else if ((m_color_format == color::int)&&(m_IntRegExp.Validate(s.c_str())
                                                == Validator::Acceptable)) {
        f = (float)m_IntRegExp.ToInteger(s.c_str()) / 255.0f;
    } else {
        f = (float)m_DoubleRegExp.ToDouble(s.c_str());
    }

    f = Clamp(f, 0.0f, 1.0f);

    if (componentIndex == 0) {
        f = Clamp(f, 0.0f, 1.0f);

        if (m_color_model == color::RGB) {
            rgb_.r = f;
            SetRGB(rgb_.r, rgb_.g, rgb_.b);
        } else if (m_color_model == color::HSV) {
            hsv_.hue = f;
            OnReceiveMouseUp_Red(0, 0, 0, 0);
            SetHSV(hsv_.hue, hsv_.saturation, hsv_.value);
        } else if (m_color_model == color::HLS) {
            hls_.hue = f;
            OnReceiveMouseUp_Red(0, 0, 0, 0);
            SetHLS(hls_.hue, hls_.lightness, hls_.saturation);
        }
    }

    if (componentIndex == 1) {
        f = Clamp(f, 0.0f, 1.0f);

        if (m_color_model == color::RGB) {
            rgb_.g = f;
            SetRGB(rgb_.r, rgb_.g, rgb_.b);
        } else if (m_color_model == color::HSV) {
            hsv_.saturation = f;
            OnReceiveMouseUp_Green(0, 0, 0, 0);
            SetHSV(hsv_.hue, hsv_.saturation, hsv_.value);
        } else if (m_color_model == color::HLS) {
            hls_.lightness = f;
            OnReceiveMouseUp_Green(0, 0, 0, 0);
            SetHLS(hls_.hue, hls_.lightness, hls_.saturation);
        }
    }

    if (componentIndex == 2) {
        f = Clamp(f, 0.0f, 1.0f);

        if (m_color_model == color::RGB) {
            rgb_.b = f;
            SetRGB(rgb_.r, rgb_.g, rgb_.b);
        } else if (m_color_model == color::HSV) {
            hsv_.value = f;
            OnReceiveMouseUp_Blue(0, 0, 0, 0);
            SetHSV(hsv_.hue, hsv_.saturation, hsv_.value);
        } else if (m_color_model == color::HLS) {
            hls_.saturation = f;
            OnReceiveMouseUp_Blue(0, 0, 0, 0);
            SetHLS(hls_.hue, hls_.lightness, hls_.saturation);
        }
    }

    if (componentIndex == 3) {
        float f = 0;
        f       = CharToDouble(s.c_str());
        f       = Clamp(f, 0.0f, 1.0f);

        {
            alpha_ = f;
            SetAlpha(alpha_);
        }
    }
}

void RGBValuator::SetColorModel(color::Model cm)
{
    if (cm == color::RGB) {
        m_color_model = color::RGB;
        m_ColorModel->SetLabel("RGB");

        m_ComponentLabel0->SetBaseString("R");
        m_ComponentLabel1->SetBaseString("G");
        m_ComponentLabel2->SetBaseString("B");
        m_ComponentAlpha->SetBaseString("A");
    }

    if (cm == color::HSV) {
        m_color_model = color::HSV;
        m_ColorModel->SetLabel("HSV");

        m_ComponentLabel0->SetBaseString("H");
        m_ComponentLabel1->SetBaseString("S");
        m_ComponentLabel2->SetBaseString("V");
        m_ComponentAlpha->SetBaseString("A");
    }

    if (cm == color::HLS) {
        m_color_model = color::HLS;
        m_ColorModel->SetLabel("HLS");

        m_ComponentLabel0->SetBaseString("H");
        m_ComponentLabel1->SetBaseString("L");
        m_ComponentLabel2->SetBaseString("S");
        m_ComponentAlpha->SetBaseString("A");
    }

    if (cm == color::YUV) {
        m_color_model = color::YUV;
        m_ColorModel->SetLabel("YUV");

        m_ComponentLabel0->SetBaseString("Y");
        m_ComponentLabel1->SetBaseString("U");
        m_ComponentLabel2->SetBaseString("V");
        m_ComponentAlpha->SetBaseString("A");
    }
}

void RGBValuator::SetColorFormat(color::Format cf)
{
    if (cf == color::float) {
        m_color_format = color::float;
        m_ColorFormat->SetLabel("float");
        red_caption_->SetKeyEntryType(BaseKeyboardHandler::eAlphaNumeric);
        green_caption_->SetKeyEntryType(BaseKeyboardHandler::eAlphaNumeric);
        blue_caption_->SetKeyEntryType(BaseKeyboardHandler::eAlphaNumeric);

        red_caption_->SetPrefix("");
        green_caption_->SetPrefix("");
        blue_caption_->SetPrefix("");
        alpha_caption_->SetPrefix("");
    }

    if (cf == color::int) {
        m_color_format = color::int;
        m_ColorFormat->SetLabel("int");
        red_caption_->SetKeyEntryType(BaseKeyboardHandler::eIntegerNumber);
        green_caption_->SetKeyEntryType(BaseKeyboardHandler::eIntegerNumber);
        blue_caption_->SetKeyEntryType(BaseKeyboardHandler::eIntegerNumber);

        red_caption_->SetPrefix("");
        green_caption_->SetPrefix("");
        blue_caption_->SetPrefix("");
        alpha_caption_->SetPrefix("");
    }

    if (cf == color::HEX) {
        m_color_format = color::HEX;
        m_ColorFormat->SetLabel("hex");
        red_caption_->SetKeyEntryType(BaseKeyboardHandler::eHexadecimalNumber);
        green_caption_->SetKeyEntryType(BaseKeyboardHandler::eHexadecimalNumber);
        blue_caption_->SetKeyEntryType(BaseKeyboardHandler::eHexadecimalNumber);

        red_caption_->SetPrefix("0x");
        green_caption_->SetPrefix("0x");
        blue_caption_->SetPrefix("0x");
        alpha_caption_->SetPrefix("0x");
    }

    if (m_color_model == color::RGB) {
        SetRGBA(rgb_.r, rgb_.g, rgb_.b, alpha_);
    } else if (m_color_model == color::HLS) {
        SetHLS(hls_.hue, hls_.lightness, hls_.saturation);
        SetAlpha(alpha_);
    } else if (m_color_model == color::HSV) {
        SetHSV(hsv_.hue, hsv_.saturation, hsv_.value);
        SetAlpha(alpha_);
    }
}

void RGBValuator::PreLayoutManagement()
{
    View::PreLayoutManagement();
    if (view_layout_) {

        view_layout_->SetBaseHeight(1);
    }
}

RGB RGBValuator::GetColor() const { return RGB(rgb_, alpha_); }

void RGBValuator::EmitColorChangedSignal()
{ sigColorChanged.emit(rgb_.r, rgb_.g, rgb_.b, alpha_); }

bool RGBValuator::AcceptKeyNavFocus() { return false; }
}
