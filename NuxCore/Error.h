

#ifndef NYERROR_H
#define NYERROR_H
#include <string>

using HReport = enum {
    HR_SUCCESS,
    HR_FAIL,
    HR_INVALID_ARG,
    HR_INVALID_CALL,
    HR_NOT_ENOUGH_MEMORY,

    HR_FILE_NOT_FOUND,
    HR_FILE_IO_FAIL,
    HR_UNSUPPORTED_FORMAT,

    HR_UNKNOW_ERROR
};
namespace nux
{
    class Exception : public std::exception
{
    public:
    Exception(std::string name) noexcept : std::exception(), name_(std::move(name)) {}

    ~Exception() noexcept override = default;

    [[nodiscard]] const char *what() const noexcept override { return name_.c_str(); }

    protected:
    std::string name_;
};

class BoundsException : public Exception
{
    public:
    BoundsException(std::string name = "") : Exception("apBoundsException: " + name) {}
};

class NotSupportedException : public Exception
{
    public:
    NotSupportedException(std::string name = "") : Exception("NotSupportedException: " + name) {}
};

class DivisionByZeroException : public Exception
{
    public:
    DivisionByZeroException(std::string name = "") : Exception("DivisionByZeroException: " + name)
    {
    }
};

class InvalidIndexException : public Exception
{
    public:
    InvalidIndexException(std::string name = "") : Exception("InvalidIndexException: " + name) {}
};

}
#endif
