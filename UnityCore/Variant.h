#ifndef UNITY_VARIANT_H
#define UNITY_VARIANT_H

#include <variant>
#include <string>
#include <vector>
#include <map>
#include <cstdint>
#include <iostream>

namespace unity::glib
{

class Variant;
using HintsMap = std::map<std::string, Variant>;

class Variant
{
public:
    // Definimos os tipos que o nosso Variant pode carregar
    using Value = std::variant<
        std::monostate,
        bool,
        uint8_t,
        int16_t,
        uint16_t,
        int32_t,
        uint32_t,
        int64_t,
        uint64_t,
        float,
        double,
        std::string,
        std::vector<Variant>
    >;

    Variant() : data_(std::monostate{}) {}
    Variant(std::nullptr_t) : data_(std::monostate{}) {}
    
    // Construtores para tipos básicos
    Variant(bool v) : data_(v) {}
    Variant(uint8_t v) : data_(v) {}
    Variant(int16_t v) : data_(v) {}
    Variant(uint16_t v) : data_(v) {}
    Variant(int32_t v) : data_(v) {}
    Variant(uint32_t v) : data_(v) {}
    Variant(int64_t v) : data_(v) {}
    Variant(uint64_t v) : data_(v) {}
    Variant(float v) : data_(v) {}
    Variant(double v) : data_(v) {}
    Variant(const char* v) : data_(v ? std::string(v) : std::string("")) {}
    Variant(std::string const& v) : data_(v) {}
    Variant(std::vector<Variant> const& v) : data_(v) {}

    // Getters seguros com fallback
    [[nodiscard]] std::string GetString() const;
    [[nodiscard]] bool GetBool() const;
    [[nodiscard]] int32_t GetInt32() const;
    [[nodiscard]] uint32_t GetUInt32() const;
    [[nodiscard]] int64_t GetInt64() const;
    [[nodiscard]] double GetDouble() const;
    [[nodiscard]] float GetFloat() const;

    // Utilitários
    [[nodiscard]] bool IsEmpty() const { return std::holds_alternative<std::monostate>(data_); }
    operator bool() const { return !IsEmpty(); }

    void swap(Variant& other) { std::swap(data_, other.data_); }
    Variant& operator=(Variant const& other) = default;

private:
    Value data_;
};

std::ostream &operator<<(std::ostream &os, Variant const &v);

} // namespace unity::glib

#endif
