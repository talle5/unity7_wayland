

#include "MouseAreaCtrl.h"

namespace nux {

MouseAreaCtrl::MouseAreaCtrl()) : View() {

  m_vlayout = new VLayout();
  m_Area = new BasicView();


  m_Area->mouse_down.connect([this](auto const([this](auto const&... args) { MouseAreaCtrl::MouseDown(args...); })... args) { MouseAreaCtrl::MouseDown(args...); });
  m_Area->mouse_up.connect([this](auto const([this](auto const&... args) { MouseAreaCtrl::MouseUp(args...); })... args) { MouseAreaCtrl::MouseUp(args...); });
  m_Area->mouse_drag.connect([this](auto const([this](auto const&... args) { MouseAreaCtrl::MouseDrag(args...); })... args) { MouseAreaCtrl::MouseDrag(args...); });


  m_Area->SetMinimumSize(100, 100);
  m_Area->SetGeometry(Geometry(0, 0, 200, 400));

  m_vlayout->AddView(m_Area, 1);
  m_vlayout->SetVerticalExternalMargin(6);
  m_vlayout->SetHorizontalExternalMargin(6);
  SetCompositionLayout(m_vlayout);
}

MouseAreaCtrl::~MouseAreaCtrl() {}

void MouseAreaCtrl::Draw(GraphicsEngine &graphics_engine, bool force_draw) {
  Geometry base = GetGeometry();
  GetPainter().PaintShape(graphics_engine, base,
                          RGB(COLOR_BACKGROUND_SECONDARY),
                          eSHAPE_CORNER_ROUND10);

  sigDraw.emit(force_draw);
}

void MouseAreaCtrl::DrawContent(GraphicsEngine & ,
                                bool force_draw) {
  sigDraw.emit(force_draw);
}

int MouseAreaCtrl::getAreaPosX() { return m_Area->GetBaseX(); }
int MouseAreaCtrl::getAreaPosY() { return m_Area->GetBaseY(); }
int MouseAreaCtrl::getAreaWidth() { return m_Area->GetBaseWidth(); }
int MouseAreaCtrl::getAreaHeight() { return m_Area->GetBaseHeight(); }




void MouseAreaCtrl::MouseDown(int x, int y, unsigned long button_flags,
                              unsigned long ) {
  sigMouseDown.emit(x, y, button_flags);
}
void MouseAreaCtrl::MouseUp(int x, int y, unsigned long button_flags,
                            unsigned long ) {
  sigMouseUp.emit(x, y, button_flags);
}
void MouseAreaCtrl::MouseDrag(int x, int y, int dx, int dy,
                              unsigned long button_flags,
                              unsigned long ) {
  sigMouseDrag.emit(x, y, dx, dy, button_flags);
}

}
