

#ifndef NUXCORE_PROPERTY_H
#define NUXCORE_PROPERTY_H

#include "PropertyTraits.h"

#include <string>
#include <map>
#include "ModernSignals.h"
#include <functional>


namespace nux {


template <typename VALUE_TYPE>
class PropertyChangedSignal
{
public:
  PropertyChangedSignal();

  nux::Signal<void(VALUE_TYPE const&)> changed;

  void DisableNotifications();
  void EnableNotifications();

  void EmitChanged(VALUE_TYPE const& new_value);

private:
  bool notify_{true};
};


template <typename VALUE_TYPE>
class Property : public PropertyChangedSignal<VALUE_TYPE>
{
public:
  using ValueType = VALUE_TYPE;
  using SignalBase = PropertyChangedSignal<VALUE_TYPE>;
  using SetterFunction = std::function<bool(VALUE_TYPE&, VALUE_TYPE const&)>;

  Property();
  explicit Property(VALUE_TYPE const& initial);
  Property(VALUE_TYPE const& initial, SetterFunction setter_function);

  VALUE_TYPE operator=(VALUE_TYPE const& value);
  operator VALUE_TYPE() const;


  VALUE_TYPE operator()() const;
  VALUE_TYPE operator()(VALUE_TYPE const& value);


  VALUE_TYPE Get() const;
  VALUE_TYPE Set(VALUE_TYPE const& value);

  void SetSetterFunction(SetterFunction setter_function);

private:

  Property(Property const&) = delete;
  Property& operator=(Property const&) = delete;

  bool DefaultSetter(VALUE_TYPE& target, VALUE_TYPE const& value);

private:
  VALUE_TYPE value_;
  SetterFunction setter_function_;
};




template <typename VALUE_TYPE>
class ROProperty : public PropertyChangedSignal<VALUE_TYPE>
{
public:
  using ValueType = VALUE_TYPE;
  using GetterFunction = std::function<VALUE_TYPE()>;

  ROProperty();
  explicit ROProperty(GetterFunction getter_function);

  operator VALUE_TYPE() const;
  VALUE_TYPE operator()() const;
  VALUE_TYPE Get() const;

  void SetGetterFunction(GetterFunction getter_function);

private:

  ROProperty(ROProperty const&) = delete;
  ROProperty& operator=(ROProperty const&) = delete;

  VALUE_TYPE DefaultGetter() const;

private:
  GetterFunction getter_function_;
};


template <typename VALUE_TYPE>
class RWProperty : public PropertyChangedSignal<VALUE_TYPE>
{
public:
  using ValueType = VALUE_TYPE;
  using SignalBase = PropertyChangedSignal<VALUE_TYPE>;
  using SetterFunction = std::function<bool(VALUE_TYPE const&)>;
  using GetterFunction = std::function<VALUE_TYPE()>;

  RWProperty();
  RWProperty(GetterFunction getter_function, SetterFunction setter_function);

  VALUE_TYPE operator=(VALUE_TYPE const& value);
  operator VALUE_TYPE() const;


  VALUE_TYPE operator()() const;
  VALUE_TYPE operator()(VALUE_TYPE const& value);


  VALUE_TYPE Get() const;
  VALUE_TYPE Set(VALUE_TYPE const& value);

  void SetGetterFunction(GetterFunction getter_function);
  void SetSetterFunction(SetterFunction setter_function);

private:

  RWProperty(RWProperty const&) = delete;
  RWProperty& operator=(RWProperty const&) = delete;

  VALUE_TYPE DefaultGetter() const;
  bool DefaultSetter(VALUE_TYPE const& value);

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
  T GetProperty(std::string const& name, T* foo = 0);

  void AddProperty(std::string const& name, PropertyBase* property);

private:

  Introspectable(Introspectable const&) = delete;
  Introspectable& operator=(Introspectable const&) = delete;

private:
  typedef std::map<std::string, PropertyBase*> PropertyContainer;
  PropertyContainer properties_;
};


template <typename VALUE_TYPE>
class SerializableProperty : public Property<VALUE_TYPE>, public PropertyBase
{
public:
  typedef Property<VALUE_TYPE> Base;
  typedef type::PropertyTrait<VALUE_TYPE> TraitType;
  typedef typename TraitType::ValueType ValueType;

  SerializableProperty(Introspectable* owner,
                       std::string const& name);
  SerializableProperty(Introspectable* owner,
                       std::string const& name,
                       VALUE_TYPE const& initial);

  bool SetValue(std::string const& serialized_form) override;
  [[nodiscard]] std::string GetSerializedValue() const override;


  VALUE_TYPE operator=(VALUE_TYPE const& value);

private:
  std::string name_;
};

template <typename VALUE_TYPE>
PropertyChangedSignal<VALUE_TYPE>::PropertyChangedSignal()
   
= default;

template <typename VALUE_TYPE>
void PropertyChangedSignal<VALUE_TYPE>::DisableNotifications()
{
  notify_ = false;
}

template <typename VALUE_TYPE>
void PropertyChangedSignal<VALUE_TYPE>::EnableNotifications()
{
  notify_ = true;
}

template <typename VALUE_TYPE>
void PropertyChangedSignal<VALUE_TYPE>::EmitChanged(VALUE_TYPE const& new_value)
{
  if (notify_)
    changed.emit(new_value);
}


template <typename VALUE_TYPE>
Property<VALUE_TYPE>::Property()
  : value_(VALUE_TYPE())
  , setter_function_(std::bind(&Property<VALUE_TYPE>::DefaultSetter, this,
                               std::placeholders::_1, std::placeholders::_2))
{}

template <typename VALUE_TYPE>
Property<VALUE_TYPE>::Property(VALUE_TYPE const& initial)
  : value_(initial)
  , setter_function_(std::bind(&Property<VALUE_TYPE>::DefaultSetter, this,
                               std::placeholders::_1, std::placeholders::_2))
{}

template <typename VALUE_TYPE>
Property<VALUE_TYPE>::Property(VALUE_TYPE const& initial,
                               SetterFunction setter_function)
  : value_(initial)
  , setter_function_(setter_function)
{}

template <typename VALUE_TYPE>
VALUE_TYPE Property<VALUE_TYPE>::operator=(VALUE_TYPE const& value)
{
  return Set(value);
}

template <typename VALUE_TYPE>
Property<VALUE_TYPE>::operator VALUE_TYPE() const
{
  return value_;
}

template <typename VALUE_TYPE>
VALUE_TYPE Property<VALUE_TYPE>::operator()() const
{
  return value_;
}

template <typename VALUE_TYPE>
VALUE_TYPE Property<VALUE_TYPE>::operator()(VALUE_TYPE const& value)
{
  return Set(value);
}

template <typename VALUE_TYPE>
VALUE_TYPE Property<VALUE_TYPE>::Get() const
{
  return value_;
}

template <typename VALUE_TYPE>
VALUE_TYPE Property<VALUE_TYPE>::Set(VALUE_TYPE const& value)
{
  if (setter_function_(value_, value))
    SignalBase::EmitChanged(value_);
  return value_;
}

template <typename VALUE_TYPE>
bool Property<VALUE_TYPE>::DefaultSetter(VALUE_TYPE& target,
                                         VALUE_TYPE const& value)
{
  bool changed = false;
  if (target != value) {
    target = value;
    changed = true;
  }
  return changed;
}

template <typename VALUE_TYPE>
void Property<VALUE_TYPE>::SetSetterFunction(SetterFunction setter_function)
{
  setter_function_ = setter_function;
}


template <typename VALUE_TYPE>
ROProperty<VALUE_TYPE>::ROProperty()
  : getter_function_(std::bind(&ROProperty<VALUE_TYPE>::DefaultGetter, this))
{}

template <typename VALUE_TYPE>
ROProperty<VALUE_TYPE>::ROProperty(GetterFunction getter_function)
  : getter_function_(getter_function)
{}

template <typename VALUE_TYPE>
ROProperty<VALUE_TYPE>::operator VALUE_TYPE() const
{
  return getter_function_();
}

template <typename VALUE_TYPE>
VALUE_TYPE ROProperty<VALUE_TYPE>::operator()() const
{
  return getter_function_();
}

template <typename VALUE_TYPE>
VALUE_TYPE ROProperty<VALUE_TYPE>::Get() const
{
  return getter_function_();
}

template <typename VALUE_TYPE>
VALUE_TYPE ROProperty<VALUE_TYPE>::DefaultGetter() const
{
  return VALUE_TYPE();
}

template <typename VALUE_TYPE>
void ROProperty<VALUE_TYPE>::SetGetterFunction(GetterFunction getter_function)
{
  getter_function_ = getter_function;
}


template <typename VALUE_TYPE>
RWProperty<VALUE_TYPE>::RWProperty()
  : getter_function_(std::bind(&RWProperty<VALUE_TYPE>::DefaultGetter, this))
  , setter_function_(std::bind(&RWProperty<VALUE_TYPE>::DefaultSetter, this,
                               std::placeholders::_1))
{}

template <typename VALUE_TYPE>
RWProperty<VALUE_TYPE>::RWProperty(GetterFunction getter_function,
                                   SetterFunction setter_function)
  : getter_function_(getter_function)
  , setter_function_(setter_function)
{}

template <typename VALUE_TYPE>
VALUE_TYPE RWProperty<VALUE_TYPE>::operator=(VALUE_TYPE const& value)
{
  return Set(value);
}

template <typename VALUE_TYPE>
RWProperty<VALUE_TYPE>::operator VALUE_TYPE() const
{
  return getter_function_();
}

template <typename VALUE_TYPE>
VALUE_TYPE RWProperty<VALUE_TYPE>::operator()() const
{
  return getter_function_();
}

template <typename VALUE_TYPE>
VALUE_TYPE RWProperty<VALUE_TYPE>::operator()(VALUE_TYPE const& value)
{
  return Set(value);
}

template <typename VALUE_TYPE>
VALUE_TYPE RWProperty<VALUE_TYPE>::Get() const
{
  return getter_function_();
}

template <typename VALUE_TYPE>
VALUE_TYPE RWProperty<VALUE_TYPE>::Set(VALUE_TYPE const& value)
{
  if (setter_function_(value))
  {
    VALUE_TYPE new_value = getter_function_();
    SignalBase::EmitChanged(new_value);
    return new_value;
  }
  return getter_function_();
}

template <typename VALUE_TYPE>
VALUE_TYPE RWProperty<VALUE_TYPE>::DefaultGetter() const
{
  return VALUE_TYPE();
}

template <typename VALUE_TYPE>
bool RWProperty<VALUE_TYPE>::DefaultSetter(VALUE_TYPE const& )
{
  return false;
}

template <typename VALUE_TYPE>
void RWProperty<VALUE_TYPE>::SetSetterFunction(SetterFunction setter_function)
{
  setter_function_ = setter_function;
}

template <typename VALUE_TYPE>
void RWProperty<VALUE_TYPE>::SetGetterFunction(GetterFunction getter_function)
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
T Introspectable::GetProperty(std::string const& name, T* )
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
  if (result.second) {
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
          typename VALUE_TYPE,
          typename TEST_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator ==(TEST_TYPE const& lhs,
                        PROP_TYPE<VALUE_TYPE> const& rhs)
{
  return lhs == rhs();
}

template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename TEST_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator ==(PROP_TYPE<VALUE_TYPE> const& lhs,
                        TEST_TYPE const& rhs)
{
  return lhs() == rhs;
}

template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator ==(PROP_TYPE<VALUE_TYPE> const& lhs,
                        PROP_TYPE<VALUE_TYPE> const& rhs)
{
  return lhs() == rhs();
}



template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename TEST_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator !=(TEST_TYPE const& lhs,
                        PROP_TYPE<VALUE_TYPE> const& rhs)
{
  return lhs != rhs();
}

template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename TEST_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator !=(PROP_TYPE<VALUE_TYPE> const& lhs,
                        TEST_TYPE const& rhs)
{
  return lhs() != rhs;
}

template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator !=(PROP_TYPE<VALUE_TYPE> const& lhs,
                        PROP_TYPE<VALUE_TYPE> const& rhs)
{
  return lhs() != rhs();
}



template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename TEST_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator <(TEST_TYPE const& lhs,
                       PROP_TYPE<VALUE_TYPE> const& rhs)
{
  return lhs < rhs();
}

template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename TEST_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator <(PROP_TYPE<VALUE_TYPE> const& lhs,
                       TEST_TYPE const& rhs)
{
  return lhs() < rhs;
}

template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator <(PROP_TYPE<VALUE_TYPE> const& lhs,
                       PROP_TYPE<VALUE_TYPE> const& rhs)
{
  return lhs() < rhs();
}



template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename TEST_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator <=(TEST_TYPE const& lhs,
                        PROP_TYPE<VALUE_TYPE> const& rhs)
{
  return lhs <= rhs();
}

template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename TEST_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator <=(PROP_TYPE<VALUE_TYPE> const& lhs,
                        TEST_TYPE const& rhs)
{
  return lhs() <= rhs;
}

template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator <=(PROP_TYPE<VALUE_TYPE> const& lhs,
                        PROP_TYPE<VALUE_TYPE> const& rhs)
{
  return lhs() <= rhs();
}



template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename TEST_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator >(TEST_TYPE const& lhs,
                       PROP_TYPE<VALUE_TYPE> const& rhs)
{
  return lhs > rhs();
}

template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename TEST_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator >(PROP_TYPE<VALUE_TYPE> const& lhs,
                       TEST_TYPE const& rhs)
{
  return lhs() > rhs;
}

template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator >(PROP_TYPE<VALUE_TYPE> const& lhs,
                       PROP_TYPE<VALUE_TYPE> const& rhs)
{
  return lhs() > rhs();
}



template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename TEST_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator >=(TEST_TYPE const& lhs,
                        PROP_TYPE<VALUE_TYPE> const& rhs)
{
  return lhs >= rhs();
}

template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename TEST_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator >=(PROP_TYPE<VALUE_TYPE> const& lhs,
                        TEST_TYPE const& rhs)
{
  return lhs() >= rhs;
}

template <template <typename T> class PROP_TYPE,
          typename VALUE_TYPE,
          typename VT = typename PROP_TYPE<VALUE_TYPE>::ValueType>
inline bool operator >=(PROP_TYPE<VALUE_TYPE> const& lhs,
                        PROP_TYPE<VALUE_TYPE> const& rhs)
{
  return lhs() >= rhs();
}


}


#endif
