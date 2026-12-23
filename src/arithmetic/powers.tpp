#include "mathlib/core/types/types.hpp"

#include <limits>
#include <stdexcept>
#include <type_traits>

#include "mathlib/arithmetic/basic/basic.hpp"
#include "mathlib/arithmetic/exponential/exponential.hpp"
namespace arithmetic {
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> power(V a, int b) {
        static_assert(mathlib::is_numeric_v<V>, "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        if (b >= 0) {
            if (a == 0) {
                if (b != 0) {
                    return 0;
                } else {
                    return 1;
                }
            } else if (b == 0) {
                return 1;
            } else {
                ReturnType out = 1;

                for (int i = 1; i <= b; i++) {
                    out *= static_cast<ReturnType>(a);
                }

                return out;
            }
        } else {
            if (a == 0) {
                throw std::domain_error(
                    "Zero cannot be raised to a negative exponent");
            } else {
                ReturnType out = 1;

                for (int i = -1; i >= b; i--) {
                    out /= static_cast<ReturnType>(a);
                }

                return out;
            }
        }
    }

    template <typename V1, typename V2>
    std::conditional_t<std::is_integral_v<std::common_type_t<V1, V2>>, double,
                       std::common_type_t<V1, V2>>
    power_d(V1 a, V2 b) {
        static_assert(mathlib::is_numeric_v<V1> && mathlib::is_numeric_v<V2>,
                      "Expected numeric types excluding bool");

        using CommonVariableType = std::common_type_t<V1, V2>;

        using ReturnType =
            std::conditional_t<std::is_integral_v<CommonVariableType>, double,
                               CommonVariableType>;

        ReturnType base = static_cast<ReturnType>(a);
        ReturnType exponent = static_cast<ReturnType>(b);

        constexpr ReturnType max = std::numeric_limits<ReturnType>::max();

        if (base != base || exponent != exponent || base > max || base < -max ||
            exponent > max || exponent < -max) {
            throw std::domain_error("Expected finite inputs");
        }

        if (exponent == 0) {
            return 1;
        }

        if (base == 0) {
            if (exponent > 0) {
                return 0;
            }

            throw std::domain_error(
                "Zero cannot be raised to a negative exponent");
        }

        if (base < 0) {
            if (static_cast<long double>(exponent) <=
                    std::numeric_limits<int>::min() ||
                static_cast<long double>(exponent) >=
                    std::numeric_limits<int>::max()) {
                throw std::domain_error(
                    "Exponent outside supported integer range");
            }

            int integerExponent = static_cast<int>(exponent);

            if (exponent != integerExponent) {
                throw std::domain_error(
                    "Negative bases require an integer exponent");
            }

            return power(base, integerExponent);
        }

        if (exponent < 0) {
            return static_cast<ReturnType>(1) / power_d(base, -exponent);
        }

        ReturnType out = exp(exponent * ln(base));

        return out;
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> square(V a) {
        static_assert(mathlib::is_numeric_v<V>, "Expected a numeric type excluding bool");

        return power(a, 2);
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> cube(V a) {
        static_assert(mathlib::is_numeric_v<V>, "Expected a numeric type excluding bool");

        return power(a, 3);
    }

}