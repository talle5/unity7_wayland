

#ifndef CHECKBOX_H
#define CHECKBOX_H

#include "AbstractCheckedButton.h"

namespace nux {
class HLayout;
class InputArea;
class StaticText;



class CheckBox : public AbstractCheckedButton {
public:
  CheckBox(const std::string &str, bool state = false,
           );
  ~CheckBox() override;


  sigc::signal<void, CheckBox *> click;



  sigc::signal<void, CheckBox *> state_change;



  void Activate() override;



  void Deactivate() override;

protected:
  void Draw(GraphicsEngine &graphics_engine, bool force_draw) override;
  void RecvClick(int x, int y, unsigned long button_flags,
                         unsigned long key_flags) override;

private:


  void SetMinimumHeight(int h) override {};



  void SetMaximumHeight(int h) override {};
};

}

#endif
