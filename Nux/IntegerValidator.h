

#ifndef INTEGERVALIDATOR_H
#define INTEGERVALIDATOR_H

#include "Validator.h"

namespace nux
{

  class IntegerValidator : public Validator
  {
  public:
    IntegerValidator(int Minimum = INT_MIN, int Maximum = INT_MAX);
    IntegerValidator(const IntegerValidator &validator);
    IntegerValidator &operator= (const IntegerValidator &rhs);
    ~IntegerValidator() override;

    [[nodiscard]] Validator *Clone()  const override;


    [[nodiscard]] int GetClampedValue(int i) const;

    void Alternative(const char *str) override;

    void SetMinimum(int value);
    [[nodiscard]] int GetMinimum() const;
    void SetMaximum(int value);
    [[nodiscard]] int GetMaximum() const;

    std::string ToString(int i);
    int ToInteger(const char *str);

  private:
    int m_Minimum;
    int m_Maximum;
  };
}

#endif
