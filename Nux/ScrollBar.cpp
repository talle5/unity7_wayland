

namespace nux
{

  ScrollBar::ScrollBar())
    :   View()
  {
      m_visible              = 1;
      m_ScrollUnit           = 5;
      visibility_percentage_ = 0.0f;
  }

  ScrollBar::~ScrollBar() {}

  void ScrollBar::SetScrollUnit(int unit)
  {
      nuxAssert(unit > 0);
      m_ScrollUnit = unit;

      if (m_ScrollUnit <= 0)
          m_ScrollUnit = 5;
  }

  int ScrollBar::GetScrollUnit() const { return m_ScrollUnit; }

  bool ScrollBar::AcceptKeyNavFocus() { return false; }

  }
