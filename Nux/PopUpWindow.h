


#ifndef POPUPWINDOW_H
#define POPUPWINDOW_H

#include "FloatingWindow.h"

namespace nux
{

  class Layout;




  class PopUpWindow : public FloatingWindow
  {
  public:
      PopUpWindow()
      {

          EnableTitleBar(false);
          ShowWindow(false);
          SetTopBorder(0);
          SetBorder(0);
          SetWindowSizeMatchLayout(true);
          SetMinimumSize(20, 20);
      }


      ~PopUpWindow()
      {

      }

      void Show()
      {

          ShowWindow(true);
      }

      void Hide()
      {
          ShowWindow(false);
      }
  };


}

#endif

