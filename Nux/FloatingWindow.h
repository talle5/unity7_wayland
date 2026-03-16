

#ifndef floatINGWINDOW_H
#define floatINGWINDOW_H

#include "NuxGraphics/Events.h"

#include "BasicView.h"
#include "HLayout.h"
#include "Layout.h"
#include "ScrollView.h"
#include "StaticTextBox.h"
#include "VLayout.h"
#include "Validator.h"

namespace nux
{

class HLayout;
class PopUpWindow;

class FloatingWindow : public BaseWindow
{

    public:
    FloatingWindow(const char *WindowName = "");
    ~FloatingWindow();

    void SetVisibleSizeGrip(bool b)
    {
        if (b && (m_bSizeMatchLayout))
            m_bIsVisibleSizeGrip = false;
        else
            m_bIsVisibleSizeGrip = b;
    }

    bool IsVisibleSizeGrip() {
        return m_bIsVisibleSizeGrip; }

    void EnableTitleBar(bool b);
    bool HasTitleBar() const;
    void OnSizeGrigMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void OnSizeGrigMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                             unsigned long key_flags);
    void RecvCloseButtonClick(int x, int y, unsigned long button_flags, unsigned long key_flags);

    void RecvTitleBarMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvTitleBarMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                               unsigned long key_flags);

    void SetWindowTitle(const char *title);
    std::string GetWindowTitle();



    virtual bool CanBreakLayout()
    {
        if (IsSizeMatchContent())
            return false;

        return true;
    }

    protected:
    virtual Area *FindAreaUnderMouse(const Point2D<float> &mouse_position,
                                     NuxEventType event_type);
    virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw);
    virtual void DrawContent(GraphicsEngine &graphics_engine, bool force_draw);

    virtual void PreLayoutManagement();
    virtual long PostLayoutManagement(long LayoutResult);
    virtual void ComputeContentPosition(float offsetX, float offsetY);



    virtual void LayoutWindowElements();

    int m_SizeGripDragPositionX;
    int m_SizeGripDragPositionY;

    private:
    int _resize_handle_width;
    int _resize_handle_height;
    int _title_bar_height;

    BasicView *_resize_handle;
    BasicView *_title_bar;
    Point2D<float> _title_bar_mouse_down_location;

    BasicView *_minimize_button;
    BasicView *_close_button;
    StaticTextBox *_window_title_bar;
    bool m_hasTitleBar;

    bool m_bIsVisible;
    bool m_bIsVisibleSizeGrip;
    bool m_bIsModal;


    bool m_bSizeMatchLayout;

    IOpenGLBaseTexture *CloseIcon;
    IOpenGLBaseTexture *MinimizeIcon;

    std::list<View *> m_InterfaceObject;
    HLayout *_title_bar_layout;

    std::string _window_title;

    friend class PopUpWindow;
    friend class ComboBox_Logic_WindowView;
    friend class ComboBoxComplex;

};
}

#endif
