


#ifndef NUXCORE_OBJECT_H
#define NUXCORE_OBJECT_H

namespace nux
{
// class Object
// {
//     public:
//     Object() {}
//     virtual ~Object() {}


//     virtual const char *GetTypeName() const { return "Object"; }


//     const char * GetName() const { return "NuxObject"; }
// };

template <typename Derived> class GlobalObject
{
    public:
    static Derived &Instance()
    {
        static Derived instance;
        return instance;
    }

    static bool ready() noexcept { return initialized(); }

    GlobalObject(const GlobalObject &)            = delete;
    GlobalObject &operator=(const GlobalObject &) = delete;

    protected:
    GlobalObject() { initialized() = true; }

    ~GlobalObject() {}

    private:
    static bool &initialized()
    {
        static bool value = false;
        return value;
    }
};

}

#endif
