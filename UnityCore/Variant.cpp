#include "Variant.h"
#include <cstdint>
#include <iostream>
#include <string>
#include <variant>

namespace unity::glib
{

std::string Variant::GetString() const {
    if (auto val = std::get_if<std::string>(&data_)) return *val;
    return "";
}

bool Variant::GetBool() const {
    if (auto val = std::get_if<bool>(&data_)) return *val;
    return false;
}

int32_t Variant::GetInt32() const {
    if (auto val = std::get_if<int32_t>(&data_)) return *val;
    if (auto val = std::get_if<uint32_t>(&data_)) return static_cast<int32_t>(*val);
    return 0;
}

uint32_t Variant::GetUInt32() const {
    if (auto val = std::get_if<uint32_t>(&data_)) return *val;
    if (auto val = std::get_if<int32_t>(&data_)) return static_cast<uint32_t>(*val);
    return 0;
}

int64_t Variant::GetInt64() const {
    if (auto val = std::get_if<int64_t>(&data_)) return *val;
    return 0;
}

double Variant::GetDouble() const {
    if (auto val = std::get_if<double>(&data_)) return *val;
    if (auto val = std::get_if<float>(&data_)) return static_cast<double>(*val);
    return 0.0;
}

float Variant::GetFloat() const {
    if (auto val = std::get_if<float>(&data_)) return *val;
    if (auto val = std::get_if<double>(&data_)) return static_cast<float>(*val);
    return 0.0f;
}

std::ostream &operator<<(std::ostream &os, Variant const &v) {
    os << v.GetString();
    return os;
}

} // namespace unity::glib
