

#ifndef COMBOBOX_LOGIC_H
#define COMBOBOX_LOGIC_H

#include "AbstractComboBox.h"
#include "ActionItem.h"

namespace nux {

class MenuPage;
class ActionItem;
class TableItem;
class TableCtrl;

class ComboBoxSimple : public AbstractComboBox {
public:
  ComboBoxSimple(
      );
  ~ComboBoxSimple() override;






public:
  ActionItem *AddItem(const char *label, int Uservalue = 0);
  void RemoveItem(ActionItem *item);
  void RemoveAllItem();


  void OnMouseDown(int x, int y, unsigned long button_flags,
                   unsigned long key_flags);
  void OnMouseUp(int x, int y, unsigned long button_flags,
                 unsigned long key_flags);
  void OnPopupStop();


  void RecvMouseDown(int x, int y, unsigned long button_flags,
                     unsigned long key_flags);
  void RecvMouseUp(int x, int y, unsigned long button_flags,
                   unsigned long key_flags);
  void RecvSigActionTriggered(MenuPage *, ActionItem *);
  void RecvSigActionTriggered2(TableCtrl *table, TableItem *item,
                               unsigned int row, unsigned int column);
  void RecvSigTerminateMenuCascade();
  void RecvGeometryChanged(Area *area, Geometry &geo);

  [[nodiscard]] const char *GetSelectionLabel() const;
  [[nodiscard]] int GetSelectionUserValue() const;
  [[nodiscard]] int GetNumItem() const;
  [[nodiscard]] ActionItem *GetItem(int index) const;
  [[nodiscard]] int GetSelectionIndex() const;
  void SetSelectionIndex(int index);



  void MoveSelectionUp();
  void MoveSelectionDown();

  MenuPage *GetMenuPage() { return m_CurrentMenu; }

  sigc::signal<void, ComboBoxSimple *> sigTriggered;
  sigc::signal<void, ActionItem *> sigActionTriggered;

protected:
  virtual Area *FindAreaUnderMouse(const Point2D<float> &mouse_position,
                                   NuxEventType event_type);

  void RecvClosingMenuSignal(MenuPage *menu_page);

  MenuPage *m_CurrentMenu;
  ActionItem *m_SelectedAction;
};

}

#endif
