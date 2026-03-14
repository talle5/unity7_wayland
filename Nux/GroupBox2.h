

#ifndef GROUPBOX2_H
#define GROUPBOX2_H

namespace nux
{

class Layout;


class GroupBox2 : public View
{
    public:
    GroupBox2(const char *Caption = "";
    ~GroupBox2();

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

    BasicView *m_CaptionArea;
    Layout *m_layout;

    static int CAPTION_X_MARGIN;
    static int X_MARGIN;
    static int Y_MARGIN;

    static RGB GROUPBOX2_HEADER_BASE_COLOR;
    static RGB GROUPBOX2_HEADER__COLOR;
    static int TOP_HEADER_HEIGHT;;;;
};
}

#endif
