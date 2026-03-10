

namespace nux
{

  SpinBox_Logic::SpinBox_Logic())
    :   View()
    ,   m_UpTimerHandler(0)
    ,   m_DownTimerHandler(0)
  {
      m_SpinnerUpBtn   = new BasicView();
      m_SpinnerDownBtn = new BasicView();
      m_EditLine       = new EditTextBox("");


      m_EditLine->SetSuffix("");
      m_EditLine->SetPrefix("");


      m_SpinnerUpBtn->mouse_down.connect(sigc::mem_fun(this, &SpinBox_Logic::RecvIncrement));
      m_SpinnerUpBtn->mouse_double_click.connect(
          sigc::mem_fun(this, &SpinBox_Logic::RecvIncrement));
      m_SpinnerUpBtn->mouse_up.connect(sigc::mem_fun(this, &SpinBox_Logic::RecvSpinnerMouseUp));
      m_SpinnerUpBtn->mouse_click.connect(sigc::mem_fun(this, &SpinBox_Logic::RecvSpinnerMouseUp));
      m_SpinnerUpBtn->mouse_enter.connect(sigc::mem_fun(this, &SpinBox_Logic::RecvMouseEnter));
      m_SpinnerUpBtn->mouse_leave.connect(sigc::mem_fun(this, &SpinBox_Logic::RecvMouseLeave));

      m_SpinnerDownBtn->mouse_down.connect(sigc::mem_fun(this, &SpinBox_Logic::RecvDecrement));
      m_SpinnerDownBtn->mouse_double_click.connect(
          sigc::mem_fun(this, &SpinBox_Logic::RecvDecrement));
      m_SpinnerDownBtn->mouse_up.connect(sigc::mem_fun(this, &SpinBox_Logic::RecvSpinnerMouseUp));
      m_SpinnerDownBtn->mouse_click.connect(
          sigc::mem_fun(this, &SpinBox_Logic::RecvSpinnerMouseUp));
      m_SpinnerDownBtn->mouse_enter.connect(sigc::mem_fun(this, &SpinBox_Logic::RecvMouseEnter));
      m_SpinnerDownBtn->mouse_leave.connect(sigc::mem_fun(this, &SpinBox_Logic::RecvMouseLeave));

      m_EditLine->sigValidateEntry.connect(sigc::mem_fun(this, &SpinBox_Logic::RecvValidateEntry));
      m_EditLine->sigStartKeyboardFocus.connect(
          sigc::mem_fun(this, &SpinBox_Logic::RecvStartKeyboardFocus));
      m_EditLine->sigEndKeyboardFocus.connect(
          sigc::mem_fun(this, &SpinBox_Logic::RecvEndKeyboardFocus));
      m_EditLine->sigEscapeKeyboardFocus.connect(
          sigc::mem_fun(this, &SpinBox_Logic::RecvEscapeKeyboardFocus));
      m_EditLine->sigEditChange.connect(sigc::mem_fun(this, &SpinBox_Logic::RecvEditChange));
      m_EditLine->mouse_enter.connect(sigc::mem_fun(this, &SpinBox_Logic::RecvMouseEnter));
      m_EditLine->mouse_leave.connect(sigc::mem_fun(this, &SpinBox_Logic::RecvMouseLeave));

      m_UpTimerCallback = new TimerFunctor;
      m_UpTimerCallback->tick.connect(sigc::mem_fun(this, &SpinBox_Logic::TimerSpinUpBtn));
      m_DownTimerCallback = new TimerFunctor;
      m_DownTimerCallback->tick.connect(sigc::mem_fun(this, &SpinBox_Logic::TimerSpinDownBtn));
  }

  SpinBox_Logic::~SpinBox_Logic()
  {
      delete m_UpTimerCallback;
      delete m_DownTimerCallback;



  }

  void SpinBox_Logic::RecvIncrement(int , int , unsigned long ,
                                    unsigned long )
  { TimerSpinUpBtn(0); }

  void SpinBox_Logic::RecvSpinnerMouseUp(int , int ,
                                         unsigned long ,
                                         unsigned long )
  {
      if (m_UpTimerHandler.IsValid()) {
          GetTimer().RemoveTimerHandler(m_UpTimerHandler);
          m_UpTimerHandler = 0;
      }

      if (m_DownTimerHandler.IsValid()) {
          GetTimer().RemoveTimerHandler(m_DownTimerHandler);
          m_DownTimerHandler = 0;
      }
  }

  void SpinBox_Logic::RecvDecrement(int , int , unsigned long ,
                                    unsigned long )
  { TimerSpinDownBtn(0); }

  void SpinBox_Logic::TimerSpinUpBtn(void * ) { ImplementIncrementBtn(); }

  void SpinBox_Logic::TimerSpinDownBtn(void * ) { ImplementDecrementBtn(); }

  void SpinBox_Logic::RecvStartKeyboardFocus(EditTextBox * ) {}

  void SpinBox_Logic::RecvEndKeyboardFocus(EditTextBox * ) {}

  void SpinBox_Logic::RecvEscapeKeyboardFocus(EditTextBox * ) {}

  void SpinBox_Logic::RecvMouseEnter(int , int , unsigned long ,
                                     unsigned long )
  {
  }

  void SpinBox_Logic::RecvMouseLeave(int , int , unsigned long ,
                                     unsigned long )
  {
  }

  void SpinBox_Logic::RecvMouseMove(int , int , unsigned long ,
                                    unsigned long )
  {
  }

  void SpinBox_Logic::RecvMouseDrag(int , int , int , int ,
                                    unsigned long ,
                                    unsigned long )
  {
  }

  void SpinBox_Logic::RecvEditChange(EditTextBox * ) {}

  void SpinBox_Logic::RecvValidateEntry(EditTextBox * )
  {
      ImplementValidateEntry();




















  }

  }
