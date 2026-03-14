#pragma once

#include "IntrospectionData.h"
#include <glib.h>
#include <list>
#include <string>
#include <vector>

namespace unity::debug
{

    class Introspectable;
    typedef std::list<Introspectable *> IntrospectableList;

    class Introspectable
    {
    public:
        virtual ~Introspectable() {}
        virtual GVariant *Introspect() { return nullptr; }
        virtual void AddProperties(IntrospectionData &) {}
        [[nodiscard]] virtual std::string GetName() const { return "stub"; }
        virtual IntrospectableList GetIntrospectableChildren() { return IntrospectableList(); }
        [[nodiscard]] virtual int GetIntrospectionId() const { return 0; }
    };

}
