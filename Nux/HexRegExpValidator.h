


#ifndef HEXREGEXPVALIDATOR_H
#define HEXREGEXPVALIDATOR_H

#include "Validator.h"

namespace nux
{

  class HexRegExpValidator : public Validator
  {
  public:
    HexRegExpValidator(int Minimum = INT_MIN, int Maximum = INT_MAX);
    HexRegExpValidator(const HexRegExpValidator &validator);
    HexRegExpValidator &operator= (const HexRegExpValidator &rhs);
    ~HexRegExpValidator() override;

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

