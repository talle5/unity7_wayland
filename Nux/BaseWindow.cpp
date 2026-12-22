#include "BaseWindow.h"
#include "../NuxCore/Math/Point.h"
#include "AbstractPaintLayer.h"
#include "Area.h"
#include "Events.h"
#include "GraphicsEngine.h"
#include "InputArea.h"
#include "Layout.h"
#include "NuxCore.h"
#include "PaintLayer.h"
#include "View.h"

namespace nux
{

BaseWindow::BaseWindow(const char *WindowName)
    : View(), _paint_layer(new ColorLayer(RGB(0xFF707070)))
{
    premultiply                      = true;
    _name                            = WindowName;
    _child_need_redraw               = true;
    m_TopBorder                      = 0;
    m_Border                         = 0;
    _size_match_layout               = false;
    _is_visible                      = false;
    _is_modal                        = false;
    m_layout                         = nullptr;
    m_configure_notify_callback      = nullptr;
    m_configure_notify_callback_data = nullptr;
    _entering_visible_state          = false;
    _entering_hidden_state           = false;
    _enter_focus_input_area          = nullptr;
    accept_key_nav_focus_            = false;

    SetAcceptKeyNavFocusOnMouseDown(false);
    Area::SetMinimumSize(1, 1);
    BaseWindow::SetGeometry(Geometry(100, 100, 320, 200));
}

BaseWindow::~BaseWindow() = default;

Area *BaseWindow::FindAreaUnderMouse(const Point2D<float> &mouse_position, NuxEventType event_type)
{
    bool mouse_inside = TestMousePointerInclusionFilterMouseWheel(mouse_position, event_type);

    if (mouse_inside == false)
        return nullptr;

    if (m_layout) {
        nuxAssert(m_layout->IsLayout());
        Area *found_area = m_layout->FindAreaUnderMouse(mouse_position, event_type);
        if (found_area)
            return found_area;
    }

    if ((event_type == NUX_MOUSE_WHEEL) && (!AcceptMouseWheelEvent()))
        return nullptr;
    return this;
}

void BaseWindow::Draw(GraphicsEngine &graphics_engine, bool force_draw)
{
    Geometry base = GetGeometry();
    if (_paint_layer) {
        _paint_layer->SetGeometry(Geometry(0, 0, base.width, base.height));
        _paint_layer->Renderlayer(graphics_engine);
    }
}

void BaseWindow::DrawContent(GraphicsEngine &graphics_engine, bool force_draw)
{
    if (m_layout) {
        // Apenas dizemos aos elementos dentro da janela para se desenharem
        m_layout->ProcessDraw(graphics_engine, force_draw);
    }
}

void BaseWindow::SetConfigureNotifyCallback(ConfigureNotifyCallback Callback, void *Data)
{
    m_configure_notify_callback      = Callback;
    m_configure_notify_callback_data = Data;
}

Layout *BaseWindow::GetLayout() { return m_layout; }

bool BaseWindow::SetLayout(Layout *layout)
{
    if (View::SetLayout(layout) == false)
        return false;

    m_layout     = layout;
    Geometry geo = GetGeometry();
    Geometry layout_geo
        = Geometry(geo.x + m_Border, geo.y + m_TopBorder, geo.GetWidth() - 2 * m_Border,
                   geo.GetHeight() - m_Border - m_TopBorder);
    m_layout->SetGeometry(layout_geo);

    ComputeContentSize();

    return true;
}

void BaseWindow::PreLayoutManagement()
{
    Geometry geo = GetGeometry();
    if (m_configure_notify_callback) {
        (*m_configure_notify_callback)(geo.width, geo.height, geo,
                                       m_configure_notify_callback_data);
    }
}

void BaseWindow::NotifyConfigurationChange(int width, int height)
{
    Geometry geo = GetGeometry();
    if (m_configure_notify_callback) {
        (*m_configure_notify_callback)(width, height, geo, m_configure_notify_callback_data);
    }
}

long BaseWindow::PostLayoutManagement(long)
{
    if (IsSizeMatchContent() && m_layout) {
        Geometry layout_geometry = m_layout->GetGeometry();

        Geometry WindowGeometry
            = Geometry(GetGeometry().x, GetGeometry().y, layout_geometry.GetWidth() + 2 * m_Border,
                       layout_geometry.GetHeight() + m_Border + m_TopBorder);

        Area::SetGeometry(WindowGeometry);
    }

    return (eCompliantHeight | eCompliantWidth);
}

void BaseWindow::ComputeContentPosition(float, float) {}

void BaseWindow::EnableInputWindow(bool b, const char *title, bool take_focus,
                                   bool override_redirect)
{
}

bool BaseWindow::InputWindowEnabled() { return false; }

void BaseWindow::InputWindowEnableStruts(bool enable) {}

bool BaseWindow::InputWindowStrutsEnabled() { return false; }

void BaseWindow::InputWindowEnableOverlayStruts(bool enable) {}

bool BaseWindow::InputWindowOverlayStrutsEnabled() { return false; }

void BaseWindow::SetInputFocus() {}

unsigned int BaseWindow::GetInputWindowId() { return 0; }

void BaseWindow::SetGeometry(const Geometry &geo)
{
    Area::SetGeometry(geo);
    if (m_layout) {
        m_layout->SetGeometry(Geometry(0, 0, geo.width, geo.height));
    }
}

void BaseWindow::LayoutWindowElements() {}

void BaseWindow::SetBorder(int border)
{
    if (m_Border != border) {
        m_Border = border;
    }
}

void BaseWindow::SetTopBorder(int border)
{
    if (m_TopBorder != border) {
        m_TopBorder = border;
    }
}

int BaseWindow::GetBorder() const { return m_Border; }

int BaseWindow::GetTopBorder() const { return m_TopBorder; }

void BaseWindow::ShowWindow(bool b, bool modal)
{
    _is_visible = b;
    if (m_layout) {
        m_layout->SetGeometry(GetGeometry());
    }
    // GTK4 tratará da visibilidade real da janela.
}

void BaseWindow::StopModal()
{
    _is_modal = false;
    // O motor unificado não precisa de gerir modais manualmente.
}

bool BaseWindow::IsVisible() const { return _is_visible; }

bool BaseWindow::IsModal() const { return _is_modal; }

void BaseWindow::SetBackgroundLayer(AbstractPaintLayer *layer)
{
    if ((layer) == nullptr)
        return;
    _paint_layer.reset(layer->Clone());
}

void BaseWindow::SetBackgroundColor(const RGB &color)
{ _paint_layer.reset(new ColorLayer(color)); }

bool BaseWindow::ChildNeedsRedraw() { return _child_need_redraw; }

void *BaseWindow::GetBackupTextureData(int &width, int &height, int &format) { return nullptr; }

void BaseWindow::SetEnterFocusInputArea(InputArea *input_area)
{
    // Código antigo estava cortado. Agora apenas guardamos o ponteiro.
    _enter_focus_input_area = input_area;
}

void BaseWindow::SetOpacity(float opacity)
{
    if (_opacity == opacity)
        return;

    _opacity = opacity;

    _opacity = CLAMP(_opacity, 0.0f, 1.0f);
}

float BaseWindow::GetOpacity() { return _opacity; }

void BaseWindow::SetAcceptKeyNavFocus(bool accept) { accept_key_nav_focus_ = accept; }

bool BaseWindow::AcceptKeyNavFocus() { return accept_key_nav_focus_; }

void BaseWindow::PresentInEmbeddedModeOnThisFrame(bool force)
{
    // No GTK4 não precisamos de adicionar a "listas de apresentação".
    // Apenas dizemos que a janela precisa de ser redesenhada.
    if (!IsVisible())
        return;

    _present_in_embedded_mode = true;

    // Futuramente poderemos chamar gtk_widget_queue_draw() aqui
}

void BaseWindow::MarkPresentedInEmbeddedMode()
{
    _present_in_embedded_mode                 = false;
    _last_presented_geometry_in_embedded_mode = GetAbsoluteGeometry();
}

nux::Geometry const &BaseWindow::LastPresentedGeometryInEmbeddedMode() const
{ return _last_presented_geometry_in_embedded_mode; }

bool BaseWindow::AllowPresentationInEmbeddedMode() const { return _present_in_embedded_mode; }

void BaseWindow::PrepareParentRedirectedView() {}

}
