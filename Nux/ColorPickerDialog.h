

#ifndef COLORPICKERDIALOG_H
#define COLORPICKERDIALOG_H

#include "ColorEditor.h"
#include "Dialog.h"

namespace nux {

class HLayout;
class VLayout;

class ColorPickerDialog : public Dialog {
public:
  ColorPickerDialog();
  ~ColorPickerDialog() override;

  void RecvOk() override;
  void RecvCancel() override;

  void StartDialog(RGB &color, color::Model ColorModel = color::RGB,
                   bool StartModal = false);

private:
  VLayout *m_Vlayout;
  ColorEditor *m_ColorEditor;
  RGB &m_Color;
};

}

#endif
