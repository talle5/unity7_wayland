#ifndef GROUPBOX_H
#define GROUPBOX_H

#include "View.h"
#include "BasicView.h"

namespace nux
{

class Layout;

class GroupBox : public View
{
    public:
    GroupBox(const char *Caption = "");
    ~GroupBox();

    virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw);
    virtual void DrawContent(GraphicsEngine &graphics_engine, bool force_draw);

    virtual bool SetLayout(Layout *layout);
    void SetCaption(const char *Caption);

    protected:
    virtual bool AcceptKeyNavFocus();

    private:
    virtual void PreLayoutManagement();
    virtual long PostLayoutManagement(long LayoutResult);
    virtual void ComputeContentPosition(float offsetX, float offsetY);

    BasicView m_CaptionArea;
    Layout *m_layout{nullptr};
};
}

#endif
