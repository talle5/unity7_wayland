

#ifndef SPINBOX_LOGIC_H
#define SPINBOX_LOGIC_H

#include "EditTextBox.h"
#include "View.h"

namespace nux {

class SpinBox_Logic : public View {
public:
  SpinBox_Logic(
      );
  ~SpinBox_Logic() override;

  void Draw(GraphicsEngine &graphics_engine, bool force_draw) override = 0;
  void DrawContent(GraphicsEngine &graphics_engine,
                           bool force_draw) override = 0;


  void RecvMouseMove(int x, int y, unsigned long button_flags,
                     unsigned long key_flags);
  void RecvIncrement(int x, int y, unsigned long button_flags,
                     unsigned long key_flags);
  void RecvDecrement(int x, int y, unsigned long button_flags,
                     unsigned long key_flags);
  void TimerSpinUpBtn(void *v);
  void TimerSpinDownBtn(void *v);
  void RecvMouseDrag(int x, int y, int dx, int dy, unsigned long button_flags,
                     unsigned long key_flags);
  void RecvMouseEnter(int x, int y, unsigned long button_flags,
                      unsigned long key_flags);
  void RecvMouseLeave(int x, int y, unsigned long button_flags,
                      unsigned long key_flags);

  void RecvSpinnerMouseUp(int x, int y, unsigned long button_flags,
                          unsigned long key_flags);
  void RecvStartKeyboardFocus(EditTextBox *textbox);
  void RecvEndKeyboardFocus(EditTextBox *textbox);
  void RecvEscapeKeyboardFocus(EditTextBox *textbox);
  void RecvEditChange(EditTextBox *textbox);
  void RecvValidateEntry(EditTextBox *textbox);

  virtual void ImplementIncrementBtn() = 0;
  virtual void ImplementDecrementBtn() = 0;
  virtual void ImplementValidateEntry() = 0;


  sigc::signal<void()> sigClick;
  sigc::signal<void()> sigIncrement;
  sigc::signal<void()> sigDecrement;
  sigc::signal<void()> sigValueChanged;
  sigc::signal<void(int)> sigIntValueChanged;

protected:
  EditTextBox *m_EditLine;
  BasicView *m_SpinnerUpBtn;
  BasicView *m_SpinnerDownBtn;

  TimerFunctor *m_UpTimerCallback;
  TimerFunctor *m_DownTimerCallback;
  TimerHandle m_UpTimerHandler;
  TimerHandle m_DownTimerHandler;
};

}

#endif
