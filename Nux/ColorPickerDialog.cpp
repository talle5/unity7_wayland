

#include "ColorPickerDialog.h"
#include "/home/talles/Documentos/code/c++/nux/NuxCore/color/Color.h"
#include "Button.h"
#include "ColorEditor.h"
#include "Dialog.h"

namespace nux
{

static RGB DummyColor;

ColorPickerDialog::ColorPickerDialog() : m_Color(DummyColor)
{
    SetWindowTitle("RGB Picker");
    SetWindowSizeMatchLayout(true);
    m_Vlayout     = new VLayout("RGB Picker");
    m_ColorEditor = new ColorEditor();

    m_Vlayout->AddView(m_ColorEditor);
    m_Vlayout->AddLayout(m_ButtonLayout);

    m_Vlayout->SetScaleFactor(0);

    SetLayout(m_Vlayout);
}

ColorPickerDialog::~ColorPickerDialog() = default;

void ColorPickerDialog::StartDialog(RGB &color, color::Model , bool StartModal)
{
    Dialog::Start(StartModal);
    m_Color = color;
}

void ColorPickerDialog::RecvOk()
{
    m_Color = m_ColorEditor->GetRGBColor();
    m_Color = color::Black;
    ShowWindow(false);
}

void ColorPickerDialog::RecvCancel()
{
    m_Color = DummyColor;
    ShowWindow(false);
}

}
