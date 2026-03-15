#ifndef UNITY_MISC_UTILS_H
#define UNITY_MISC_UTILS_H

#include "NuxCore/ModernSignals.h"
#include <memory>
#include <functional>


namespace unity::utils
{

// O seu "Connection" moderno (Sem sigc++)
class Connection {
public:
    bool is_blocked = false;
    // std::function para desconectar, se necessário no futuro
    std::function<void()> disconnect_func; 
};

template <typename TYPE>
std::shared_ptr<Connection> ConnectProperties(nux::Property<TYPE> &local_property,
                                              nux::Property<TYPE> &remote_property)
{
    auto conn = std::make_shared<Connection>();

    local_property.SetGetterFunction([&remote_property]() { return remote_property.Get(); });
    
    // Assumindo que o seu nux::Property moderno usa um método de registrar callbacks
    // em vez do antigo .changed.connect() do sigc
    remote_property.OnChange([&local_property, conn](TYPE const &value) {
        if (!conn->is_blocked) {
            local_property.EmitChanged(value);
        }
    });

    return conn;
}

template <typename TYPE>
std::shared_ptr<Connection> ConnectPropertiesBidirectional(nux::Property<TYPE> &local_property,
                                                           nux::Property<TYPE> &remote_property)
{
    auto conn = std::make_shared<Connection>();

    local_property.SetGetterFunction([&remote_property]() { return remote_property.Get(); });
    
    // Setter que evita o loop infinito
    local_property.SetSetterFunction([&remote_property, conn](TYPE const &value) {
        TYPE old_value = remote_property.Get();
        
        conn->is_blocked = true; // Bloqueia o eco
        bool ret = remote_property.Set(value) != old_value;
        conn->is_blocked = false; // Desbloqueia
        
        return ret;
    });

    remote_property.OnChange([&local_property, conn](TYPE const &value) {
        if (!conn->is_blocked) {
            local_property.EmitChanged(value);
        }
    });

    return conn;
}

// O AutoResettingVariable não usava sigc++, então continua perfeito em C++ moderno!
template <class TYPE> class AutoResettingVariable
{
    public:
    AutoResettingVariable(TYPE *const variable, TYPE const &new_value)
        : variable_(variable), original_value_(*variable)
    { *variable_ = new_value; }

    ~AutoResettingVariable() { *variable_ = original_value_; }

    private:
    TYPE *const variable_;
    TYPE original_value_;
};

} // namespace unity::utils


#endif