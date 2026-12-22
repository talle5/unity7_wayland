


#ifndef NUXCORE_PROPERTY_TRAITS_H
#define NUXCORE_PROPERTY_TRAITS_H

#include <sstream>
#include <string>
#include <type_traits>
#include <utility>

namespace nux::type {



template <typename T, bool = std::is_enum_v<T>> struct PropertyTrait {

};


template <typename T> struct serializable_impl {
  using ResultType = std::pair<T, bool>;

  static std::string to_string_impl(T const &value) {
    std::ostringstream oss;
    oss << value;
    return oss.str();
  }

  static ResultType from_string_impl(std::string const &serialized_form) {
    std::istringstream iss(serialized_form);
    T val{};
    if ((iss >> val) && iss.eof()) {
      return ResultType(val, true);
    }
    return ResultType(T(), false);
  }
};

template <typename ENUM> struct PropertyTrait<ENUM, true> {
  using ValueType = ENUM;
  using Serialiser = serializable_impl<unsigned>;
  using ResultType = std::pair<ENUM, bool>;

  static std::string to_string(ENUM value) {
    return Serialiser::to_string_impl(value);
  }

  static std::pair<ENUM, bool> from_string(std::string const &serialized_form) {
    Serialiser::ResultType result =
        Serialiser::from_string_impl(serialized_form);
    return ResultType(static_cast<ENUM>(result.first), result.second);
  }
};

template <> struct PropertyTrait<int> {
  using ValueType = int;

  static std::string to_string(int value) {
    return serializable_impl<int>::to_string_impl(value);
  }

  static std::pair<int, bool> from_string(std::string const &serialized_form) {
    return serializable_impl<int>::from_string_impl(serialized_form);
  }
};

template <> struct PropertyTrait<unsigned> {
  using ValueType = unsigned;

  static std::string to_string(unsigned value) {
    return serializable_impl<unsigned>::to_string_impl(value);
  }

  static std::pair<unsigned, bool>
  from_string(std::string const &serialized_form) {
    return serializable_impl<unsigned>::from_string_impl(serialized_form);
  }
};

template <> struct PropertyTrait<float> {
  using ValueType = float;

  static std::string to_string(float value) {
    return serializable_impl<float>::to_string_impl(value);
  }

  static std::pair<float, bool>
  from_string(std::string const &serialized_form) {
    return serializable_impl<float>::from_string_impl(serialized_form);
  }
};

template <> struct PropertyTrait<double> {
  using ValueType = double;

  static std::string to_string(double value) {
    return serializable_impl<double>::to_string_impl(value);
  }

  static std::pair<double, bool>
  from_string(std::string const &serialized_form) {
    return serializable_impl<double>::from_string_impl(serialized_form);
  }
};

template <> struct PropertyTrait<bool> {
  using ValueType = bool;

  static std::string to_string(bool value) { return value ? "true" : "false"; }

  static std::pair<bool, bool> from_string(std::string const &serialized_form) {
    if (serialized_form == "true") {
      return std::make_pair(true, true);
    } else if (serialized_form == "false") {
      return std::make_pair(false, true);
    } else {
      return std::make_pair(false, false);
    }
  }
};

template <> struct PropertyTrait<std::string> {
  using ValueType = std::string;

  static std::string to_string(std::string const &value) { return value; }

  static std::pair<std::string, bool>
  from_string(std::string const &serialized_form) {
    return std::make_pair(serialized_form, true);
  }
};



























}

#endif
