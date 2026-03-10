

#ifndef MENUBAR_H
#define MENUBAR_H

#include "MenuPage.h"
#include "Painter.h"
#include "ScrollView.h"
#include "ToolButton.h"

namespace nux
{

class PopupBox;
class BaseWindow;
class MenuBar;
class HLayout;

class MenuBarItem
{
    public:
    MenuBarItem();
    ~MenuBarItem();

    private:
    BasicView *area;
    MenuPage *menu;
    IOpenGLBaseTexture *icon;

    friend class MenuBar;
};

class MenuBar : public View
{

    public:
    MenuBar();
    ~MenuBar() override;

    void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
    void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;



    void AddMenu(const char *MenuLabel, MenuPage *popup);
    void AddMenu(const char *MenuLabel, MenuPage *menu, IOpenGLBaseTexture *icon);





    private:
    void EmitItemMouseEnter(int x, int y, unsigned long button_flags, unsigned long key_flags,
                            MenuBarItem *menubar_item);
    void EmitItemMouseLeave(int x, int y, unsigned long button_flags, unsigned long key_flags,
                            MenuBarItem *menubar_item);
    void EmitItemMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags,
                           MenuBarItem *menubar_item);
    void EmitItemMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags,
                         MenuBarItem *menubar_item);
    void RecvItemMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                           unsigned long key_flags, MenuBarItem *menubar_item);
    void RecvSigActionTriggered(MenuPage *, ActionItem *);
    void RecvSigTerminateMenuCascade();



    void RecvSigMouseDownOutsideMenuCascade(MenuPage *menu, int x, int y);

    protected:
    private:
    std::list<MenuBarItem *> m_MenuBarItemList;

    HLayout *m_hlayout;
    bool m_MenuIsActive;
    MenuBarItem *m_CurrentMenu;
    bool m_IsOpeningMenu;
    BaseWindow *m_MenuBarWindow;
};

}

#endif
