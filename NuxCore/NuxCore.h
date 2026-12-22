#ifndef NUXCORE_H
#define NUXCORE_H

#include <cassert>
#include <cstdarg>
#include <cstdio>
#include <iostream>
#include <print>














enum {
NUX_INVALID_INDEX = -1
};


inline void nuxAssert(bool x) { assert(x); }
inline void nuxAssertMsg(bool x, const char *msg)
{
    if (!(x)) {
        std::cerr << msg << std::endl;
        assert(x);
    }
}
inline void nuxDebugMsg(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    std::println("");
    va_end(args);
}
inline void nuxCriticalMsg(const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    std::println(stderr, "");
    va_end(args);
}


inline void LogOutputDebugMessage(const char *Format, ...) {}
inline void LogOutputSeverityMessage(int Severity, const char *Format, ...) {}


enum NUX_STATUS { NUX_OK = 0, NUX_ERROR = 1, NUX_FILENOTFOUND = 2 };


namespace nux
{

class NonCopyable
{
    protected:
    NonCopyable()                       = default;
    ~NonCopyable()                      = default;
    NonCopyable(const NonCopyable &)    = delete;
    void operator=(const NonCopyable &) = delete;
};
}

#endif