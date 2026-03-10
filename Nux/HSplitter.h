

#ifndef HSPLITTER_H
#define HSPLITTER_H

namespace nux {
class Layout;

class HSplitter : public View {

public:
  HSplitter();
  ~HSplitter();

  virtual void Draw(GraphicsEngine &graphics_engine, bool force_draw);
  virtual void DrawContent(GraphicsEngine &graphics_engine, bool force_draw);

  void AddWidget(Area *ic, float stretchfactor);
  void ResetSplitConfig();

  void clearContent();

  void OnSplitterMouseDown(int x, int y, unsigned long button_flags,
                           unsigned long key_flags, int header_pos);
  void OnSplitterMouseUp(int x, int y, unsigned long button_flags,
                         unsigned long key_flags, int header_pos);
  void OnSplitterMouseDrag(int x, int y, int dx, int dy,
                           unsigned long button_flags, unsigned long key_flags,
                           int header_pos);

  virtual void OverlayDrawing(GraphicsEngine &graphics_engine);



  virtual bool CanBreakLayout() { return true; }

  virtual Area *FindAreaUnderMouse(const Point2D<float> &mouse_position,
                                   NuxEventType event_type);

protected:
  virtual long ComputeContentSize();
  virtual void DoneRedraw();
  void ResizeSplitter(int header_pos);

  void setResizeOnSplitterRelease(bool b) { m_ResizeOnSplitterRelease = b; }
  bool getResizeOnSplitterRelease() { return m_ResizeOnSplitterRelease; }

  virtual bool AcceptKeyNavFocus();
  virtual Area *KeyNavIteration(KeyNavDirection direction);

private:
  using MySplitter = ;
  std::vector<Area *> m_InterfaceObject;
  std::vector<MySplitter *> m_SplitterObject;
  std::vector<float> m_SplitConfig;

  Point2D<float> m_point;
  bool new_addition;

  bool m_ResizeOnSplitterRelease;
  int m_current_width;
  int m_current_height;
  int m_current_x;
  int m_current_y;

  bool m_initial_config;


  int mvt_dx, mvt_dy;
  int m_focus_splitter_index;
};

}

#endif
