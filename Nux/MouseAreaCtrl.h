

#ifndef MOUSEAREACTRL_H
#define MOUSEAREACTRL_H

#include "EditTextBox.h"
#include "HLayout.h"
#include "Layout.h"
#include "VLayout.h"

namespace nux {


class MouseAreaCtrl : public View {
public:
  MouseAreaCtrl(
      );
  ~MouseAreaCtrl();

  virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw);
  virtual void DrawContent(GraphicsEngine &graphics_engine, bool force_draw);

  int getAreaPosY();
  int getAreaPosX();
  int getAreaWidth();
  int getAreaHeight();




  void MouseDown(int x, int y, unsigned long button_flags,
                 unsigned long key_flags);
  void MouseUp(int x, int y, unsigned long button_flags,
               unsigned long key_flags);
  void MouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                 unsigned long key_flags);




  sigc::signal<void(int(int(long)))> sigMouseDown;
  sigc::signal<void(int(int(long)))> sigMouseUp;
  sigc::signal<void(int(int(int(int(long)))))> sigMouseDrag;
  sigc::signal<void(bool)> sigDraw;

private:
  VLayout *m_vlayout;
  BasicView *m_Area;

public:
  virtual void SetGeometry(const Geometry &geo) {
    Area::SetGeometry(geo);
    ComputeContentSize();
  }
};

}

#endif
