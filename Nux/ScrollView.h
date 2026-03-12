


#ifndef SCROLLVIEW_H
#define SCROLLVIEW_H


#include "View.h"

namespace nux
{
class HScrollBar;
class VScrollBar;


class ScrollView : public View
{

    public:
    ScrollView();
    ~ScrollView() override;


    void EnableVerticalScrollBar(bool b);
    void EnableHorizontalScrollBar(bool b);
    bool SetLayout(Layout *layout) override;




    void OnSizeGrigMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void OnSizeGrigMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                             unsigned long key_flags);
    void EmitMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                       unsigned long key_flags);





    virtual void ScrollLeft(float stepx, int mousedx);
    virtual void ScrollRight(float stepx, int mousedx);
    virtual void ScrollUp(float stepy, int mousedy);
    virtual void ScrollDown(float stepy, int mousedy);

    virtual void ResetScrollToLeft();
    virtual void ResetScrollToRight();
    virtual void ResetScrollToUp();
    virtual void ResetScrollToDown();


    int m_MouseWheelScrollSize;



    int m_ViewContentX;

    int m_ViewContentY;

    int m_ViewContentWidth;

    int m_ViewContentHeight;



    int m_ViewX;

    int m_ViewY;

    int m_ViewWidth;

    int m_ViewHeight;

    Geometry m_ViewGeometry;
    Geometry m_ContentGeometry;



    sigc::signal<void(int(int))> scrolling;

    public:
    void SetViewContentLeftMargin(int margin) { m_ViewContentLeftMargin = margin; }
    [[nodiscard]] int GetViewContentLeftMargin() const { return m_ViewContentLeftMargin; }
    void SetViewContentRightMargin(int margin) { m_ViewContentRightMargin = margin; }
    [[nodiscard]] int GetViewContentRightMargin() const { return m_ViewContentRightMargin; }
    void SetViewContentTopMargin(int margin) { m_ViewContentTopMargin = margin; }
    [[nodiscard]] int GetViewContentTopMargin() const { return m_ViewContentTopMargin; }
    void SetViewContentBottomMargin(int margin) { m_ViewContentBottomMargin = margin; }
    [[nodiscard]] int GetViewContentBottomMargin() const { return m_ViewContentBottomMargin; }

    protected:
    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;
    virtual Area *FindAreaUnderMouse(const Point2D<float> &mouse_position,
                                     NuxEventType event_type);

    void RecvMouseWheel(int x, int y, int wheel_delta, long button_flags, unsigned long key_flags);



    void SetVScrollBar(VScrollBar *newVScrollBar);


    std::shared_ptr<IOpenGLFrameBufferObject> m_FrameBufferObject;

    void SwapTextureIndex() { m_TextureIndex = (m_TextureIndex == 0) ? 1 : 0; }
    void SetTextureIndex(int index) { m_TextureIndex = index; }
    int GetTextureIndex() { return m_TextureIndex; }
    int m_TextureIndex;
    bool m_ReformatTexture;


    HScrollBar *_hscrollbar;
    VScrollBar *_vscrollbar;
    bool m_horizontal_scrollbar_enable;
    bool m_vertical_scrollbar_enable;

    int m_top_border;
    int m_border;


    int _delta_x;


    int _delta_y;

    void FormatContent();
    void PreLayoutManagement() override;
    long PostLayoutManagement(long LayoutResult) override;
    void ComputeContentPosition(float offsetX, float offsetY) override;

    private:
    bool AcceptKeyNavFocus() override;

    bool m_bSizeMatchContent;

    int m_ViewContentLeftMargin;
    int m_ViewContentRightMargin;
    int m_ViewContentTopMargin;
    int m_ViewContentBottomMargin;
};
}

#endif
