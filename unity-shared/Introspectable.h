#pragma once

#include "IntrospectionData.h"
#include <glib.h>
#include <list>
#include <string>
#include <vector>

namespace unity::debug
{

    class Introspectable;

    class Introspectable
    {
    public:
        virtual ~Introspectable() = default;
        virtual GVariant *Introspect() { return nullptr; }
        virtual void AddProperties(IntrospectionData &) {}
        [[nodiscard]] virtual std::string GetName() const { return "stub"; }
        virtual std::list<Introspectable *> GetIntrospectableChildren() { return std::list<Introspectable *>(); }
        [[nodiscard]] virtual int GetIntrospectionId() const { return 0; }
    };

}
