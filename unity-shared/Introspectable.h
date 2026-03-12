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
        virtual ~Introspectable() = default;
        virtual GVariant *Introspect() { return nullptr; }
        virtual void AddProperties(IntrospectionData &) {}
        virtual std::string GetName() const { return "stub"; }
        virtual IntrospectableList GetIntrospectableChildren() { return IntrospectableList(); }
        virtual int GetIntrospectionId() const { return 0; }
    };

}
