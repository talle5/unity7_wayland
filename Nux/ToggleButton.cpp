

#include "ToggleButton.h"
#include "Button.h"
#include <string>

namespace nux
{
ToggleButton::ToggleButton(TextureArea *image) : Button(image)
{ persistent_active_state_ = true; }

ToggleButton::ToggleButton(const std::string label) : Button(label)
{ persistent_active_state_ = true; }

ToggleButton::ToggleButton(const std::string label, TextureArea *image)
    : Button(label, image)
{ persistent_active_state_ = true; }

ToggleButton::ToggleButton())
  : Button()
  {
    persistent_active_state_ = true;
  }

ToggleButton::~ToggleButton() {}
}
