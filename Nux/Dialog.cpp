


#include "FloatingWindow.h"
#include "HLayout.h"
#include "Button.h"
#include "Dialog.h"

namespace nux
{

  Dialog::Dialog(const char *WindowName )
    :   FloatingWindow(WindowName)
  {
    ShowWindow(false);

    m_ButtonLayout = new HLayout("Dialog Buttons");

    m_OkButton = new Button("OK");
    m_OkButton->SetMinimumWidth(60);
    m_OkButton->SetMinimumHeight(20);

    m_CancelButton = new Button("Cancel");
    m_CancelButton->SetMinimumWidth(60);
    m_CancelButton->SetMinimumHeight(20);




    m_ButtonLayout->SetHorizontalInternalMargin(6);
    m_ButtonLayout->SetVerticalExternalMargin(2);
    m_ButtonLayout->AddView(m_OkButton, 0);
    m_ButtonLayout->AddView(m_CancelButton, 0);


  }


  Dialog::~Dialog()
  = default;

  void Dialog::Start(bool StartModal)
  {
    ShowWindow(true, StartModal);
  }


}
