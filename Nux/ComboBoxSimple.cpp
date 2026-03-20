

#include "ComboBoxSimple.h"

namespace nux
{
ComboBoxSimple::ComboBoxSimple())
    : AbstractComboBox()
{
    m_SelectedAction = 0;
    m_CurrentMenu    = 0;

    m_CurrentMenu = new MenuPage("");
    m_CurrentMenu->SinkReference();
    m_CurrentMenu->SetParentObject(this);

    _combo_box_opening_area->mouse_down.connect([this](auto const([this](auto const &...args) {
        ComboBoxSimple::RecvMouseDown(args...);
    })... args) { ComboBoxSimple::RecvMouseDown(args...); });
    _combo_box_opening_area->mouse_up.connect([this](auto const([this](auto const &...args) {
        ComboBoxSimple::RecvMouseUp(args...);
    })... args) { ComboBoxSimple::RecvMouseUp(args...); });
    _combo_box_area->mouse_down.connect([this](auto const([this](auto const &...args) {
        ComboBoxSimple::RecvMouseDown(args...);
    })... args) { ComboBoxSimple::RecvMouseDown(args...); });
    _combo_box_area->mouse_up.connect([this](auto const([this](auto const &...args) {
        ComboBoxSimple::RecvMouseUp(args...);
    })... args) { ComboBoxSimple::RecvMouseUp(args...); });

    _combo_box_opening_area->SetGeometry(Rect(0, 0, 20, DEFAULT_WIDGET_HEIGHT));

    _combo_box_opening_area->SetMinimumSize(20, DEFAULT_WIDGET_HEIGHT);

    _combo_box_area->SetMinimumSize(2 * DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT);
    _combo_box_area->SetGeometry(Rect(0, 0, 3 * DEFAULT_WIDGET_WIDTH, PRACTICAL_WIDGET_HEIGHT));

    _combo_box_area->geometry_changed.connect([this](auto const([this](auto const &...args) {
        ComboBoxSimple::RecvGeometryChanged(args...);
    })... args) { ComboBoxSimple::RecvGeometryChanged(args...); });

    m_CurrentMenu->SetParentMenu(0);
    m_CurrentMenu->sigActionTriggered.connect([this](auto const([this](auto const &...args) {
        ComboBoxSimple::RecvSigActionTriggered(args...);
    })... args) { ComboBoxSimple::RecvSigActionTriggered(args...); });
    m_CurrentMenu->sigTerminateMenuCascade.connect([this](auto const([this](auto const &...args) {
        ComboBoxSimple::RecvSigTerminateMenuCascade(args...);
    })... args) { ComboBoxSimple::RecvSigTerminateMenuCascade(args...); });
    m_CurrentMenu->sigClosingMenu.connect([this](auto const([this](auto const &...args) {
        ComboBoxSimple::RecvClosingMenuSignal(args...);
    })... args) { ComboBoxSimple::RecvClosingMenuSignal(args...); });
}

ComboBoxSimple::~ComboBoxSimple()
{
    m_CurrentMenu->UnParentObject();
    m_CurrentMenu->
}

Area *ComboBoxSimple::FindAreaUnderMouse(const Point2D<float> &mouse_position,
                                         NuxEventType event_type)
{
    bool mouse_inside = TestMousePointerInclusionFilterMouseWheel(mouse_position, event_type);

    if (mouse_inside == false)
        return nullptr;

    if (_combo_box_opening_area->TestMousePointerInclusion(mouse_position, event_type))
        return _combo_box_opening_area;
    if (_combo_box_area->TestMousePointerInclusion(mouse_position, event_type))
        return _combo_box_area;

    if ((event_type == NUX_MOUSE_WHEEL) && (!AcceptMouseWheelEvent()))
        return nullptr;
    return this;
}

void ComboBoxSimple::MoveSelectionUp()
{
    int current_index = GetSelectionIndex();
    SetSelectionIndex(current_index - 1);
}

void ComboBoxSimple::MoveSelectionDown()
{
    int current_index = GetSelectionIndex();
    SetSelectionIndex(current_index + 1);
}

ActionItem *ComboBoxSimple::AddItem(const char *label, int Uservalue)
{
    if (m_CurrentMenu->GetNumItem() == 0) {

        m_SelectedAction = m_CurrentMenu->AddAction(label, Uservalue);
        _combo_box_area->SetBaseString(m_SelectedAction->GetLabel());

        _pango_static_text->SetText(m_SelectedAction->GetLabel());

        return m_SelectedAction;
    } else {
        return m_CurrentMenu->AddAction(label, Uservalue);
    }
}

void ComboBoxSimple::RemoveItem(ActionItem *item) {}

void ComboBoxSimple::RemoveAllItem() { m_CurrentMenu->RemoveAllItem(); }

void ComboBoxSimple::RecvMouseDown(int x, int y, unsigned long button_flags,
                                   unsigned long key_flags)
{
    if (m_MenuIsActive == false) {

        m_MenuIsActive  = true;
        m_IsOpeningMenu = true;

        Rect geo = m_CurrentMenu->GetGeometry();
        geo.SetX(_combo_box_area->GetAbsoluteX());
        geo.SetY(_combo_box_area->GetAbsoluteY() + _combo_box_area->GetBaseHeight());
        geo.SetWidth(_combo_box_area->GetBaseWidth());

        m_CurrentMenu->SetGeometry(geo);
        m_CurrentMenu->ComputeContentSize();
        m_CurrentMenu->StartMenu(
            _combo_box_area->GetAbsoluteX(),
            _combo_box_area->GetAbsoluteY() + _combo_box_area->GetBaseHeight(), 0, 0);
    } else {

        m_IsOpeningMenu = false;
    }
}

void ComboBoxSimple::RecvMouseUp(int x, int y, unsigned long button_flags, unsigned long key_flags)
{
    if (m_MenuIsActive) {
        if (_combo_box_area->IsMouseInside() || _combo_box_opening_area->IsMouseInside()) {
            if (m_IsOpeningMenu == false) {

                m_CurrentMenu->StopMenu(0, 0);
                m_MenuIsActive = false;
            } else {

                m_IsOpeningMenu = false;
                m_MenuIsActive  = true;
            }
        } else {
            bool hit_inside_a_menu = false;
            bool b = m_CurrentMenu->TestMouseUp(x, y, button_flags, key_flags, hit_inside_a_menu);

            if (b || (hit_inside_a_menu == false)) {
                RecvSigTerminateMenuCascade();
                m_MenuIsActive = false;
            }
        }
    }
}

void ComboBoxSimple::RecvSigActionTriggered(MenuPage *menu, ActionItem *action)
{
    m_MenuIsActive = false;
    m_CurrentMenu->StopMenu();

    m_SelectedAction = action;
    _combo_box_area->SetBaseString(m_SelectedAction->GetLabel());
    m_IsOpeningMenu = false;

    _pango_static_text->SetText(m_SelectedAction->GetLabel());

    sigTriggered.emit(this);
    sigActionTriggered.emit(m_SelectedAction);
}

void ComboBoxSimple::RecvSigActionTriggered2(TableCtrl *table, TableItem *item, unsigned int row,
                                             unsigned int column)
{
    m_MenuIsActive = false;
    m_CurrentMenu->StopMenu();
    m_IsOpeningMenu = false;
}

void ComboBoxSimple::RecvSigTerminateMenuCascade()
{

    m_CurrentMenu->StopMenu();
    m_IsOpeningMenu = false;
}

void ComboBoxSimple::RecvClosingMenuSignal(MenuPage *menu_page)
{
    nuxAssert(menu_page == m_CurrentMenu);
    m_IsOpeningMenu = false;
    m_MenuIsActive  = false;

    if (!_combo_box_area->TestMousePointerInclusion(
            nux::GraphicsEngine::GetWindowCompositor().GetMousePosition(), NUX_NO_EVENT)) {
        _combo_box_area->mouse_in_ = false;
    }

    if (!_combo_box_opening_area->TestMousePointerInclusion(
            nux::GraphicsEngine::GetWindowCompositor().GetMousePosition(), NUX_NO_EVENT)) {
        _combo_box_opening_area->mouse_in_ = false;
    }
}

void ComboBoxSimple::RecvGeometryChanged(Area *area, Rect &geo) {}

const char *ComboBoxSimple::GetSelectionLabel() const
{
    if (m_SelectedAction)
        return m_SelectedAction->GetLabel();

    return 0;
}

int ComboBoxSimple::GetSelectionUserValue() const
{
    if (m_SelectedAction)
        return m_SelectedAction->GetUserValue();

    return 0;
}

int ComboBoxSimple::GetNumItem() const { return m_CurrentMenu->GetNumItem(); }

ActionItem *ComboBoxSimple::GetItem(int index) const
{ return m_CurrentMenu->GetActionItem(index); }

int ComboBoxSimple::GetSelectionIndex() const
{
    if (m_SelectedAction)
        return m_CurrentMenu->GetActionItemIndex(m_SelectedAction);

    return -1;
}

void ComboBoxSimple::SetSelectionIndex(int index)
{
    if ((index >= 0) && (index < m_CurrentMenu->GetNumItem())) {
        m_SelectedAction = m_CurrentMenu->GetActionItem(index);
        _combo_box_area->SetBaseString(m_SelectedAction->GetLabel());

        _pango_static_text->SetText(m_SelectedAction->GetLabel());

    } else if (m_CurrentMenu->GetNumItem() > 0) {

        m_SelectedAction = m_CurrentMenu->GetActionItem(0);
        _combo_box_area->SetBaseString(m_SelectedAction->GetLabel());

        _pango_static_text->SetText(m_SelectedAction->GetLabel());

    } else {
        m_SelectedAction = 0;
    }
}

}
