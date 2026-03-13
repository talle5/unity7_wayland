

#ifndef TABVIEW_H
#define TABVIEW_H

#include "HLayout.h"

#include "TimerProc.h"
#include "View.h"

namespace nux
{

class TabView : public View
{
    public:
    TabView();
    ~TabView() override;

    virtual Area *FindAreaUnderMouse(const Point2D<float> &mouse_position,
                                     NuxEventType event_type);
    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;

    void AddTab(const char *tab_name, Layout *tab_layout);
    void SetActiveTad(int index);

    bool CanBreakLayout() override { return false; }

    nux::SimpleSignal<void(TabView *)> sigTabChanged;
    nux::SimpleSignal<void(int)> sigTabIndexChanged;

    private:
    class TabElement
    {
        public:
        TabElement(std::string TabName, Layout *TabLayout);
        ~TabElement();

        void SetIndex(int index);
        [[nodiscard]] int GetIndex() const;
        void SetGeometry(const Geometry &geo);
        [[nodiscard]] Geometry const &GetGeometry() const;
        [[nodiscard]] const std::string &GetName() const;

        std::string _tab_name;
        Layout *_tab_content_layout;
        BasicView *_tab_area;
        int _index;
    };

    public:
    void RecvTabMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags,
                          TabElement *);
    void RecvTabMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags,
                        TabElement *);

    void RecvMouseEnter(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvMouseLeave(int x, int y, unsigned long button_flags, unsigned long key_flags);

    protected:
    bool AcceptKeyNavFocus() override;

    private:
    void RecvTabRightTimerExpired(void *v);
    void RecvTabLeftTimerExpired(void *v);
    void RecvTabRightMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvTabLeftMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void RecvTabButtonMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags);

    void PreLayoutManagement() override;
    long PostLayoutManagement(long LayoutResult) override;
    void ComputeContentPosition(float offsetX, float offsetY) override;

    void TranslateLeft(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void TranslateRight(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void TranslateTabLayout(int offset);

    BasicView *_scroll_right;
    BasicView *_scroll_left;

    Layout *_visible_tab_content_layout;
    HLayout *_tabview_heads_layout;
    HLayout *_tabview_scroll_button_layout;

    int m_TabPositionOffset;
    int m_FocusTabIndex;

    TimerFunctor *tabright_callback;
    TimerFunctor *tableft_callback;
    TimerHandle m_TabRightTimerHandler;
    TimerHandle m_TabLeftTimerHandler;

    std::vector<TabElement *> _tab_array;

    static RGB TAB_HEADER_BACKGROUND_COLOR;
    static RGB TAB_BACKGROUND_COLOR;
    static RGB TAB_HEADER_COLOR;
    static RGB TAB_HEADER_FOCUS_COLOR;

    static int TAB_BUTTON_WIDTH;
    static int TAB_BUTTON_HEIGHT;
    static int TAB_HEIGHT;
    static int TAB_X_BORDER;
    static int TAB_Y_BORDER;

    Geometry m_PreviousGeometry;
    bool m_DrawBackgroundOnPreviousGeometry;
};
}

#endif
