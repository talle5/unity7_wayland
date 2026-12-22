

#ifndef ABSTRACTCOMBOBOX_H
#define ABSTRACTCOMBOBOX_H
#include "BasicView.h"
#include "View.h"
#include "../NuxCore/color/Color.h"

namespace nux {
class GraphicsEngine;
class StaticText;
class HLayout;

class AbstractComboBox : public View {
public:
  AbstractComboBox(
      );
  ~AbstractComboBox() override;

  void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
  void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;

  void RecvMouseEnter(int x, int y, unsigned long button_flags,
                      unsigned long key_flags);
  void RecvMouseLeave(int x, int y, unsigned long button_flags,
                      unsigned long key_flags);

  StaticText *GetStaticText() { return _pango_static_text; }

protected:
  HLayout *m_hlayout;
  BasicView *_combo_box_area;
  BasicView *_combo_box_opening_area;
  StaticText *_pango_static_text;
  bool m_MenuIsActive;
  bool m_IsOpeningMenu;

  static RGB m_sCOMBO_COLOR;
  static RGB m_sCOMBO_BUTTON_COLOR;
  static RGB m_sCOMBO_MOUSEOVER_COLOR;
};

}

#endif
