#ifndef NUXCORE_PROPERTY_TRAITS_H
#define NUXCORE_PROPERTY_TRAITS_H

#include <string>
#include <type_traits>
#include <charconv> // Para conversões ultra-rápidas
#include <system_error>

namespace nux::type
{
    // Substituímos boost::is_enum por std::is_enum
    template <typename T, bool = std::is_enum<T>::value>
    struct PropertyTrait
    {
    };

    template <typename T>
    struct serializable_impl
    {
        using ResultType = std::pair<T, bool>;

        static std::string to_string_impl(T const& value)
        {
            return std::to_string(value);
        }

        static ResultType from_string_impl(std::string const& serialized_form)
        {
            // Substituímos boost::lexical_cast por lógica standard
            // Para tipos numéricos, std::from_chars é o ideal em C++17/20
            T result{};
            auto [ptr, ec] = std::from_chars(serialized_form.data(),
                                           serialized_form.data() + serialized_form.size(),
                                           result);

            if (ec == std::errc())
                return {result, true};

            return {T(), false};
        }
    };

    // Especialização para ENUMs usando std::is_enum
    template <typename ENUM>
    struct PropertyTrait<ENUM, true>
    {
        using ValueType = ENUM;
        using Serialiser = serializable_impl<unsigned>;
        using ResultType = std::pair<ENUM, bool>;

        static std::string to_string(ENUM value)
        {
            return Serialiser::to_string_impl(static_cast<unsigned>(value));
        }

        static std::pair<ENUM, bool> from_string(std::string const& serialized_form)
        {
            auto result = Serialiser::from_string_impl(serialized_form);
            return {static_cast<ENUM>(result.first), result.second};
        }
    };

    // Especializações para tipos básicos (int, float, etc) permanecem std
    // ... (o resto segue o padrão std::to_string)

    template <>
    struct PropertyTrait<int>
    {
        using ValueType = int;

        static std::string to_string(int value)
        {
            return serializable_impl<int>::to_string_impl(value);
        }

        static std::pair<int, bool> from_string(std::string const& serialized_form)
        {
            return serializable_impl<int>::from_string_impl(serialized_form);
        }
    };

    template <>
    struct PropertyTrait<unsigned>
    {
        using ValueType = unsigned;

        static std::string to_string(unsigned value)
        {
            return serializable_impl<unsigned>::to_string_impl(value);
        }

        static std::pair<unsigned, bool>
        from_string(std::string const& serialized_form)
        {
            return serializable_impl<unsigned>::from_string_impl(serialized_form);
        }
    };

    template <>
    struct PropertyTrait<float>
    {
        using ValueType = float;

        static std::string to_string(float value)
        {
            return serializable_impl<float>::to_string_impl(value);
        }

        static std::pair<float, bool>
        from_string(std::string const& serialized_form)
        {
            return serializable_impl<float>::from_string_impl(serialized_form);
        }
    };

    template <>
    struct PropertyTrait<double>
    {
        using ValueType = double;

        static std::string to_string(double value)
        {
            return serializable_impl<double>::to_string_impl(value);
        }

        static std::pair<double, bool>
        from_string(std::string const& serialized_form)
        {
            return serializable_impl<double>::from_string_impl(serialized_form);
        }
    };

    template <>
    struct PropertyTrait<bool>
    {
        using ValueType = bool;

        static std::string to_string(bool value) { return value ? "true" : "false"; }

        static std::pair<bool, bool> from_string(std::string const& serialized_form)
        {
            if (serialized_form == "true")
            {
                return std::make_pair(true, true);
            }
            else if (serialized_form == "false")
            {
                return std::make_pair(false, true);
            }
            else
            {
                return std::make_pair(false, false);
            }
        }
    };

    template <>
    struct PropertyTrait<std::string>
    {
        using ValueType = std::string;

        static std::string to_string(std::string const& value) { return value; }

        static std::pair<std::string, bool>
        from_string(std::string const& serialized_form)
        {
            return std::make_pair(serialized_form, true);
        }
    };
}

#endif
