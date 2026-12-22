


#include "Validator.h"
#include <string>
#include "HexRegExpValidator.h"

namespace nux
{

  HexRegExpValidator::HexRegExpValidator(int Minimum, int Maximum)
    :   m_Minimum(Minimum)
    ,   m_Maximum(Maximum)
  {
    _regexp_str = "^(0[xX])*[0-9a-fA-F]+$";

    InitRegExp();

    if (m_Minimum > m_Maximum)
    {
      int temp = m_Minimum;
      m_Minimum = m_Maximum;
      m_Maximum = temp;
    }
  }

  HexRegExpValidator::HexRegExpValidator(const HexRegExpValidator &copy)
  {
    m_Minimum   = copy.m_Minimum;
    m_Maximum   = copy.m_Maximum;
    _regexp_str = copy._regexp_str;
    InitRegExp();
  }

  HexRegExpValidator &HexRegExpValidator::operator= (const HexRegExpValidator &rhs)
  {
    if (&rhs != this)
    {
      m_Minimum   = rhs.m_Minimum;
      m_Maximum   = rhs.m_Maximum;
      _regexp_str = rhs._regexp_str;
      InitRegExp();
    }

    return *this;
  }

  HexRegExpValidator::~HexRegExpValidator()
  = default;

  Validator *HexRegExpValidator::Clone()  const
  {
    return new HexRegExpValidator(*this);
  }

  void HexRegExpValidator::SetMinimum(int value)
  {
    m_Minimum = value;

    if (m_Minimum > m_Maximum)
    {
      int temp = m_Minimum;
      m_Minimum = m_Maximum;
      m_Maximum = temp;
    }
  }

  int HexRegExpValidator::GetMinimum() const
  {
    return m_Minimum;
  }

  void HexRegExpValidator::SetMaximum(int value)
  {
    m_Maximum = value;

    if (m_Minimum > m_Maximum)
    {
      int temp = m_Minimum;
      m_Minimum = m_Maximum;
      m_Maximum = temp;
    }
  }

  int HexRegExpValidator::GetMaximum() const
  {
    return m_Maximum;
  }

  int HexRegExpValidator::GetClampedValue(int i) const
  {
    if (i < m_Minimum)
      return m_Minimum;

    if (i > m_Maximum)
      return m_Maximum;

    return i;
  }

  void HexRegExpValidator::Alternative(const char * )
  {
  }

  std::string HexRegExpValidator::ToString(int i)
  {
    return std::to_string(static_cast<long long>(i));
  }

  int HexRegExpValidator::ToInteger(const char *str)
  {
    if (Validate(str) == Acceptable)
      return HexCharToInteger(str);
    else
      return 0;
  }

}
