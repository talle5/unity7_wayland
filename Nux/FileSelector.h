

#ifndef FILE_SELECTOR_H
#define FILE_SELECTOR_H

#include "View.h"

namespace nux {

class Button;
class EditTextBox;

class FileSelector : public View {
public:
  FileSelector();
  ~FileSelector() override;

  void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
  void DrawContent(GraphicsEngine &graphics_engine, bool force_draw) override;





  void RecvMouseEnter(int x, int y, unsigned long button_flags,
                      unsigned long key_flags);
  void RecvMouseLeave(int x, int y, unsigned long button_flags,
                      unsigned long key_flags);
  void RecvOpenButtonClick(int x, int y, unsigned long button_flags,
                           unsigned long key_flags);
  sigc::signal<void()> sigClick;

private:
  EditTextBox *m_FileEditTextBox;
  InputArea *m_OpenButton;
  HLayout *m_hlayout;
  IOpenGLBaseTexture *m_Texture;
};

}

#endif
