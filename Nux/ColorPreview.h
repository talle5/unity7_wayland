

#ifndef COLORPREVIEW_H
#define COLORPREVIEW_H

#include "NuxCore/color/Color.h"
#include "NuxGraphics/GLDeviceObjects.h"
#include "TimerProc.h"

namespace nux
{

class HLayout;
class StaticTextBox;
class ColorEditor;
class TimerHandle;
class ColorDialogProxy;

class ColorPreview : public View
{
    public:
    ColorPreview(RGB const &c = nux::color::Transparent, );
    ~ColorPreview();
    virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw);
    virtual void DrawContent(GraphicsEngine &graphics_engine, bool force_draw);

    nux::SimpleSignal<void(ColorEditor *)> sigColorChanged;

    void SetColor(RGB const &rgb);
    [[nodiscard]] RGB const &GetRGBColor() const;

    private:
    void RecvTimer(void *v);
    void RecvClick(int x, int y, unsigned long button_flags, unsigned long key_flags);

    TimerFunctor *m_ChangeDetectionTimer;
    TimerHandle m_ChangeTimerHandler;

    RGB m_Color;
    HLayout *m_hlayout;
    InputArea *m_ColorArea;
    StaticTextBox *m_ColorValue;
    ColorDialogProxy *m_DialogThreadProxy;
};

}

#endif
