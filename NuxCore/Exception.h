


#ifndef EXCEPTION_H
#define EXCEPTION_H

#include <string>
#include <utility>

namespace nux
{














  class Exception : public std::exception
  {
  public:
    Exception (std::string name) noexcept
      : std::exception (), name_ (std::move(name))
    {
    }

    ~Exception () noexcept override = default;

    [[nodiscard]] const char *what () const noexcept override
    {
      return name_.c_str();
    }

  protected:
    std::string name_;
  };








  class BoundsException : public Exception
  {
  public:
    BoundsException (std::string name = "")
      : Exception ("apBoundsException: " + name)
    {
    }
  };

  class NotSupportedException : public Exception
  {
  public:
    NotSupportedException (std::string name = "")
      : Exception ("NotSupportedException: " + name)
    {
    }
  };

  class DivisionByZeroException : public Exception
  {
  public:
    DivisionByZeroException (std::string name = "")
      : Exception ("DivisionByZeroException: " + name)
    {
    }
  };

  class InvalidIndexException : public Exception
  {
  public:
    InvalidIndexException (std::string name = "")
      : Exception ("InvalidIndexException: " + name)
    {
    }
  };

}

#endif
