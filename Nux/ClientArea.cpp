

#include "ClientArea.h"
#include "../NuxCore/Rect.h"
#include "../NuxGraphics/Events.h"
#include "Area.h"
#include "IOpenGLFrameBufferObject.h"
#include "View.h"
#include "WidgetMetrics.h"
#include <epoxy/gl_generated.h>

namespace nux
{

ClientArea::ClientArea() : View()
{
    m_IsClientAreaEnabled = false;
    m_FrameBufferObject   = std::make_shared<IOpenGLFrameBufferObject>();
    SetMinimumSize(DEFAULT_WIDGET_WIDTH, 4 * PRACTICAL_WIDGET_HEIGHT);

    mouse_down.connect([this](auto const([this](auto const &...args) {
        ClientArea::RecvMouseDown(args...);
    })... args) { ClientArea::RecvMouseDown(args...); });
    mouse_up.connect([this](auto const([this](auto const &...args) {
        ClientArea::RecvMouseUp(args...);
    })... args) { ClientArea::RecvMouseUp(args...); });
    mouse_drag.connect([this](auto const([this](auto const &...args) {
        ClientArea::RecvMouseDrag(args...);
    })... args) { ClientArea::RecvMouseDrag(args...); });
    mouse_move.connect([this](auto const([this](auto const &...args) {
        ClientArea::RecvMouseMove(args...);
    })... args) { ClientArea::RecvMouseMove(args...); });
    key_down.connect([this](auto const([this](auto const &...args) {
        ClientArea::RecvKeyEvent(args...);
    })... args) { ClientArea::RecvKeyEvent(args...); });
}

ClientArea::~ClientArea() {}

void ClientArea::BeginDraw(GraphicsEngine &graphics_engine, bool force_draw)
{

    unsigned int current_alpha_blend;
    unsigned int current_src_blend_factor;
    unsigned int current_dest_blend_factor;
    graphics_engine.GetRenderStates().GetBlend(current_alpha_blend, current_src_blend_factor,
                                               current_dest_blend_factor);

    std::shared_ptr<IOpenGLFrameBufferObject> prev_fbo_ = m_FrameBufferObject;
    Geometry prev_viewport_                             = graphics_engine.GetViewportRect();

    if ((*nux::GetGraphicsDisplay()).HasFrameBufferSupport()) {
        int width  = GetWidth();
        int height = GetHeight();

        m_ctx.x      = GetX();
        m_ctx.y      = GetY();
        m_ctx.width  = width;
        m_ctx.height = height;

        Rect A = graphics_engine.GetClippingRegion();
        Rect B = Rect(m_ctx.x, m_ctx.y, m_ctx.width, m_ctx.height);
        Rect C = A.Intersect(B);

        m_ctx.x_clipregion      = C.x;
        m_ctx.y_clipregion      = C.y;
        m_ctx.width_clipregion  = C.GetWidth();
        m_ctx.height_clipregion = C.GetHeight();

        if (m_FrameBufferObject.get() == nullptr) {

            m_FrameBufferObject
                = nux::GraphicsEngine::GetInstance().GetGpuDevice()->CreateFrameBufferObject();
        }

        if (!m_MainColorRT.IsValid() || (m_MainColorRT->GetWidth() != width)
            || (m_MainColorRT->GetHeight() != height)) {

            m_MainColorRT
                = nux::GraphicsEngine::GetInstance()
                      .GetGpuDevice()
                      ->CreateSystemCapableDeviceTexture(width, height, 1, BITFMT_R8G8B8A8);
            m_MainDepthRT = nux::GraphicsEngine::GetInstance()
                                .GetGpuDevice()
                                ->CreateSystemCapableDeviceTexture(width, height, 1, BITFMT_D24S8);
        }

        m_FrameBufferObject->FormatFrameBufferObject(width, height, BITFMT_R8G8B8A8);
        m_FrameBufferObject->EmptyClippingRegion();
        m_FrameBufferObject->SetTextureAttachment(0, m_MainColorRT, 0);
        m_FrameBufferObject->SetDepthTextureAttachment(m_MainDepthRT, 0);
        m_FrameBufferObject->Activate();

        graphics_engine.SetViewport(0, 0, width, height);

        ClientDraw(graphics_engine, m_ctx, force_draw);
    }

    if (prev_fbo_.IsValid()) {

        prev_fbo_->Activate();

        prev_fbo_->ApplyClippingRegion();
    }

    graphics_engine.ApplyModelViewMatrix();
    graphics_engine.SetOrthographicProjectionMatrix(prev_viewport_.width, prev_viewport_.height);
    graphics_engine.SetViewport(prev_viewport_.x, prev_viewport_.y, prev_viewport_.width,
                                prev_viewport_.height);

    {
        unsigned int w, h;
        w     = m_MainColorRT->GetWidth();
        h     = m_MainColorRT->GetHeight();
        int x = m_ctx.x;
        int y = m_ctx.y;

        TexCoordXForm texxform0;
        texxform0.uwrap = TEXWRAP_CLAMP;
        texxform0.vwrap = TEXWRAP_CLAMP;
        texxform0.FlipVCoord(true);
        nux::GraphicsEngine::GetInstance().QRP_1Tex(x, y, w, h, m_MainColorRT, texxform0,
                                                    RGB(color::White));
    }

    graphics_engine.GetRenderStates().SetBlend(current_alpha_blend, current_src_blend_factor,
                                               current_dest_blend_factor);
}

void ClientArea::DrawContent(GraphicsEngine &graphics_engine, bool force_draw)
{ BeginDraw(graphics_engine, force_draw); }

void ClientArea::ClientDraw()
{
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT);
}

void ClientArea::SetClientViewport(GraphicsEngine &graphics_engine)
{
    if ((*nux::GetGraphicsDisplay()).HasFrameBufferSupport()) {
        graphics_engine.SetViewport(0, 0, m_FrameBufferObject->GetWidth(),
                                    m_FrameBufferObject->GetHeight());
        m_FrameBufferObject->EmptyClippingRegion();
    } else {
        int window_height = graphics_engine.GetViewportHeight();

        graphics_engine.SetViewport(m_ctx.x, window_height - m_ctx.y - m_ctx.height, m_ctx.width,
                                    m_ctx.height);

        graphics_engine.SetOpenGLClippingRectangle(
            m_ctx.x_clipregion, window_height - m_ctx.y_clipregion - m_ctx.height_clipregion,
            m_ctx.width_clipregion, m_ctx.height_clipregion);
    }
}

void ClientArea::Setup2DMode(GraphicsEngine &graphics_engine)
{

    graphics_engine.SetViewport(0, 0, GetBaseWidth(), GetBaseHeight());
    graphics_engine.Push2DWindow(GetBaseWidth(), GetBaseHeight());
}

bool ClientArea::AcceptKeyNavFocus() { return false; }
}
