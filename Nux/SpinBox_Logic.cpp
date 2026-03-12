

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


      m_SpinnerUpBtn->mouse_down.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::RecvIncrement(args...); })... args) { SpinBox_Logic::RecvIncrement(args...); });
      m_SpinnerUpBtn->mouse_double_click.connect(
          [this](auto const([this](auto const&... args) { SpinBox_Logic::RecvIncrement(args...); })... args) { SpinBox_Logic::RecvIncrement(args...); });
      m_SpinnerUpBtn->mouse_up.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::RecvSpinnerMouseUp(args...); })... args) { SpinBox_Logic::RecvSpinnerMouseUp(args...); });
      m_SpinnerUpBtn->mouse_click.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::RecvSpinnerMouseUp(args...); })... args) { SpinBox_Logic::RecvSpinnerMouseUp(args...); });
      m_SpinnerUpBtn->mouse_enter.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::RecvMouseEnter(args...); })... args) { SpinBox_Logic::RecvMouseEnter(args...); });
      m_SpinnerUpBtn->mouse_leave.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::RecvMouseLeave(args...); })... args) { SpinBox_Logic::RecvMouseLeave(args...); });

      m_SpinnerDownBtn->mouse_down.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::RecvDecrement(args...); })... args) { SpinBox_Logic::RecvDecrement(args...); });
      m_SpinnerDownBtn->mouse_double_click.connect(
          [this](auto const([this](auto const&... args) { SpinBox_Logic::RecvDecrement(args...); })... args) { SpinBox_Logic::RecvDecrement(args...); });
      m_SpinnerDownBtn->mouse_up.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::RecvSpinnerMouseUp(args...); })... args) { SpinBox_Logic::RecvSpinnerMouseUp(args...); });
      m_SpinnerDownBtn->mouse_click.connect(
          [this](auto const([this](auto const&... args) { SpinBox_Logic::RecvSpinnerMouseUp(args...); })... args) { SpinBox_Logic::RecvSpinnerMouseUp(args...); });
      m_SpinnerDownBtn->mouse_enter.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::RecvMouseEnter(args...); })... args) { SpinBox_Logic::RecvMouseEnter(args...); });
      m_SpinnerDownBtn->mouse_leave.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::RecvMouseLeave(args...); })... args) { SpinBox_Logic::RecvMouseLeave(args...); });

      m_EditLine->sigValidateEntry.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::RecvValidateEntry(args...); })... args) { SpinBox_Logic::RecvValidateEntry(args...); });
      m_EditLine->sigStartKeyboardFocus.connect(
          [this](auto const([this](auto const&... args) { SpinBox_Logic::RecvStartKeyboardFocus(args...); })... args) { SpinBox_Logic::RecvStartKeyboardFocus(args...); });
      m_EditLine->sigEndKeyboardFocus.connect(
          [this](auto const([this](auto const&... args) { SpinBox_Logic::RecvEndKeyboardFocus(args...); })... args) { SpinBox_Logic::RecvEndKeyboardFocus(args...); });
      m_EditLine->sigEscapeKeyboardFocus.connect(
          [this](auto const([this](auto const&... args) { SpinBox_Logic::RecvEscapeKeyboardFocus(args...); })... args) { SpinBox_Logic::RecvEscapeKeyboardFocus(args...); });
      m_EditLine->sigEditChange.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::RecvEditChange(args...); })... args) { SpinBox_Logic::RecvEditChange(args...); });
      m_EditLine->mouse_enter.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::RecvMouseEnter(args...); })... args) { SpinBox_Logic::RecvMouseEnter(args...); });
      m_EditLine->mouse_leave.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::RecvMouseLeave(args...); })... args) { SpinBox_Logic::RecvMouseLeave(args...); });

      m_UpTimerCallback = new TimerFunctor;
      m_UpTimerCallback->tick.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::TimerSpinUpBtn(args...); })... args) { SpinBox_Logic::TimerSpinUpBtn(args...); });
      m_DownTimerCallback = new TimerFunctor;
      m_DownTimerCallback->tick.connect([this](auto const([this](auto const&... args) { SpinBox_Logic::TimerSpinDownBtn(args...); })... args) { SpinBox_Logic::TimerSpinDownBtn(args...); });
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
