#ifndef NUXCORE_PROPERTY_H
#define NUXCORE_PROPERTY_H

#include "PropertyTraits.h"

#include <string>
#include <map>
#include <sigc++/signal.h>
#include <functional>


namespace nux
{
    template <typename T>
    class PropertyChangedSignal
    {
    public:
        PropertyChangedSignal();

        sigc::signal<void, T const&> changed;

        void DisableNotifications();
        void EnableNotifications();

        void EmitChanged(T const& new_value);

    private:
        bool notify_{true};
    };


    template <typename T>
    class Property : public PropertyChangedSignal<T>
    {
    public:
        using ValueType = T;
        using SignalBase = PropertyChangedSignal<T>;
        using SetterFunction = std::function<bool(T&, T const&)>;

        Property();
        explicit Property(T const& initial);
        Property(T const& initial, SetterFunction setter_function);

        T operator=(T const& value);
        operator T() const;


        T operator()() const;
        T operator()(T const& value);


        T Get() const;
        T Set(T const& value);

        void SetSetterFunction(SetterFunction setter_function);

    private:
        Property(Property const&) = delete;
        Property& operator=(Property const&) = delete;

        bool DefaultSetter(T& target, T const& value);

    private:
        T value_;
        SetterFunction setter_function_;
    };


    template <typename T>
    class ROProperty : public PropertyChangedSignal<T>
    {
    public:
        using ValueType = T;
        using GetterFunction = std::function<T()>;

        ROProperty();
        explicit ROProperty(GetterFunction getter_function);

        operator T() const;
        T operator()() const;
        T Get() const;

        void SetGetterFunction(GetterFunction getter_function);

    private:
        ROProperty(ROProperty const&) = delete;
        ROProperty& operator=(ROProperty const&) = delete;

        T DefaultGetter() const;

    private:
        GetterFunction getter_function_;
    };


    template <typename T>
    class RWProperty : public PropertyChangedSignal<T>
    {
    public:
        using ValueType = T;
        using SignalBase = PropertyChangedSignal<T>;
        using SetterFunction = std::function<bool(T const&)>;
        using GetterFunction = std::function<T()>;

        RWProperty();
        RWProperty(GetterFunction getter_function, SetterFunction setter_function);

        T operator=(T const& value);
        operator T() const;


        T operator()() const;
        T operator()(T const& value);


        T Get() const;
        T Set(T const& value);

        void SetGetterFunction(GetterFunction getter_function);
        void SetSetterFunction(SetterFunction setter_function);

    private:
        RWProperty(RWProperty const&) = delete;
        RWProperty& operator=(RWProperty const&) = delete;

        T DefaultGetter() const;
        bool DefaultSetter(T const& value);

    private:
        GetterFunction getter_function_;
        SetterFunction setter_function_;
    };


    class PropertyBase
    {
    public:
        virtual ~PropertyBase() = default;
        virtual bool SetValue(std::string const& serialized_form) = 0;
        [[nodiscard]] virtual std::string GetSerializedValue() const = 0;
    };


    class Introspectable
    {
    public:
        Introspectable();


        bool SetProperty(std::string const& name, const char* value);

        template <typename T>
        bool SetProperty(std::string const& name, T const& value);

        template <typename T>
        T GetProperty(std::string const& name, T* foo = nullptr);

        void AddProperty(std::string const& name, PropertyBase* property);

    private:
        Introspectable(Introspectable const&) = delete;
        Introspectable& operator=(Introspectable const&) = delete;

    private:
        typedef std::map<std::string, PropertyBase*> PropertyContainer;
        PropertyContainer properties_;
    };


    template <typename T>
    class SerializableProperty : public Property<T>, public PropertyBase
    {
    public:
        typedef Property<T> Base;
        typedef type::PropertyTrait<T> TraitType;
        typedef typename TraitType::ValueType ValueType;

        SerializableProperty(Introspectable* owner,
                             std::string const& name);
        SerializableProperty(Introspectable* owner,
                             std::string const& name,
                             T const& initial);

        bool SetValue(std::string const& serialized_form) override;
        [[nodiscard]] std::string GetSerializedValue() const override;


        T operator=(T const& value);

    private:
        std::string name_;
    };

    template <typename T>
    PropertyChangedSignal<T>::PropertyChangedSignal()

    = default;

    template <typename T>
    void PropertyChangedSignal<T>::DisableNotifications()
    {
        notify_ = false;
    }

    template <typename T>
    void PropertyChangedSignal<T>::EnableNotifications()
    {
        notify_ = true;
    }

    template <typename T>
    void PropertyChangedSignal<T>::EmitChanged(T const& new_value)
    {
        if (notify_)
            changed.emit(new_value);
    }


    template <typename T>
    Property<T>::Property()
        : value_(T())
          , setter_function_(std::bind(&Property<T>::DefaultSetter, this,
                                       std::placeholders::_1, std::placeholders::_2))
    {
    }

    template <typename T>
    Property<T>::Property(T const& initial)
        : value_(initial)
          , setter_function_(std::bind(&Property<T>::DefaultSetter, this,
                                       std::placeholders::_1, std::placeholders::_2))
    {
    }

    template <typename T>
    Property<T>::Property(T const& initial,
                          SetterFunction setter_function)
        : value_(initial)
          , setter_function_(setter_function)
    {
    }

    template <typename T>
    T Property<T>::operator=(T const& value)
    {
        return Set(value);
    }

    template <typename T>
    Property<T>::operator T() const
    {
        return value_;
    }

    template <typename T>
    T Property<T>::operator()() const
    {
        return value_;
    }

    template <typename T>
    T Property<T>::operator()(T const& value)
    {
        return Set(value);
    }

    template <typename T>
    T Property<T>::Get() const
    {
        return value_;
    }

    template <typename T>
    T Property<T>::Set(T const& value)
    {
        if (setter_function_(value_, value))
            SignalBase::EmitChanged(value_);
        return value_;
    }

    template <typename T>
    bool Property<T>::DefaultSetter(T& target,
                                    T const& value)
    {
        bool changed = false;
        if (target != value)
        {
            target = value;
            changed = true;
        }
        return changed;
    }

    template <typename T>
    void Property<T>::SetSetterFunction(SetterFunction setter_function)
    {
        setter_function_ = setter_function;
    }


    template <typename T>
    ROProperty<T>::ROProperty()
        : getter_function_(std::bind(&ROProperty<T>::DefaultGetter, this))
    {
    }

    template <typename T>
    ROProperty<T>::ROProperty(GetterFunction getter_function)
        : getter_function_(getter_function)
    {
    }

    template <typename T>
    ROProperty<T>::operator T() const
    {
        return getter_function_();
    }

    template <typename T>
    T ROProperty<T>::operator()() const
    {
        return getter_function_();
    }

    template <typename T>
    T ROProperty<T>::Get() const
    {
        return getter_function_();
    }

    template <typename T>
    T ROProperty<T>::DefaultGetter() const
    {
        return T();
    }

    template <typename T>
    void ROProperty<T>::SetGetterFunction(GetterFunction getter_function)
    {
        getter_function_ = getter_function;
    }


    template <typename T>
    RWProperty<T>::RWProperty()
        : getter_function_(std::bind(&RWProperty<T>::DefaultGetter, this))
          , setter_function_(std::bind(&RWProperty<T>::DefaultSetter, this,
                                       std::placeholders::_1))
    {
    }

    template <typename T>
    RWProperty<T>::RWProperty(GetterFunction getter_function,
                              SetterFunction setter_function)
        : getter_function_(getter_function)
          , setter_function_(setter_function)
    {
    }

    template <typename T>
    T RWProperty<T>::operator=(T const& value)
    {
        return Set(value);
    }

    template <typename T>
    RWProperty<T>::operator T() const
    {
        return getter_function_();
    }

    template <typename T>
    T RWProperty<T>::operator()() const
    {
        return getter_function_();
    }

    template <typename T>
    T RWProperty<T>::operator()(T const& value)
    {
        return Set(value);
    }

    template <typename T>
    T RWProperty<T>::Get() const
    {
        return getter_function_();
    }

    template <typename T>
    T RWProperty<T>::Set(T const& value)
    {
        if (setter_function_(value))
        {
            T new_value = getter_function_();
            SignalBase::EmitChanged(new_value);
            return new_value;
        }
        return getter_function_();
    }

    template <typename T>
    T RWProperty<T>::DefaultGetter() const
    {
        return T();
    }

    template <typename T>
    bool RWProperty<T>::DefaultSetter(T const&)
    {
        return false;
    }

    template <typename T>
    void RWProperty<T>::SetSetterFunction(SetterFunction setter_function)
    {
        setter_function_ = setter_function;
    }

    template <typename T>
    void RWProperty<T>::SetGetterFunction(GetterFunction getter_function)
    {
        getter_function_ = getter_function;
    }


    inline Introspectable::Introspectable()
    = default;

    inline void Introspectable::AddProperty(std::string const& name,
                                            PropertyBase* property)
    {
        properties_[name] = property;
    }

    inline bool Introspectable::SetProperty(std::string const& name,
                                            const char* value)
    {
        PropertyContainer::iterator i = properties_.find(name);
        if (i == properties_.end())
            return false;
        else
            return i->second->SetValue(value);
    }

    template <typename T>
    bool Introspectable::SetProperty(std::string const& name, T const& value)
    {
        PropertyContainer::iterator i = properties_.find(name);
        if (i == properties_.end())
            return false;
        else
        {
            return i->second->SetValue(type::PropertyTrait<T>::to_string(value));
        }
    }

    template <typename T>
    T Introspectable::GetProperty(std::string const& name, T*)
    {
        PropertyContainer::iterator i = properties_.find(name);
        if (i == properties_.end())
            return T();

        std::string s = i->second->GetSerializedValue();
        std::pair<T, bool> result = type::PropertyTrait<T>::from_string(s);


        return result.first;
    }


    template <typename T>
    SerializableProperty<T>::SerializableProperty(Introspectable* owner,
                                                  std::string const& name)
        : Base()
          , name_(name)
    {
        owner->AddProperty(name, this);
    }

    template <typename T>
    SerializableProperty<T>::SerializableProperty(Introspectable* owner,
                                                  std::string const& name,
                                                  T const& initial)
        : Base(initial)
          , name_(name)
    {
        owner->AddProperty(name, this);
    }

    template <typename T>
    bool SerializableProperty<T>::SetValue(std::string const& serialized_form)
    {
        std::pair<ValueType, bool> result = TraitType::from_string(serialized_form);
        if (result.second)
        {
            Base::Set(result.first);
        }
        return result.second;
    }

    template <typename T>
    std::string SerializableProperty<T>::GetSerializedValue() const
    {
        return TraitType::to_string(Base::Get());
    }

    template <typename T>
    T SerializableProperty<T>::operator=(T const& value)
    {
        Base::Set(value);


        return Base::Get();
    }

    template <template <typename T> class PROP_TYPE,
              typename T,
              typename TEST_TYPE,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator ==(TEST_TYPE const& lhs,
                            PROP_TYPE<T> const& rhs)
    {
        return lhs == rhs();
    }

    template <template <typename T> class PROP_TYPE,
              typename T,
              typename TEST_TYPE,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator ==(PROP_TYPE<T> const& lhs,
                            TEST_TYPE const& rhs)
    {
        return lhs() == rhs;
    }

    template <template <typename T> class PROP_TYPE,
              typename T,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator ==(PROP_TYPE<T> const& lhs,
                            PROP_TYPE<T> const& rhs)
    {
        return lhs() == rhs();
    }


    template <template <typename T> class PROP_TYPE,
              typename T,
              typename TEST_TYPE,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator !=(TEST_TYPE const& lhs,
                            PROP_TYPE<T> const& rhs)
    {
        return lhs != rhs();
    }

    template <template <typename T> class PROP_TYPE,
              typename T,
              typename TEST_TYPE,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator !=(PROP_TYPE<T> const& lhs,
                            TEST_TYPE const& rhs)
    {
        return lhs() != rhs;
    }

    template <template <typename T> class PROP_TYPE,
              typename T,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator !=(PROP_TYPE<T> const& lhs,
                            PROP_TYPE<T> const& rhs)
    {
        return lhs() != rhs();
    }


    template <template <typename T> class PROP_TYPE,
              typename T,
              typename TEST_TYPE,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator <(TEST_TYPE const& lhs,
                           PROP_TYPE<T> const& rhs)
    {
        return lhs < rhs();
    }

    template <template <typename T> class PROP_TYPE,
              typename T,
              typename TEST_TYPE,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator <(PROP_TYPE<T> const& lhs,
                           TEST_TYPE const& rhs)
    {
        return lhs() < rhs;
    }

    template <template <typename T> class PROP_TYPE,
              typename T,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator <(PROP_TYPE<T> const& lhs,
                           PROP_TYPE<T> const& rhs)
    {
        return lhs() < rhs();
    }


    template <template <typename T> class PROP_TYPE,
              typename T,
              typename TEST_TYPE,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator <=(TEST_TYPE const& lhs,
                            PROP_TYPE<T> const& rhs)
    {
        return lhs <= rhs();
    }

    template <template <typename T> class PROP_TYPE,
              typename T,
              typename TEST_TYPE,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator <=(PROP_TYPE<T> const& lhs,
                            TEST_TYPE const& rhs)
    {
        return lhs() <= rhs;
    }

    template <template <typename T> class PROP_TYPE,
              typename T,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator <=(PROP_TYPE<T> const& lhs,
                            PROP_TYPE<T> const& rhs)
    {
        return lhs() <= rhs();
    }


    template <template <typename T> class PROP_TYPE,
              typename T,
              typename TEST_TYPE,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator >(TEST_TYPE const& lhs,
                           PROP_TYPE<T> const& rhs)
    {
        return lhs > rhs();
    }

    template <template <typename T> class PROP_TYPE,
              typename T,
              typename TEST_TYPE,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator >(PROP_TYPE<T> const& lhs,
                           TEST_TYPE const& rhs)
    {
        return lhs() > rhs;
    }

    template <template <typename T> class PROP_TYPE,
              typename T,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator >(PROP_TYPE<T> const& lhs,
                           PROP_TYPE<T> const& rhs)
    {
        return lhs() > rhs();
    }


    template <template <typename T> class PROP_TYPE,
              typename T,
              typename TEST_TYPE,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator >=(TEST_TYPE const& lhs,
                            PROP_TYPE<T> const& rhs)
    {
        return lhs >= rhs();
    }

    template <template <typename T> class PROP_TYPE,
              typename T,
              typename TEST_TYPE,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator >=(PROP_TYPE<T> const& lhs,
                            TEST_TYPE const& rhs)
    {
        return lhs() >= rhs;
    }

    template <template <typename T> class PROP_TYPE,
              typename T,
              typename VT = typename PROP_TYPE<T>::ValueType>
    inline bool operator >=(PROP_TYPE<T> const& lhs,
                            PROP_TYPE<T> const& rhs)
    {
        return lhs() >= rhs();
    }
}


#endif
