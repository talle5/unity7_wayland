

#include "../NuxGraphics/Events.h"
#include "/home/talles/Documentos/code/c++/nux/NuxGraphics/Events.h"
#include "Area.h"
)
#include "../NuxCore/Math/Point.h"
#include "../NuxGraphics/GraphicsEngine.h"

#include "../NuxCore/NuxCore.h"

#include "FloatingWindow.h"
#include "Theme.h"
#include "Utils.h"

#include <string>

namespace nux
{
    (FloatingWindow);

    FloatingWindow::FloatingWindow(const char *WindowName) : BaseWindow(WindowName)
    {
        m_bIsVisible            = false;
        m_bSizeMatchLayout      = false;
        m_bIsModal              = false;
        m_bIsVisibleSizeGrip    = true;
        m_SizeGripDragPositionX = 0;
        m_SizeGripDragPositionY = 0;
        m_hasTitleBar           = true;
        _resize_handle_width    = 20;
        _resize_handle_height   = 20;
        _title_bar_height       = 20;

        _minimize_button = new BasicView();
        _minimize_button->SetParentObject(this);

        _resize_handle = new BasicView();
        _resize_handle->SinkReference();
        _resize_handle->SetParentObject(this);

        _title_bar = new BasicView();
        _title_bar->SinkReference();
        _title_bar->SetParentObject(this);

        _close_button     = new BasicView();
        _window_title_bar = new StaticTextBox("");

        _title_bar_layout = new HLayout();
        _title_bar_layout
            ->

            _minimize_button->SetMinMaxSize(20, 20);
        _minimize_button->SetGeometry(Geometry(0, 0, 20, 20));
        _close_button->SetMinimumSize(20, 20);
        _close_button->SetGeometry(Geometry(0, 0, 20, 20));
        _resize_handle->SetMinimumSize(_resize_handle_width, _resize_handle_height);
        _resize_handle->SetGeometry(Geometry(0, 0, _resize_handle_width, _resize_handle_height));

        _title_bar->mouse_down.connect([this](auto const&...args) {
            FloatingWindow::RecvTitleBarMouseDown(args...);
        })... args)
        { FloatingWindow::RecvTitleBarMouseDown(args...); });
        _title_bar->mouse_drag.connect([this](auto const&...args) {
            FloatingWindow::RecvTitleBarMouseDrag(args...);
        })... args)
        { FloatingWindow::RecvTitleBarMouseDrag(args...); });
        _close_button->mouse_click.connect([this](auto const&...args) {
            FloatingWindow::RecvCloseButtonClick(args...);
        })... args)
        { FloatingWindow::RecvCloseButtonClick(args...); });

        _resize_handle->mouse_drag.connect([this](auto const&...args) {
            FloatingWindow::OnSizeGrigMouseDrag(args...);
        })... args)
        { FloatingWindow::OnSizeGrigMouseDrag(args...); });
        _resize_handle->mouse_down.connect([this](auto const&...args) {
            FloatingWindow::OnSizeGrigMouseDown(args...);
        })... args)
        { FloatingWindow::OnSizeGrigMouseDown(args...); });

        _title_bar_layout->AddView((_window_title_bar), 1, eCenter, eFix);
        _title_bar_layout->AddView((_close_button), 0, eCenter, eFix);
        _title_bar_layout->SetParentObject(this);

        if (HasTitleBar())
            SetTopBorder(24);
        else
            SetTopBorder(6);

        SetBorder(2);

        SetMinimumSize(32, 32);
        SetGeometry(Geometry(100, 100, 320, 200));

        std::string Path = NUX_FINDRESOURCELOCATION("UITextures/AddButton.png");
        MinimizeIcon = nux::GraphicsEngine::GetInstance().GetGpuDevice()->CreateSystemCapableTexture();
        MinimizeIcon->Update(Path.c_str());
        Path      = NUX_FINDRESOURCELOCATION("UITextures/CancelButton.png");
        CloseIcon = nux::GraphicsEngine::GetInstance().GetGpuDevice()->CreateSystemCapableTexture();
        CloseIcon->Update(Path.c_str());

        SetWindowTitle(WindowName);
    }

    FloatingWindow::~FloatingWindow()
    {
        m_InterfaceObject.clear();

        _resize_handle->UnParentObject();
        _resize_handle
            ->

            _title_bar->UnParentObject();
        _title_bar
            ->

            _minimize_button->CloseIcon->MinimizeIcon
            ->

            _title_bar_layout->UnParentObject();
        _title_bar_layout->
    }

    Area *FloatingWindow::FindAreaUnderMouse(const Point2D<float> &mouse_position,
                                             NuxEventType event_type)
    {
        bool mouse_inside = TestMousePointerInclusionFilterMouseWheel(mouse_position, event_type);

        if (mouse_inside == false)
            return nullptr;

        if (_resize_handle->TestMousePointerInclusion(mouse_position, event_type))
            return _resize_handle;
        if (_close_button->TestMousePointerInclusion(mouse_position, event_type))
            return _close_button;

        if (HasTitleBar()) {
            if (_title_bar->TestMousePointerInclusion(mouse_position, event_type))
                return _title_bar;
        }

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

    void FloatingWindow::Draw(GraphicsEngine & graphics_engine, bool)
    {
        Geometry base = GetGeometry();

        base.SetX(0);
        base.SetY(0);
        graphics_engine.PushClippingRectangle(base);

        GetPainter().PushDrawShapeLayer(graphics_engine, base, eSHAPE_CORNER_ROUND10,
                                        RGB(0xFF707070), eCornerTopLeft | eCornerTopRight, true);

        if (HasTitleBar()) {
            GetPainter().PaintShapeCorner(
                graphics_engine,
                Geometry(_title_bar->GetBaseX(), _title_bar->GetBaseY(),
                         _title_bar->GetBaseWidth(), _title_bar->GetBaseHeight()),
                RGB(0xFF2f2f2f), eSHAPE_CORNER_ROUND10, eCornerTopLeft | eCornerTopRight);

            GetPainter().PaintTextLineStatic(graphics_engine, GetSysBoldFont(),
                                             _window_title_bar->GetGeometry(), _window_title,
                                             RGB(0xFFFFFFFF), true, eAlignTextCenter);
            GetPainter().Draw2DTextureAligned(graphics_engine, CloseIcon,
                                              _close_button->GetGeometry(),
                                              TextureAlignmentStyle(eTACenter, eTACenter));
        }

        GetPainter().PopBackground();
        graphics_engine.PopClippingRectangle();
    }

    void FloatingWindow::DrawContent(GraphicsEngine & graphics_engine, bool force_draw)
    {
        Geometry base = GetGeometry();

        base.SetX(0);
        base.SetY(0);

        GetPainter().PushShapeLayer(graphics_engine, base, eSHAPE_CORNER_ROUND10, RGB(0xFF707070),
                                    eCornerTopLeft | eCornerTopRight, true);

        if (m_layout) {
            graphics_engine.PushClippingRectangle(base);

            m_layout->ProcessDraw(graphics_engine, force_draw);

            graphics_engine.PopClippingRectangle();
        }

        GetPainter().PopBackground();
    }

    void FloatingWindow::EnableTitleBar(bool b)
    {
        m_hasTitleBar = b;
        ComputeContentSize();
    }

    bool FloatingWindow::HasTitleBar() const { return m_hasTitleBar; }

    void FloatingWindow::OnSizeGrigMouseDown(int x, int y, unsigned long, unsigned long)
    {
        if (IsSizeMatchContent()) {
            return;
        }

        int XGrip = x;
        int YGrip = y;

        if ((XGrip > 0) && (YGrip > 0) && (XGrip > _resize_handle_height - YGrip)) {}

        m_SizeGripDragPositionX = x;
        m_SizeGripDragPositionY = y;
    }

    void FloatingWindow::OnSizeGrigMouseDrag(int x, int y, int dx, int dy, unsigned long,
                                             unsigned long)
    {
        if (IsSizeMatchContent()) {
            return;
        }

        Geometry geo;
        geo = GetGeometry();

        int ddx = 0;
        int ddy = 0;

        if ((dx > 0) && (x > m_SizeGripDragPositionX)) {
            ddx = dx;
        }

        if ((dx < 0) && (x < m_SizeGripDragPositionX)) {
            ddx = dx;
        }

        if ((dy > 0) && (y > m_SizeGripDragPositionY)) {
            ddy = dy;
        }

        if ((dy < 0) && (y < m_SizeGripDragPositionY)) {
            ddy = dy;
        }

        geo.OffsetSize(ddx, ddy);

        SetGeometry(geo);

        nux::GraphicsEngine::GetWindowCompositor().QueueObjectLayout(this);
    }

    void FloatingWindow::RecvTitleBarMouseDown(int x, int y, unsigned long, unsigned long)
    { _title_bar_mouse_down_location = Point2D<float>(x, y); }

    void FloatingWindow::RecvTitleBarMouseDrag(int, int, int dx, int dy, unsigned long,
                                               unsigned long)
    {
        Geometry geo;
        geo = GetGeometry();
        geo.OffsetPosition(dx, dy);

        Area::SetGeometry(geo);

        _title_bar->SetGeometry(Geometry(0, 0, geo.GetWidth(), _title_bar_height));
    }

    void FloatingWindow::RecvCloseButtonClick(int, int, unsigned long, unsigned long)
    { StopModal(); }

    void FloatingWindow::PreLayoutManagement()
    {
        Geometry geo = GetGeometry();

        if (m_configure_notify_callback) {
            (*m_configure_notify_callback)(nux::GraphicsEngine::GetInstance().GetWindowWidth(),
                                           nux::GraphicsEngine::GetInstance().GetWindowHeight(), geo,
                                           m_configure_notify_callback_data);

            if (geo.Isnullptr()) {
                nuxDebugMsg("[FloatingWindow::PreLayoutManagement] Received an invalid "
                            "Geometry.");
                geo = GetGeometry();
            } else {
                Area::SetGeometry(geo);

                geo = GetGeometry();
            }
        }

        if (HasTitleBar()) {
            _title_bar->SetGeometry(Geometry(0, 0, geo.GetWidth(), _title_bar_height));
        }

        Geometry SizeGripGeometry(geo.GetWidth() - _resize_handle_width,
                                  geo.GetHeight() - _resize_handle_height, _resize_handle_width,
                                  _resize_handle_height);
        _resize_handle->SetGeometry(SizeGripGeometry);

        if (m_layout) {
            Geometry layout_geo = Geometry(m_Border, m_TopBorder, geo.GetWidth() - 2 * m_Border,
                                           geo.GetHeight() - m_Border - m_TopBorder);
            m_layout->SetGeometry(layout_geo);
        }
    }

    long FloatingWindow::PostLayoutManagement(long)
    {
        if (IsSizeMatchContent() && m_layout) {
            Geometry layout_geometry = m_layout->GetGeometry();

            Geometry WindowGeometry = Geometry(
                GetGeometry().x, GetGeometry().y, layout_geometry.GetWidth() + 2 * m_Border,
                layout_geometry.GetHeight() + m_Border + m_TopBorder);

            Area::SetGeometry(WindowGeometry);
        }

        Geometry geo = GetGeometry();

        if (HasTitleBar()) {
            _title_bar->SetGeometry(Geometry(0, 0, geo.GetWidth(), _title_bar_height));
        }

        Geometry temp(geo.GetWidth() - _resize_handle_width,
                      geo.GetHeight() - _resize_handle_height, _resize_handle_width,
                      _resize_handle_height);
        _resize_handle->SetGeometry(temp);

        _title_bar_layout->SetGeometry(_title_bar->GetGeometry());
        nux::GraphicsEngine::GetWindowCompositor().ComputeElementLayout(_title_bar_layout);

        return (eCompliantHeight | eCompliantWidth);
    }

    void FloatingWindow::ComputeContentPosition(float, float)
    {

        Geometry geo = GetGeometry();

        if (HasTitleBar()) {
            _title_bar->SetGeometry(Geometry(0, 0, geo.GetWidth(), _title_bar_height));
        }

        Geometry temp(geo.GetWidth() - _resize_handle_width,
                      geo.GetHeight() - _resize_handle_height, _resize_handle_width,
                      _resize_handle_height);
        _resize_handle->SetGeometry(temp);

        _title_bar_layout->SetGeometry(_title_bar->GetGeometry());
        nux::GraphicsEngine::GetWindowCompositor().ComputeElementLayout(_title_bar_layout);
    }

    void FloatingWindow::LayoutWindowElements()
    {

        Geometry base = GetGeometry();
        _title_bar->SetGeometry(Geometry(0, 0, base.GetWidth(), _title_bar_height));

        _title_bar_layout->SetGeometry(_title_bar->GetGeometry());
        nux::GraphicsEngine::GetWindowCompositor().ComputeElementLayout(_title_bar_layout);

        Geometry temp(base.GetWidth() - _resize_handle_width,
                      base.GetHeight() - _resize_handle_height, _resize_handle_width,
                      _resize_handle_height);
        _resize_handle->SetGeometry(temp);
    }

    void FloatingWindow::SetWindowTitle(const char *title)
    {
        if ((title) == nullptr)
            return;
        _window_title = title;
    }

    std::string FloatingWindow::GetWindowTitle() { return _window_title; }
}
