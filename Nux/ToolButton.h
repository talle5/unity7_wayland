

#ifndef TOOLBUTTON_H
#define TOOLBUTTON_H

#include "ActionItem.h"

namespace nux {

class HLayout;
class ActionItem;

class ToolButton : public View {
public:
  ToolButton(const char *BitmapFilename = nullptr
             );

  ~ToolButton() override;

  void SetAction(ActionItem *action);
  void SetState(bool b);
  void SetBitmap(const IOpenGLBaseTexture *Texture);

  void EmitClick(int x, int y, unsigned long button_flags,
                 unsigned long key_flags);

  void RecvMouseDoubleClick(int x, int y, unsigned long button_flags,
                            unsigned long key_flags);
  void RecvMouseDown(int x, int y, unsigned long button_flags,
                     unsigned long key_flags);
  void RecvMouseUp(int x, int y, unsigned long button_flags,
                   unsigned long key_flags);
  void RecvMouseEnter(int x, int y, unsigned long button_flags,
                      unsigned long key_flags);
  void RecvMouseLeave(int x, int y, unsigned long button_flags,
                      unsigned long key_flags);

  sigc::signal<void()> sigClick;

protected:
  void Draw(GraphicsEngine &GfxContext, bool force_draw) override;
  void DrawContent(GraphicsEngine &GfxContext, bool force_draw) override;

private:
  ActionItem *m_ActionItem{0};
  IOpenGLBaseTexture *m_Texture;
};

}

#endif
