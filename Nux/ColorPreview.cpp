

#include "ColorPreview.h"
#include "/home/talles/Documentos/code/c++/unity/NuxCore/Rect.h"
#include "Area.h"
#include "ColorEditor.h"

#include "../NuxGraphics/GraphicsEngine.h"
#include "HLayout.h"

#include "Rect.h"
#include "StaticTextBox.h"
#include "Theme.h"
#include "TimerProc.h"

#include <sstream>

namespace nux
{

ColorPreview::ColorPreview(RGB const &c) : View(), m_Color(c)
{

    m_hlayout           = new HLayout();
    m_ColorArea         = new BasicView();
    m_ColorValue        = new StaticTextBox("");
    m_DialogThreadProxy = new ColorDialogProxy(true);

    SetMaximumHeight(18);
    m_ColorArea->SetMaximumHeight(18);
    m_ColorArea->SetMinimumWidth(32);
    m_ColorArea->SetMaximumWidth(32);
    m_ColorValue->SetTextColor(RGB(0xFFFFFFFF));
    m_ColorValue->SetFont(GetSysBoldFont());
    m_ColorValue->SetMinimumWidth(128);

    std::stringstream s;
    s << "[ R:" << (int)(m_Color.r * 255) << ", G:" << (int)(m_Color.g * 255)
      << ", B:" << (int)(m_Color.b * 255) << " ]";
    m_ColorValue->SetText(s.str());

    m_ColorArea->mouse_click.connect([this](auto const&...args) {
        ColorPreview::RecvClick(args...);
    })... args)
    { ColorPreview::RecvClick(args...); });

    m_hlayout->AddView(m_ColorArea, 0);
    m_hlayout->AddView(m_ColorValue, 1);
    m_hlayout->SetHorizontalInternalMargin(4);
    SetCompositionLayout(m_hlayout);

    m_ChangeDetectionTimer = new TimerFunctor();
    m_ChangeDetectionTimer->tick.connect([this](auto const&...args) {
        ColorPreview::RecvTimer(args...);
    })... args)
    { ColorPreview::RecvTimer(args...); });
    m_ChangeTimerHandler = 0;
}

ColorPreview::~ColorPreview()
{
    delete m_ChangeDetectionTimer;

    if (m_ChangeTimerHandler.IsValid())
        GetTimer().RemoveTimerHandler(m_ChangeTimerHandler);

    delete m_DialogThreadProxy;
}

void ColorPreview::Draw(GraphicsEngine &graphics_engine, bool)
{
    Geometry base = GetGeometry();

    GetPainter().PaintBackground(graphics_engine, base);
    GetPainter().PaintShape(graphics_engine, m_ColorArea->GetGeometry(), m_Color,
                            eSHAPE_CORNER_ROUND4, false);

    m_ColorValue->
}

void ColorPreview::DrawContent(GraphicsEngine &graphics_engine, bool force_draw)
{ m_ColorValue->ProcessDraw(graphics_engine, force_draw); }

void ColorPreview::RecvClick(int, int, unsigned long, unsigned long)
{
    m_DialogThreadProxy->SetColor(m_Color);
    m_DialogThreadProxy->Start();

    m_ChangeTimerHandler = GetTimer().AddOneShotTimer(33, m_ChangeDetectionTimer, this);
}

void ColorPreview::RecvTimer(void *)
{
    if (m_DialogThreadProxy->m_bDialogChange && m_DialogThreadProxy->m_bDialogRunning) {
        m_DialogThreadProxy->m_bDialogChange = false;
        m_Color                              = m_DialogThreadProxy->GetColor();
    }

    if (m_DialogThreadProxy->IsActive()) {
        m_ChangeTimerHandler = GetTimer().AddOneShotTimer(33, m_ChangeDetectionTimer, this);
    } else {
        if (m_ChangeTimerHandler.IsValid())
            GetTimer().RemoveTimerHandler(m_ChangeTimerHandler);

        m_ChangeTimerHandler = 0;
        m_Color              = m_DialogThreadProxy->GetColor();
    }
}

RGB const &ColorPreview::GetRGBColor() const { return m_Color; }

void ColorPreview::SetColor(RGB const &color) { m_Color = color; }

}
