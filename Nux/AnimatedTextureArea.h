

#ifndef ANIMATEDUREAREA_H
#define ANIMATEDUREAREA_H

#include "NuxGraphics/GraphicsEngine.h"
#include "TimerProc.h"

namespace nux
{

class AnimatedTextureArea : public View
{
    public:
    AnimatedTextureArea();
    ~AnimatedTextureArea();
    virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw);
    virtual void DrawContent(GraphicsEngine &graphics_engine, bool force_draw);

    void SetTexture(TextureFrameAnimation *Texture);
    void RecvMouseDown(int x, int y, long button_flags, long key_flags);
    void RecvMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                       unsigned long key_flags);

    nux::SimpleSignal<void(int(int))> sigMouseDown;
    nux::SimpleSignal<void(int(int))> sigMouseDrag;

    void StartAnimation();
    void StopAnimation();

    private:
    void TimerNextFrame(void *v);
    TimerFunctor *m_TimerFunctor;
    TimerHandle m_TimerHandler;

    TextureFrameAnimation *m_UserTexture;
};

}
#endif
