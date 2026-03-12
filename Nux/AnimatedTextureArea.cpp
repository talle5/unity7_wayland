

#include "AnimatedTextureArea.h"
#include "TimerProc.h"
#include <GL/gl.h>
#include <epoxy/gl_generated.h>

namespace nux
{

AnimatedTextureArea::AnimatedTextureArea() : View(), m_UserTexture(0)
{
    SetMinMaxSize(32, 32);

    mouse_down.connect([this](auto const([this](auto const&... args) { AnimatedTextureArea::RecvMouseDown(args...); })... args) { AnimatedTextureArea::RecvMouseDown(args...); });
    mouse_drag.connect([this](auto const([this](auto const&... args) { AnimatedTextureArea::RecvMouseDrag(args...); })... args) { AnimatedTextureArea::RecvMouseDrag(args...); });

    m_TimerFunctor = new TimerFunctor();
    m_TimerFunctor->tick.connect([this](auto const([this](auto const&... args) { AnimatedTextureArea::TimerNextFrame(args...); })... args) { AnimatedTextureArea::TimerNextFrame(args...); });
}

AnimatedTextureArea::~AnimatedTextureArea()
{
    GetTimer().RemoveTimerHandler(m_TimerHandler);
    m_TimerHandler = 0;
    delete m_TimerFunctor;
    m_TimerFunctor = nullptr;
}

void AnimatedTextureArea::Draw(GraphicsEngine &graphics_engine, bool )
{
    if (m_UserTexture) {
        GetPainter().PaintBackground(graphics_engine, GetGeometry());
        graphics_engine.GetRenderStates().SetBlend(true, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        nux::Geometry base = GetGeometry();
        nux::TexCoordXForm texxform;
        graphics_engine.QRP_1Tex(base.x, base.y, base.width, base.height,
                                 m_UserTexture->GetDeviceTexture(), texxform, nux::color::White);

        graphics_engine.GetRenderStates().SetBlend(false);
    }
}
void AnimatedTextureArea::DrawContent(GraphicsEngine & ,
                                      bool )
{
}

void AnimatedTextureArea::SetTexture(TextureFrameAnimation *t)
{
    m_UserTexture = t;

    if (m_UserTexture) {
        std::shared_ptr<CachedTextureFrameAnimation> Texture
            = nux::GraphicsEngine::GetPtr().GetGraphicsEngine()->CacheResource(m_UserTexture);
        std::shared_ptr<IOpenGLAnimatedTexture> AnimatedTexture
            = Texture->m_Texture;
        std::shared_ptr<IOpenGLBaseTexture> Texture2D
            = Texture->m_Texture;

        AnimatedTexture->SetFiltering(GL_LINEAR, GL_LINEAR);
        AnimatedTexture->SetWrap(GL_CLAMP, GL_CLAMP, GL_CLAMP);
    }
}

void AnimatedTextureArea::RecvMouseDown(int x, int y, long ,
                                        long )
{ sigMouseDown.emit(x, y); }

void AnimatedTextureArea::RecvMouseDrag(int x, int y, int , int ,
                                        unsigned long ,
                                        unsigned long )
{ sigMouseDrag.emit(x, y); }

void AnimatedTextureArea::StartAnimation()
{
    if (m_TimerHandler.IsValid()) {
        GetTimer().RemoveTimerHandler(m_TimerHandler);
        m_TimerHandler = 0;
    }

    m_TimerHandler = GetTimer().AddOneShotTimer(41, m_TimerFunctor, 0);
}

void AnimatedTextureArea::StopAnimation()
{
    if (m_TimerHandler.IsValid()) {
        GetTimer().RemoveTimerHandler(m_TimerHandler);
        m_TimerHandler = 0;
    }
}

void AnimatedTextureArea::TimerNextFrame(void * )
{
    if (m_UserTexture) {
        std::shared_ptr<CachedTextureFrameAnimation> Texture
            = nux::GraphicsEngine::GetPtr().GetGraphicsEngine()->CacheResource(m_UserTexture);
        std::shared_ptr<IOpenGLAnimatedTexture> AnimatedTexture
            = Texture->m_Texture;
        std::shared_ptr<IOpenGLBaseTexture> Texture2D
            = Texture->m_Texture;

        AnimatedTexture->PresentNextFrame();
        m_TimerHandler = GetTimer().AddOneShotTimer(41, m_TimerFunctor, 0);
    }
}

}
