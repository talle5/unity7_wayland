


#include "Validator.h"
#include "DoubleValidator.h"

#include <sstream>
#include <iomanip>
#include <string>

namespace nux
{

  DoubleValidator::DoubleValidator(double Minimum, double Maximum)
    :   m_Minimum(Minimum)
    ,   m_Maximum(Maximum)
       
  {
    _regexp_str = "^[-+]?[0-9]*\\.?[0-9]+([eE][-+]?[0-9]+)?$";

    InitRegExp();

    if (m_Minimum > m_Maximum)
    {
      double temp = m_Minimum;
      m_Minimum = m_Maximum;
      m_Maximum = temp;
    }
  }

  DoubleValidator::DoubleValidator(const DoubleValidator &copy)
  {
    m_Minimum   = copy.m_Minimum;
    m_Maximum   = copy.m_Maximum;
    _regexp_str = copy._regexp_str;
    InitRegExp();
  }

  DoubleValidator &DoubleValidator::operator= (const DoubleValidator &rhs)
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

  DoubleValidator::~DoubleValidator()
  = default;

  Validator *DoubleValidator::Clone()  const
  {
    return new DoubleValidator(*this);
  }

  void DoubleValidator::SetMinimum(double value)
  {
    m_Minimum = value;

    if (m_Minimum > m_Maximum)
    {
      double temp = m_Minimum;
      m_Minimum = m_Maximum;
      m_Maximum = temp;
    }
  }

  double DoubleValidator::GetMinimum() const
  {
    return m_Minimum;
  }

  void DoubleValidator::SetMaximum(double value)
  {
    m_Maximum = value;

    if (m_Minimum > m_Maximum)
    {
      double temp = m_Minimum;
      m_Minimum = m_Maximum;
      m_Maximum = temp;
    }
  }

  double DoubleValidator::GetMaximum() const
  {
    return m_Maximum;
  }

  double DoubleValidator::GetClampedValue(double d) const
  {
    if (d < m_Minimum)
      return m_Minimum;

    if (d > m_Maximum)
      return m_Maximum;

    return d;
  }

  void DoubleValidator::Alternative(const char * )
  {
  }

  void DoubleValidator::SetDecimals(int dec)
  {
    m_Decimals = Clamp<int> (dec, 0, 13);
  }

  std::string DoubleValidator::ToString(double d)
  {
    std::stringstream s;
    s << std::setprecision(m_Decimals) << d;
    return s.str();
  }

  double DoubleValidator::ToDouble(const char *str)
  {
    if (Validate(str) == Acceptable)
      return ToDouble(str);
    else
      return 0.0;
  }

}
