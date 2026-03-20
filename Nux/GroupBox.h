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
    ~GroupBox() override;

    virtual void Draw(Renderer2D& render, bool force_draw);
    virtual void DrawContent(GraphicsEngine &render, bool force_draw);

    bool SetLayout(Layout *layout) override;
    void SetCaption(const char *Caption);

    protected:
    bool AcceptKeyNavFocus() override;

    private:
    void PreLayoutManagement() override;
    long PostLayoutManagement(long LayoutResult) override;
    void ComputeContentPosition(float offsetX, float offsetY) override;

    BasicView m_CaptionArea;
    Layout *m_layout{nullptr};
};
}

#endif
