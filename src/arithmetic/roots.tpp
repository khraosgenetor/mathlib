#include "mathlib/core/types/types.hpp"

#include <stdexcept>
#include <type_traits>

#include "mathlib/arithmetic/powers/powers.hpp"

namespace arithmetic {
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> nth_root(V a, int n) {
        static_assert(mathlib::is_numeric_v<V>, "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        if (n == 0) {
            throw std::domain_error("Root index cannot be zero");
        }

        ReturnType base = static_cast<ReturnType>(a);
        ReturnType exponent =
            static_cast<ReturnType>(1) / static_cast<ReturnType>(n);

        if (base < 0) {
            if (n % 2 == 0) {
                throw std::domain_error(
                    "Even roots of negative numbers are undefined in R");
            }

            return -power_d(-base, exponent);
        }

        return power_d(base, exponent);
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> sqrt(V a) {
        return nth_root(a, 2);
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> cbrt(V a) {
        return nth_root(a, 3);
    }
}