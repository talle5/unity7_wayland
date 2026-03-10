

#ifndef TOGGLEBUTTON_H
#define TOGGLEBUTTON_H
#include "Button.h"

namespace nux {
class HLayout;



class ToggleButton : public Button {
public:
  ToggleButton(TextureArea *image,
               );
  ToggleButton(const std::string label,
               );
  ToggleButton(const std::string label, TextureArea *image,
               );
  ToggleButton();
  ~ToggleButton() override;
};

}

#endif
