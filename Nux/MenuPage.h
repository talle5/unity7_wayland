

#ifndef MENUPAGE_H
#define MENUPAGE_H

#include "ActionItem.h"
#include "FloatingWindow.h"

namespace nux
{
class StaticText;
class MenuPage;
class VLayout;
class MenuBar;

class MenuItem : public View
{

    public:
    MenuItem(const char *label, int UserValue, );
    ~MenuItem() override;

    void DrawAsMenuItem(GraphicsEngine &graphics_engine, const RGB &textcolor, bool is_highlighted,
                        bool isFirstItem, bool isLastItem, bool draw_icone);

    [[nodiscard]] ActionItem *GetActionItem() const;

    int GetTextWidth();
    int GetTextHeight();

    StaticText *GetStaticText() { return _pango_static_text; }

    private:
    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &, bool) override {};

    void SetChildMenu(MenuPage *menu);
    [[nodiscard]] MenuPage *GetChildMenu() const;
    void SetActionItem(ActionItem *menu);

    MenuPage *_child_menu;
    ActionItem *_action_item;
    StaticText *_pango_static_text;
    friend class MenuPage;
};

class MenuSeparator : public View
{

    public:
    MenuSeparator();
    ~MenuSeparator() override;

    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &, bool) override {};

    private:
    friend class MenuPage;
};

class MenuPage : public View
{

    public:
    MenuPage(const char *title = "", );
    ~MenuPage() override;

    [[nodiscard]] const char *GetName() const;

    ActionItem *AddAction(const char *label = nullptr, int UserValue = 0);

    void AddSeparator();
    MenuPage *AddMenu(const char *label);
    ActionItem *AddSubMenu(const char *label, MenuPage *menu);

    void RemoveItem(ActionItem *item);
    void RemoveAllItem();

    [[nodiscard]] bool CanClose() const;

    void EmitMouseMove(int x, int y, int dx, int dy, unsigned long button_flags,
                       unsigned long key_flags);
    void EmitMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void EmitMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags);
    void EmitMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                       unsigned long key_flags);
    void RecvMouseLeave(int x, int y, unsigned long button_flags, unsigned long key_flags);

    void StartMenu(int MenuXPosition, int MenuYPosition, int x = 0, int y = 0,
                   bool OverrideCurrentMenuChain = true);

    void StopMenu(int x = 0, int y = 0);

    void SetFontName(char *font_name);

    void SetOnClosureContinueEventCycle(bool on_closure_continue_with_event);

    [[nodiscard]] bool OnClosureContinueEventCycle() const;

    public:
    void StopActionSubMenu();
    void ExecuteActionItem(MenuItem *menuItem);

    void NotifyActionTriggeredToParent(MenuPage *, MenuItem *menuItem);
    void NotifyTerminateMenuCascade();
    void NotifyMouseDownOutsideMenuCascade(int x, int y);

    void SetParentMenu(MenuPage *);
    MenuPage *GetParentMenu();

    void setShowItemIcon(bool b) { m_show_item_icon = b; }
    bool ShowItemIcon() { return m_show_item_icon; }
    bool TestMouseDown();
    bool TestMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags,
                     bool &hit_inside_a_menu);

    void Terminate(int x, int y, unsigned long button_flags, unsigned long key_flags);

    nux::SimpleSignal<void(int)> sigItemSelected;

    nux::SimpleSignal<void(MenuPage *(ActionItem *))> sigActionTriggered;

    nux::SimpleSignal<void()> sigTerminateMenuCascade;

    nux::SimpleSignal<void(MenuPage *(int(int)))> sigMouseDownOutsideMenuCascade;

    nux::SimpleSignal<void(MenuPage *)> sigOpeningMenu;
    nux::SimpleSignal<void(MenuPage *)> sigClosingMenu;

    void SetActive(bool b)
    {
        m_IsActive = b;

        if (b)
            CaptureMouseDownAnyWhereElse(true);
        else
            CaptureMouseDownAnyWhereElse(false);
    }

    [[nodiscard]] bool IsActive() const { return m_IsActive; }

    [[nodiscard]] int GetNumItem() const { return m_numItem; }
    [[nodiscard]] ActionItem *GetActionItem(int i) const;

    int GetActionItemIndex(ActionItem *action) const;

    [[nodiscard]] Geometry GetAbsoluteGeometry() const override;

    [[nodiscard]] Geometry GetRootGeometry() const override;

    protected:
    virtual Area *FindAreaUnderMouse(const Point2D<float> &mouse_position,
                                     NuxEventType event_type);
    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;

    private:
    bool on_closure_continue_with_event_;
    int m_numItem;
    int m_HighlightedItem;
    bool m_IsActive;
    VLayout *_vlayout;
    bool m_NextMouseUpMeanStop;
    MenuItem *m_SubMenuAction;
    std::string m_Name;

    bool m_Action_Triggered;
    MenuPage *m_Parent;

    bool m_MouseEventProcessed;

    int m_item_width;
    int m_item_height;
    bool m_show_item_icon;
    std::vector<MenuItem *> m_MenuItemVector;
    std::vector<MenuSeparator *> m_MenuSeparatorVector;
    BaseWindow *m_MenuWindow;

    bool m_IsTopOfMenuChain;

    char *_font_name;

    public:
    long ComputeContentSize() override;
    void SetGeometry(const Geometry &geo) override;

    friend class MenuBar;
};

}

#endif
