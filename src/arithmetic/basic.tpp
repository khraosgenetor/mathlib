#include "mathlib/core/types/types.hpp"

#include <stdexcept>
#include <type_traits>
#include <variant>

namespace arithmetic {
    template <typename V1, typename V2>
    std::common_type_t<V1, V2> add(V1 a, V2 b) {
        static_assert(mathlib::is_numeric_v<V1> && mathlib::is_numeric_v<V2>,
                      "Expected numeric types excluding bool");

        return a + b;
    }

    template <typename V1, typename V2>
    std::common_type_t<V1, V2> subtract(V1 a, V2 b) {
        static_assert(mathlib::is_numeric_v<V1> && mathlib::is_numeric_v<V2>,
                      "Expected numeric types excluding bool");

        return a - b;
    }

    template <typename V1, typename V2>
    std::common_type_t<V1, V2> diff(V1 a, V2 b) {
        static_assert(mathlib::is_numeric_v<V1> && mathlib::is_numeric_v<V2>,
                      "Expected numeric types excluding bool");

        return abs(subtract(a, b));
    }

    template <typename V1, typename V2>
    std::common_type_t<V1, V2> mul(V1 a, V2 b) {
        static_assert(mathlib::is_numeric_v<V1> && mathlib::is_numeric_v<V2>,
                      "Expected numeric types excluding bool");

        return a * b;
    }

    template <typename V1, typename V2>
    std::conditional_t<std::is_integral_v<std::common_type_t<V1, V2>>,
                       std::variant<std::common_type_t<V1, V2>, double>,
                       std::common_type_t<V1, V2>>
    div(V1 a, V2 b) {
        static_assert(mathlib::is_numeric_v<V1> && mathlib::is_numeric_v<V2>,
                      "Expected numeric types excluding bool");

        if (b == 0) {
            throw std::invalid_argument("Division by zero");
        }

        using CommonVariableType = std::common_type_t<V1, V2>;

        if constexpr (std::is_integral_v<CommonVariableType>) {
            if (mod(a, b) != 0) {
                return static_cast<double>(a) / b;
            }
        }

        return static_cast<CommonVariableType>(a / b);
    }

    template <typename V1, typename V2>
    std::common_type_t<V1, V2> mod(V1 a, V2 b) {
        static_assert(mathlib::is_numeric_v<V1> && mathlib::is_numeric_v<V2>,
                      "Expected numeric types excluding bool");

        if (b == 0) {
            throw std::invalid_argument("Modulo by zero");
        }

        using CommonVariableType = std::common_type_t<V1, V2>;

        if constexpr (std::is_integral_v<CommonVariableType>) {
            return a - (a / b) * b;
        } else {
            return a - static_cast<long long>(a / b) * b;
        }
    }

    template <typename V>
    auto reciprocal(V a) {
        static_assert(mathlib::is_numeric_v<V>,
                      "Expected a numeric type excluding bool");

        return div(1, a);
    }

    template <typename V>
    V abs(V a) {
        static_assert(mathlib::is_numeric_v<V>,
                      "Expected a numeric type excluding bool");

        if (a > 0) {
            return a;
        } else if (a < 0) {
            a *= -1;
            return a;
        }
        return 0;
    }

    template <typename V>
    int sgn(V a) {
        static_assert(mathlib::is_numeric_v<V>,
                      "Expected a numeric type excluding bool");

        if (a > 0) {
            return 1;
        } else if (a < 0) {
            return -1;
        }
        return 0;
    }

    template <typename V>
    V negate(V a) {
        static_assert(mathlib::is_numeric_v<V>,
                      "Expected a numeric type excluding bool");

        return mul(a, -1);
    }

    template <typename Func>
    auto sigma(int ll, int ul, Func f) {
        static_assert(!mathlib::detail::is_boolean_v<decltype(f(0))>,
                      "Expected a non-bool callable result");

        decltype(f(0)) res = 0;
        for (int i = ll; i <= ul; i++) {
            res += f(i);
        }
        return res;
    }

    template <typename Func>
    auto pi(int ll, int ul, Func f) {
        static_assert(!mathlib::detail::is_boolean_v<decltype(f(0))>,
                      "Expected a non-bool callable result");

        decltype(f(0)) res = 1;
        for (int i = ll; i <= ul; i++) {
            res *= f(i);
        }
        return res;
    }
}