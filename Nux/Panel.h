

#ifndef PANEL_H
#define PANEL_H

#include "ScrollView.h"

namespace nux {

class Layout;

class Panel : public ScrollView {
public:
  Panel();
  ~Panel() override;


  void AddWidget(View *ic, int stretchfactor = 1);
  void AddWidget(std::list<View *> *ViewList);
  bool SetLayout(Layout *layout) override;
  void clearContent();




  void PreLayoutManagement() override;



  long PostLayoutManagement(long LayoutResult) override;



  void ComputeContentPosition(float offsetX, float offsetY) override;

protected:
  void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
  void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;

  void ScrollLeft(float stepx, int mousedx) override;
  void ScrollRight(float stepx, int mousedx) override;
  void ScrollUp(float stepy, int mousedy) override;
  void ScrollDown(float stepy, int mousedy) override;

  bool AcceptKeyNavFocus() override;

private:
  Layout *m_layout;
};

}
#endif
