

#ifndef VSCROLLBAR_H
#define VSCROLLBAR_H

#include "ScrollBar.h"
#include "TimerProc.h"

namespace nux {
class VLayout;

class VScrollBar : public ScrollBar {
public:
  VScrollBar();
  ~VScrollBar();

  virtual Area *FindAreaUnderMouse(const Point2D<float> &mouse_position,
                                   NuxEventType event_type);
  void DrawDownTriangle(GraphicsEngine &graphics_engine, int width, int height,
                        const Geometry &geo, BasePainter &painter);
  void DrawUpTriangle(GraphicsEngine &graphics_engine, int width, int height,
                      const Geometry &geo, BasePainter &painter);

  virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw);

private:
  virtual void DrawContent(GraphicsEngine & ,
                           bool ) {};

  void VScrollBarHandler(void *v);
  void ScrollDown(void *v);
  void ScrollUp(void *v);
  void TrackUp(void *v);
  void TrackDown(void *v);

public:
  void SetContainerSize(int x, int y, int w, int h);
  void SetContentSize(int x, int y, int w, int h);
  void SetContentOffset(float dx, float dy);
  void ComputeScrolling();




  void SetValue(float value);
  void SetParameterName(const char *parameter_name);



  void RecvStartScrollDown(int x, int y, unsigned long button_flags,
                           unsigned long key_flags);
  void RecvStartScrollUp(int x, int y, unsigned long button_flags,
                         unsigned long key_flags);
  void RecvEndScrollDown(int x, int y, unsigned long button_flags,
                         unsigned long key_flags);
  void RecvEndScrollUp(int x, int y, unsigned long button_flags,
                       unsigned long key_flags);

  void RecvTrackMouseDown(int x, int y, unsigned long button_flags,
                          unsigned long key_flags);
  void RecvTrackMouseUp(int x, int y, unsigned long button_flags,
                        unsigned long key_flags);
  void RecvTrackMouseDrag(int x, int y, int dx, int dy,
                          unsigned long button_flags, unsigned long key_flags);

  void OnSliderMouseDown(int x, int y, unsigned long button_flags,
                         unsigned long key_flags);
  void OnSliderMouseUp(int x, int y, unsigned long button_flags,
                       unsigned long key_flags);
  void OnSliderMouseDrag(int x, int y, int dx, int dy,
                         unsigned long button_flags, unsigned long key_flags);




  sigc::signal<void()> sigClick;
  sigc::signal<void(float(int))> OnScrollUp;
  sigc::signal<void(float(int))> OnScrollDown;
  sigc::signal<void()> sigVScrollBarSliderMouseDown;

  bool b_MouseDownTimer;
  bool b_MouseUpTimer;
  float m_color_factor;

protected:


  virtual long PostLayoutManagement(long LayoutResult);

  bool AtMinimum();
  bool AtMaximum();

  VLayout *vlayout;
  BasicView *_slider;
  BasicView *_scroll_up_button;
  BasicView *_scroll_down_button;
  BasicView *_track;

  int content_width_;
  int content_height_;
  float content_offset_x_;
  float content_offset_y_;

  int container_width_;
  int container_height_;

  int m_TrackWidth;
  int m_TrackHeight;

  int m_SlideBarOffsetX;
  int m_SlideBarOffsetY;

  float stepX;
  float stepY;

  int m_SliderDragPositionX;
  int m_SliderDragPositionY;

  TimerFunctor *callback;
  TimerFunctor *up_callback;
  TimerFunctor *down_callback;
  TimerFunctor *trackup_callback;
  TimerFunctor *trackdown_callback;
  TimerHandle m_UpTimerHandler;
  TimerHandle m_DownTimerHandler;
  TimerHandle m_TrackUpTimerHandler;
  TimerHandle m_TrackDownTimerHandler;

  Point2D<float> m_TrackMouseCoord;
  friend class VLayout;
  friend class ScrollView;
};

}

#endif
