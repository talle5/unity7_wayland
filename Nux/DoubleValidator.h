


#ifndef DOUBLEVALIDATOR_H
#define DOUBLEVALIDATOR_H

#include "Validator.h"

namespace nux
{

  class DoubleValidator : public Validator
  {
  public:

    DoubleValidator(double Minimum = -1.7E308, double Maximum = 1.7E308);
    DoubleValidator(const DoubleValidator &validator);
    DoubleValidator &operator= (const DoubleValidator &rhs);
    ~DoubleValidator() override;

    [[nodiscard]] Validator *Clone()  const override;


    [[nodiscard]] double GetClampedValue(double d) const;

    void Alternative(const char *str) override;

    void SetDecimals(int dec);
    void SetMinimum(double value);
    [[nodiscard]] double GetMinimum() const;
    void SetMaximum(double value);
    [[nodiscard]] double GetMaximum() const;

    std::string ToString(double d);
    double ToDouble(const char *str);

  private:
    double m_Minimum;
    double m_Maximum;
    int m_Decimals{3};
  };

}

#endif
