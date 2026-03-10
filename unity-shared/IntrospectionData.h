#pragma once
#include <glib.h>
#include <string>

namespace unity
{
namespace debug
{

class IntrospectionData
{
    public:
    IntrospectionData &add(std::string const &name, int) { return *this; }
    IntrospectionData &add(std::string const &name, std::string const &) { return *this; }

    template <typename T> IntrospectionData &add(std::string const &name, T const &)
    { return *this; }

    GVariant *Get() { return nullptr; }
};

}
}