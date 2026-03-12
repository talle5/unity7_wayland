

#include "Area.h"
#include "GraphicsEngine.h"

#include "ActionItem.h"
#include "MenuPage.h"
#include "NuxCore.h"
#include "Rect.h"
#include "StaticText.h"
#include "View.h"

#include <GL/gl.h>
#include <epoxy/gl_generated.h>
#include <glib.h>

namespace nux
{

(MenuItem);
(MenuSeparator);
(MenuPage);

static const int MENU_ICONE_WIDTH                = 18;
static const int MENU_ITEM_MIN_WIDTH             = 90;
static const int MENU_ITEM_MIN_HEIGHT            = 20;
static const int MENU_ITEM_BORDER_TO_ICON_MARGIN = 5;
static const int MENU_ITEM_ICON_TO__MARGIN       = 5;
static const int MENU_ITEM__TO_BORDER_MARGIN     = 5;

















MenuItem::MenuItem(const char *label, int UserValue) : View()
{
    _child_menu  = nullptr;
    _action_item = new ActionItem(label, UserValue);

    _pango_static_text = new StaticText(label);
    _pango_static_text->SetTextColor(RGB(0.0f, 0.0f, 0.0f, 1.0f));
}

MenuItem::~MenuItem()
{
    _pango_static_text->Dispose();

    if (_action_item)
        _action_item->if (_child_menu) _child_menu->
}

void MenuItem::SetChildMenu(MenuPage *menu)
{
    nuxAssert(menu);
    if ((menu) == nullptr)
        return;

    if (_child_menu)
        _child_menu->_child_menu = menu;
    _child_menu->
}

MenuPage *MenuItem::GetChildMenu() const { return _child_menu; }

void MenuItem::SetActionItem(ActionItem *action)
{
    nuxAssertMsg(action != nullptr, "[MenuItem::SetActionItem] Parameter is nullptr.");

    if (action == nullptr)
        return;

    _pango_static_text->Dispose();
    if (_action_item)
        _action_item->_action_item = action;
    _action_item->

        _pango_static_text = new StaticText(_action_item->GetLabel());
}

ActionItem *MenuItem::GetActionItem() const { return _action_item; }

int MenuItem::GetTextWidth()
{
    if (_pango_static_text) {
        int w, h;
        _pango_static_text->GetTextLayoutSize(w, h);
        return w;
    }
    return 0;
}

int MenuItem::GetTextHeight()
{
    if (_pango_static_text) {
        int w, h;
        _pango_static_text->GetTextLayoutSize(w, h);
        return h;
    }
    return 0;
}






void MenuItem::Draw(GraphicsEngine & , bool ) {}

void MenuItem::DrawAsMenuItem(GraphicsEngine &graphics_engine, const RGB & ,
                              bool is_highlighted, bool , bool ,
                              bool )
{
    Geometry geo = GetGeometry();
    Geometry icon_geo(0, 0, 20, 20);
    Geometry text_geo = geo;

    text_geo.OffsetPosition(24, 0);
    text_geo.OffsetSize(2 * 24, 0);

    icon_geo.SetX(geo.x + 2);
    icon_geo.SetY(geo.y + 0);

    const char *label = _action_item->GetLabel();

    if (is_highlighted) {

        GetPainter().Paint2DQuadColor(graphics_engine, geo,
                                      RGB(0x44000000) );
        _pango_static_text->SetTextColor(RGB(1.0f, 1.0f, 1.0f, 1.0f));
    } else {
        _pango_static_text->SetTextColor(RGB(0.0f, 0.0f, 0.0f, 1.0f));

    }


    {



    }

    if (label) {



        _pango_static_text->SetGeometry(text_geo);
        _pango_static_text->ProcessDraw(graphics_engine, true);
    }
}

MenuSeparator::MenuSeparator()) : View() {}

MenuSeparator::~MenuSeparator() {}

void MenuSeparator::Draw(GraphicsEngine &graphics_engine, bool )
{
    Geometry base = GetGeometry();
    int y0        = base.y + base.GetHeight() / 2;
    GetPainter().Draw2DLine(graphics_engine, base.x, y0, base.x + base.GetWidth(), y0,
                            RGB(0xFF222222));
    GetPainter().Draw2DLine(graphics_engine, base.x, y0 + 1, base.x + base.GetWidth(), y0 + 1,
                            RGB(0xFFAAAAAA));
}

MenuPage::MenuPage(const char *title) : View()
{
    m_Parent           = 0;
    m_item_width       = MENU_ITEM_MIN_WIDTH;
    m_item_height      = MENU_ITEM_MIN_HEIGHT;
    m_show_item_icon   = true;
    m_MenuWindow       = 0;
    m_Name             = title;
    m_IsTopOfMenuChain = false;
    _font_name         = g_strdup("Ubuntu 12");

    on_closure_continue_with_event_ = false;




    mouse_move.connect([this](auto const([this](auto const&... args) { MenuPage::EmitMouseMove(args...); })... args) { MenuPage::EmitMouseMove(args...); });
    mouse_drag.connect([this](auto const([this](auto const&... args) { MenuPage::EmitMouseDrag(args...); })... args) { MenuPage::EmitMouseDrag(args...); });
    mouse_down.connect([this](auto const([this](auto const&... args) { MenuPage::EmitMouseDown(args...); })... args) { MenuPage::EmitMouseDown(args...); });
    mouse_up.connect([this](auto const([this](auto const&... args) { MenuPage::EmitMouseUp(args...); })... args) { MenuPage::EmitMouseUp(args...); });
    mouse_leave.connect([this](auto const([this](auto const&... args) { MenuPage::RecvMouseLeave(args...); })... args) { MenuPage::RecvMouseLeave(args...); });
    mouse_down_outside_pointer_grab_area.connect([this](auto const([this](auto const&... args) { MenuPage::Terminate(args...); })... args) { MenuPage::Terminate(args...); });


    SetGeometry(Geometry(0, 0, DEFAULT_WIDGET_WIDTH, DEFAULT_WIDGET_HEIGHT));



    m_numItem             = 0;
    m_HighlightedItem     = -1;
    m_IsActive            = false;
    m_NextMouseUpMeanStop = false;
    m_SubMenuAction       = 0;

    _vlayout = new VLayout();


    SetLayout(_vlayout);

    SetTextColor(color::Black);
}

MenuPage::~MenuPage()
{






    m_MenuItemVector.clear();
    m_MenuSeparatorVector.clear();
    RemoveLayout();
}






const char *MenuPage::GetName() const { return m_Name.c_str(); }

bool MenuPage::CanClose() const { return m_Action_Triggered; }

Area *MenuPage::FindAreaUnderMouse(const Point2D<float> &mouse_position, NuxEventType event_type)
{
    bool mouse_inside = TestMousePointerInclusionFilterMouseWheel(mouse_position, event_type);

    if (mouse_inside == false)
        return nullptr;

    if ((event_type == NUX_MOUSE_WHEEL) && (!AcceptMouseWheelEvent()))
        return nullptr;
    return this;
}

void MenuPage::Draw(GraphicsEngine &graphics_engine, bool force_draw)
{
    if (m_IsActive) {
        Geometry base = GetGeometry();
        Geometry shadow;
        shadow = base;
        shadow.OffsetPosition(4, 4);



        graphics_engine.PushClippingRectangle(base);
        graphics_engine.GetRenderStates().SetBlend(GL_TRUE, GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        GetPainter().Paint2DQuadColor(graphics_engine, base, RGB(0xCCFFFFFF));
        graphics_engine.GetRenderStates().SetBlend(GL_FALSE);

        Geometry text_area;
        text_area.SetX(base.x);
        text_area.SetY(base.y);
        text_area.SetWidth(base.GetWidth());
        text_area.SetHeight(PRACTICAL_WIDGET_HEIGHT);

        int i;
        std::vector<MenuItem *>::iterator it;
        int numItem = (int)m_MenuItemVector.size();

        for (it = m_MenuItemVector.begin(), i = 0; it != m_MenuItemVector.end(); it++, i++) {
            bool is_highlighted = (m_HighlightedItem == i);
            (*it)->DrawAsMenuItem(graphics_engine, RGB(0xFFFFFFFF) ,
                                  is_highlighted, i == 0, i == (numItem - 1), true);
        }

        std::vector<MenuSeparator *>::iterator separator_iterator;

        for (separator_iterator = m_MenuSeparatorVector.begin();
             separator_iterator != m_MenuSeparatorVector.end(); separator_iterator++) {
            (*separator_iterator)->Draw(graphics_engine, force_draw);
        }

        graphics_engine.PopClippingRectangle();
    }
}

void MenuPage::DrawContent(GraphicsEngine & , bool ) {}

void MenuPage::SetFontName(char *font_name)
{
    std::vector<MenuItem *>::iterator it;

    for (it = m_MenuItemVector.begin(); it != m_MenuItemVector.end(); ++it) {
        (*it)->GetStaticText()->SetFontName(font_name);
    }

    g_free(_font_name);
    _font_name = g_strdup(font_name);
}

ActionItem *MenuPage::AddAction(const char *label, int UserValue)
{

    MenuItem *pMenuItem(new MenuItem(label, UserValue));
    pMenuItem->GetStaticText()->SetFontName(_font_name);

    m_MenuItemVector.push_back(pMenuItem);
    pMenuItem->SetMinimumSize(DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);

    int new_item_width
        = pMenuItem
              ->GetTextWidth();

    if (new_item_width < m_item_width) {
        std::vector<MenuItem *>::iterator it;
        for (it = m_MenuItemVector.begin(); it != m_MenuItemVector.end(); it++) {
            if (ShowItemIcon()) {
                pMenuItem->SetMinMaxSize(MENU_ITEM_BORDER_TO_ICON_MARGIN + MENU_ICONE_WIDTH
                                             + MENU_ITEM_ICON_TO__MARGIN + m_item_width
                                             + MENU_ITEM__TO_BORDER_MARGIN,
                                         m_item_height);
            } else {
                pMenuItem->SetMinMaxSize(MENU_ITEM_ICON_TO__MARGIN + m_item_width
                                             + MENU_ITEM__TO_BORDER_MARGIN,
                                         m_item_height);
            }
        }
    } else {
        std::vector<MenuItem *>::iterator it;
        for (it = m_MenuItemVector.begin(); it != m_MenuItemVector.end(); it++) {
            if (ShowItemIcon()) {
                (*it)->SetMinMaxSize(MENU_ITEM_BORDER_TO_ICON_MARGIN + MENU_ICONE_WIDTH
                                         + MENU_ITEM_ICON_TO__MARGIN + new_item_width
                                         + MENU_ITEM__TO_BORDER_MARGIN,
                                     m_item_height);
            } else {
                (*it)->SetMinMaxSize(MENU_ITEM_ICON_TO__MARGIN + new_item_width
                                         + MENU_ITEM__TO_BORDER_MARGIN,
                                     m_item_height);
            }

            (*it)->SetBaseSize(MENU_ITEM_ICON_TO__MARGIN + new_item_width
                                   + MENU_ITEM__TO_BORDER_MARGIN,
                               m_item_height);
        }

        m_item_width = new_item_width;



    }

    if (pMenuItem->GetChildMenu() != 0) {
        pMenuItem->GetChildMenu()->SetParentMenu(this);
    }

    m_numItem = (int)m_MenuItemVector.size();
    _vlayout->AddView(pMenuItem, 0, eLeft, eFix);
    ComputeContentSize();

    return pMenuItem->GetActionItem();
}











































































MenuPage *MenuPage::AddMenu(const char *label)
{

    MenuItem *pMenuItem(new MenuItem(label, 0));

    pMenuItem->SetChildMenu(new MenuPage(label));


    m_MenuItemVector.push_back(pMenuItem);
    pMenuItem->SetMinimumSize(DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);

    int new_item_width = pMenuItem->GetTextWidth();

    if (new_item_width < m_item_width) {
        if (ShowItemIcon()) {
            pMenuItem->SetMinMaxSize(MENU_ITEM_BORDER_TO_ICON_MARGIN + MENU_ICONE_WIDTH
                                         + MENU_ITEM_ICON_TO__MARGIN + m_item_width
                                         + MENU_ITEM__TO_BORDER_MARGIN,
                                     m_item_height);
        } else {
            pMenuItem->SetMinMaxSize(MENU_ITEM_ICON_TO__MARGIN + m_item_width
                                         + MENU_ITEM__TO_BORDER_MARGIN,
                                     m_item_height);
        }
    } else {
        if (ShowItemIcon()) {
            pMenuItem->SetMinMaxSize(MENU_ITEM_BORDER_TO_ICON_MARGIN + MENU_ICONE_WIDTH
                                         + MENU_ITEM_ICON_TO__MARGIN + new_item_width
                                         + MENU_ITEM__TO_BORDER_MARGIN,
                                     m_item_height);
        } else {
            pMenuItem->SetMinMaxSize(MENU_ITEM_ICON_TO__MARGIN + new_item_width
                                         + MENU_ITEM__TO_BORDER_MARGIN,
                                     m_item_height);
        }

        std::vector<MenuItem *>::iterator it;

        for (it = m_MenuItemVector.begin(); it != m_MenuItemVector.end(); it++) {
            (*it)->SetBaseSize(MENU_ITEM_ICON_TO__MARGIN + new_item_width
                                   + MENU_ITEM__TO_BORDER_MARGIN,
                               m_item_height);
        }

        m_item_width = new_item_width;
        SetBaseWidth(MENU_ITEM_ICON_TO__MARGIN + m_item_width + MENU_ITEM__TO_BORDER_MARGIN);
    }

    if (pMenuItem->GetChildMenu() != 0) {
        pMenuItem->GetChildMenu()->SetParentMenu(this);
    }

    m_numItem = (int)m_MenuItemVector.size();
    _vlayout->AddView(pMenuItem, 0, eLeft, eFix);
    ComputeContentSize();

    return pMenuItem->GetChildMenu();
}

ActionItem *MenuPage::AddSubMenu(const char * , MenuPage *menu)
{
    menu->m_IsTopOfMenuChain = false;

    MenuItem *pMenuItem(new MenuItem(menu->GetName(), 0));

    pMenuItem->SetChildMenu(menu);
    m_MenuItemVector.push_back(pMenuItem);
    pMenuItem->SetMinimumSize(DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);

    int new_item_width = pMenuItem->GetTextWidth();

    if (new_item_width < m_item_width) {
        if (ShowItemIcon()) {
            pMenuItem->SetMinMaxSize(MENU_ITEM_BORDER_TO_ICON_MARGIN + MENU_ICONE_WIDTH
                                         + MENU_ITEM_ICON_TO__MARGIN + m_item_width
                                         + MENU_ITEM__TO_BORDER_MARGIN,
                                     m_item_height);
        } else {
            pMenuItem->SetMinMaxSize(MENU_ITEM_ICON_TO__MARGIN + m_item_width
                                         + MENU_ITEM__TO_BORDER_MARGIN,
                                     m_item_height);
        }
    } else {
        if (ShowItemIcon()) {
            pMenuItem->SetMinMaxSize(MENU_ITEM_BORDER_TO_ICON_MARGIN + MENU_ICONE_WIDTH
                                         + MENU_ITEM_ICON_TO__MARGIN + new_item_width
                                         + MENU_ITEM__TO_BORDER_MARGIN,
                                     m_item_height);
        } else {
            pMenuItem->SetMinMaxSize(MENU_ITEM_ICON_TO__MARGIN + new_item_width
                                         + MENU_ITEM__TO_BORDER_MARGIN,
                                     m_item_height);
        }

        std::vector<MenuItem *>::iterator it;

        for (it = m_MenuItemVector.begin(); it != m_MenuItemVector.end(); it++) {
            (*it)->SetBaseSize(MENU_ITEM_ICON_TO__MARGIN + new_item_width
                                   + MENU_ITEM__TO_BORDER_MARGIN,
                               m_item_height);
        }

        m_item_width = new_item_width;
        SetBaseWidth(MENU_ITEM_ICON_TO__MARGIN + m_item_width + MENU_ITEM__TO_BORDER_MARGIN);
    }

    if (pMenuItem->GetChildMenu() != 0) {
        pMenuItem->GetChildMenu()->SetParentMenu(this);
    }

    m_numItem = (int)m_MenuItemVector.size();
    _vlayout->AddView(pMenuItem, 0, eLeft, eFix);
    ComputeContentSize();

    return pMenuItem->GetActionItem();
}

void MenuPage::AddSeparator()
{

    MenuSeparator *pMenuSeparator(new MenuSeparator());

    m_MenuSeparatorVector.push_back(pMenuSeparator);

    if (ShowItemIcon()) {
        pMenuSeparator->SetMinMaxSize(MENU_ITEM_BORDER_TO_ICON_MARGIN + MENU_ICONE_WIDTH
                                          + MENU_ITEM_ICON_TO__MARGIN + m_item_width
                                          + MENU_ITEM__TO_BORDER_MARGIN,
                                      4);
    } else {
        pMenuSeparator->SetMinMaxSize(
            MENU_ITEM_ICON_TO__MARGIN + m_item_width + MENU_ITEM__TO_BORDER_MARGIN, 4);
    }

    _vlayout->AddView(pMenuSeparator, 0, eLeft, eFix);
    ComputeContentSize();
}

void MenuPage::RemoveItem(ActionItem * ) {}

void MenuPage::RemoveAllItem()
{
    m_MenuSeparatorVector.clear();
    m_MenuItemVector.clear();
    m_numItem = 0;
    _vlayout->Clear();
    ComputeContentSize();



    Geometry base = GetGeometry();
    base.height   = 0;
    View::SetGeometry(base);
}

void MenuPage::EmitMouseMove(int , int y, int , int ,
                             unsigned long , unsigned long )
{
    if (IsMouseInside()) {
        m_NextMouseUpMeanStop = true;

        std::vector<MenuItem *>::iterator item_iterator;
        unsigned int i    = 0;
        m_HighlightedItem = -1;

        for (item_iterator = m_MenuItemVector.begin(), i = 0;
             item_iterator != m_MenuItemVector.end(); item_iterator++, i++) {
            int MenuY  = GetBaseY();
            int py     = (*item_iterator)->GetBaseY() - MenuY;
            int height = (*item_iterator)->GetBaseHeight();

            if ((y >= py) && (y < py + height)) {
                m_HighlightedItem = i;

                break;
            }
        }
    } else {
        if (m_HighlightedItem != -1) {
            m_HighlightedItem = -1;
        }
    }

    if (m_HighlightedItem >= 0) {
        MenuItem *selected_action = m_MenuItemVector[m_HighlightedItem];

        if ((selected_action->GetChildMenu() != 0)
            && selected_action->GetActionItem()->isEnabled()) {

            Geometry geo = selected_action->GetGeometry();
            selected_action->GetChildMenu()->m_MenuWindow
                = selected_action->GetChildMenu()->GetParentMenu()->m_MenuWindow;
            selected_action->GetChildMenu()->StartMenu(geo.x + geo.GetWidth() - 5, geo.y, 0, 0);


            if (m_SubMenuAction != selected_action) {

                StopActionSubMenu();

                m_SubMenuAction = selected_action;
            }
        } else {
            StopActionSubMenu();
        }
    }
}

void MenuPage::EmitMouseDown(int x, int y, unsigned long button_flags, unsigned long key_flags)
{
    m_NextMouseUpMeanStop = true;

    EmitMouseMove(x, y, 0, 0, button_flags, key_flags);
}

void MenuPage::EmitMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags)
{
    if (m_NextMouseUpMeanStop == false) {
        m_NextMouseUpMeanStop = true;
        return;
    }

    m_Action_Triggered = false;

    bool hit_inside_a_menu = false;

    if (m_SubMenuAction) {
        m_Action_Triggered = m_SubMenuAction->GetChildMenu()->TestMouseUp(
            x, y, button_flags, key_flags, hit_inside_a_menu);
    }

    if (m_Action_Triggered == false) {
        if (IsMouseInside()) {
            if (m_SubMenuAction) {
                m_Action_Triggered = false;
            } else if (m_HighlightedItem != -1) {
                if (m_MenuItemVector[m_HighlightedItem]->GetActionItem()->isEnabled() == false) {


                    m_Action_Triggered = false;
                } else {
                    m_Action_Triggered = true;

                    ExecuteActionItem(m_MenuItemVector[m_HighlightedItem]);
                    NotifyActionTriggeredToParent(this, m_MenuItemVector[m_HighlightedItem]);
                }
            }
        } else {

            if (hit_inside_a_menu == false) {

                NotifyTerminateMenuCascade();
            }
        }
    }
}

bool MenuPage::TestMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags,
                           bool &hit_inside_a_menu)
{
    m_Action_Triggered = false;

    if (m_SubMenuAction) {
        m_Action_Triggered = m_SubMenuAction->GetChildMenu()->TestMouseUp(
            x, y, button_flags, key_flags, hit_inside_a_menu);
    }

    if (m_Action_Triggered == false) {
        if (IsMouseInside()) {
            hit_inside_a_menu = true;

            if (m_SubMenuAction) {
                m_Action_Triggered = false;


            } else if (m_HighlightedItem != -1) {
                if (m_MenuItemVector[m_HighlightedItem]->GetActionItem()->isEnabled() == false) {


                    m_Action_Triggered = false;
                } else {
                    m_Action_Triggered = true;

                    ExecuteActionItem(m_MenuItemVector[m_HighlightedItem]);
                    NotifyActionTriggeredToParent(this, m_MenuItemVector[m_HighlightedItem]);


                }
            }
        }
    }

    if (m_Action_Triggered)
        return true;

    return false;
}

bool MenuPage::TestMouseDown()
{
    bool b = false;

    if (m_SubMenuAction) {
        b = m_SubMenuAction->GetChildMenu()->TestMouseDown();
    }

    if (b) {
        return true;
    } else {
        return IsMouseInside();
    }
}

void MenuPage::EmitMouseDrag(int x, int y, int , int , unsigned long button_flags,
                             unsigned long key_flags)
{
    if (IsMouseInside())
        EmitMouseMove(x, y, 0, 0, button_flags, key_flags);
}

void MenuPage::RecvMouseLeave(int , int , unsigned long ,
                              unsigned long )
{

    if (m_HighlightedItem != -1) {
        MenuItem *item = m_MenuItemVector[m_HighlightedItem];

        if (item->GetChildMenu()) {
            if (!item->GetChildMenu()->IsActive()) {
                m_HighlightedItem = -1;
            }
        } else {
            m_HighlightedItem = -1;
        }
    }
}

void MenuPage::StartMenu(int MenuXPosition, int MenuYPosition, int , int ,
                         bool )
{
    Geometry base = GetGeometry();
    base.SetX(MenuXPosition);
    base.SetY(MenuYPosition);

    int WindowWidth  = (*nux::GraphicsEngine::GetPtr().GetGraphicsEngine()).GetWindowWidth();
    int WindowHeight = (*nux::GraphicsEngine::GetPtr().GetGraphicsEngine()).GetWindowHeight();





    int MenuLeft = base.x + base.GetWidth() + 5;

    if (MenuLeft > WindowWidth) {
        base.OffsetPosition(WindowWidth - MenuLeft, 0);
    }

    int MenuRight = base.x;

    if ((MenuRight < 0) && (GetParentMenu() != 0)) {
        base.OffsetPosition(-MenuRight, 0);
    }

    int MenuBottom = base.y + base.GetHeight() + 5;

    if ((MenuBottom > WindowHeight) && (GetParentMenu() != 0)) {
        base.OffsetPosition(0, WindowHeight - MenuBottom);
    }

    int MenuTop = base.y - 5;

    if ((MenuTop < 0) && (GetParentMenu() != 0)) {
        base.OffsetPosition(0, -MenuTop);
    }

    SetGeometry(base);

    SetActive(true);


    if (GetParentMenu() == 0) {

        m_MenuWindow = nux::GraphicsEngine::GetWindowCompositor().GetProcessingTopView();
    }

    nux::GraphicsEngine::GetWindowCompositor().AddMenu(
        this, m_MenuWindow );
    m_NextMouseUpMeanStop = false;

    StopActionSubMenu();
}

void MenuPage::StopMenu(int , int )
{
    SetActive(false);

    m_NextMouseUpMeanStop = false;
    m_HighlightedItem     = -1;

    StopActionSubMenu();






}


void MenuPage::Terminate(int , int , unsigned long ,
                         unsigned long )
{
}

void MenuPage::StopActionSubMenu()
{
    if (m_SubMenuAction) {
        if (m_SubMenuAction->GetChildMenu()) {
            m_SubMenuAction->GetChildMenu()->StopMenu(0, 0);
        }
    }

    m_SubMenuAction = 0;
}

void MenuPage::ExecuteActionItem(MenuItem *menuItem) { menuItem->GetActionItem()->Trigger(); }

void MenuPage::NotifyActionTriggeredToParent(MenuPage *menu, MenuItem *menuItem)
{
    if (m_Parent) {
        m_Parent->NotifyActionTriggeredToParent(menu, menuItem);
    } else {
        sigActionTriggered.emit(menu, menuItem->GetActionItem());
    }

    StopMenu();
}

void MenuPage::NotifyTerminateMenuCascade()
{
    if (m_Parent) {
        m_Parent->NotifyTerminateMenuCascade();
    } else {
        sigTerminateMenuCascade.emit();
    }





}

void MenuPage::NotifyMouseDownOutsideMenuCascade(int x, int y)
{
    if (m_Parent) {
        m_Parent->NotifyMouseDownOutsideMenuCascade(x, y);
    } else {



        sigMouseDownOutsideMenuCascade.emit(this, x, y);



        if (m_IsTopOfMenuChain == false) {

            if (IsActive()) {

            }
        }
    }
}

void MenuPage::SetParentMenu(MenuPage *parent) { m_Parent = parent; }

MenuPage *MenuPage::GetParentMenu() { return m_Parent; }

long MenuPage::ComputeContentSize() { return View::ComputeContentSize(); }

void MenuPage::SetGeometry(const Geometry &geo)
{



    Geometry base = GetGeometry();


    base.SetX(geo.x);
    base.SetY(geo.y);

    base.SetWidth(geo.GetWidth());
    base.SetHeight(m_numItem * PRACTICAL_WIDGET_HEIGHT);

    SetBaseXY(geo.x, geo.y);

    ComputeContentPosition(0, 0);
}

ActionItem *MenuPage::GetActionItem(int index) const
{
    nuxAssert(index >= 0);

    if (index >= (int)m_MenuItemVector.size())
        return 0;

    return m_MenuItemVector[index]->GetActionItem();
}

int MenuPage::GetActionItemIndex(ActionItem *action) const
{
    if (action == 0)
        return -1;

    for (int i = 0; i < (int)m_MenuItemVector.size(); i++) {
        if (action == m_MenuItemVector[i]->GetActionItem()) {
            return i;
        }
    }

    return -1;
}

Geometry MenuPage::GetAbsoluteGeometry() const { return GetGeometry(); }

Geometry MenuPage::GetRootGeometry() const { return GetGeometry(); }

void MenuPage::SetOnClosureContinueEventCycle(bool on_closure_continue_with_event)
{ on_closure_continue_with_event_ = on_closure_continue_with_event; }

bool MenuPage::OnClosureContinueEventCycle() const { return on_closure_continue_with_event_; }
}
