#include "mathlib/core/types/types.hpp"

#include <limits>
#include <stdexcept>
#include <type_traits>

#include "mathlib/arithmetic/exponential/exponential.hpp"
#include "mathlib/arithmetic/integer/integer.hpp"
namespace arithmetic {
    template <typename V>
    struct ExponentSearchResult {
        int exponent;
        V value;
        bool exact;
    };

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> power(V a, int b) {
        static_assert(mathlib::is_numeric_v<V>,
                      "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        if (b == 0) {
            return 1;
        }
        if (a == 0) {
            if (b < 0) {
                throw std::invalid_argument(
                    "Zero can not be raised to a negative power!");
            }
            return 0;
        }

        using Limits = std::numeric_limits<ReturnType>;
        ReturnType base = a;
        ReturnType product = 1;
        bool multiply = b > 0;

        while (b != 0) {
            if (isOdd(b)) {
                if (multiply) {
                    product *= base;
                } else {
                    product /= base;
                }
                // Move toward zero without negating INT_MIN.
                b += b > 0 ? -1 : 1;
            } else {
                if (!multiply) {
                    ReturnType magnitude = base < 0 ? -base : base;

                    // Preserve ordinary division rounding. Switch to the
                    // reciprocal only if squaring risks leaving the normal
                    // floating-point range.
                    if ((magnitude > 1 &&
                         magnitude >= Limits::max() / magnitude) ||
                        (magnitude > 0 && magnitude < 1 &&
                         magnitude <= Limits::min() / magnitude)) {
                        base = ReturnType{1} / base;
                        multiply = true;
                    }
                }
                base *= base;
                b /= 2;
            }
        }
        return product;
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

        // Evaluate the signed exponent directly, rather than forming a
        // potentially overflowing or underflowing reciprocal denominator.
        ReturnType logarithm = ln(base);
        ReturnType magnitude = logarithm < 0 ? -logarithm : logarithm;

        if (magnitude > 1 &&
            (exponent >= max / magnitude || exponent <= -max / magnitude)) {
            if ((exponent > 0) == (logarithm > 0)) {
                return std::numeric_limits<ReturnType>::infinity();
            }
            return 0;
        }

        return exp(exponent * logarithm);
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> square(V a) {
        static_assert(mathlib::is_numeric_v<V>,
                      "Expected a numeric type excluding bool");

        return power(a, 2);
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> cube(V a) {
        static_assert(mathlib::is_numeric_v<V>,
                      "Expected a numeric type excluding bool");

        return power(a, 3);
    }

    template <typename V1, typename V2>
    ExponentSearchResult<
        std::conditional_t<std::is_integral_v<std::common_type_t<V1, V2>>,
                           double, std::common_type_t<V1, V2>>>
    exponentSearch(V1 base, V2 compareValue) {
        static_assert(mathlib::is_numeric_v<V1> && mathlib::is_numeric_v<V2>,
                      "Expected numeric types excluding bool");

        using CommonType = std::common_type_t<V1, V2>;
        using ReturnType = std::conditional_t<std::is_integral_v<CommonType>,
                                              double, CommonType>;

        ReturnType a = base;
        ReturnType b = compareValue;

        if (!(a > 1 && b > 0 && a <= std::numeric_limits<ReturnType>::max() &&
              b <= std::numeric_limits<ReturnType>::max())) {
            throw std::invalid_argument(
                "Expected finite base > 1 and value > 0");
        }

        if (b == 1) {
            return {0, 1, true};
        }

        bool negative = b < 1;

        auto candidatePower = [&](int exponent) -> ReturnType {
            if (!negative) {
                return power(a, exponent);
            }

            ReturnType p = power(a, -exponent);

            if (p == 0) {
                return power(ReturnType{1} / a, exponent);
            }

            return p;
        };

        int hpp2 = 1;

        while (true) {
            ReturnType p = candidatePower(hpp2);

            if (p == b) {
                return {negative ? -hpp2 : hpp2, p, true};
            } else if (negative ? p > b : p < b) {
                if (hpp2 > std::numeric_limits<int>::max() / 2) {
                    throw std::overflow_error("Exponent search range exceeded");
                }

                hpp2 *= 2;
            } else {
                hpp2 /= 2;
                break;
            }
        }

        int n = 0;
        ReturnType value = 1;

        while (hpp2 != 0) {
            ReturnType p = candidatePower(n + hpp2);

            if (p == b) {
                n += hpp2;
                return {negative ? -n : n, p, true};
            } else if (negative ? p > b : p < b) {
                n += hpp2;
                value = p;
            }

            hpp2 /= 2;
        }

        if (negative) {
            return {-n - 1, candidatePower(n + 1), false};
        }

        return {n, value, false};
    }

    template <typename V1, typename V2>
    int hdpe(V1 base, V2 compareValue) {
        return exponentSearch(base, compareValue).exponent;
    }

    template <typename V1, typename V2>
    int lpge(V1 base, V2 compareValue) {
        auto result = exponentSearch(base, compareValue);

        return result.exact ? result.exponent : result.exponent + 1;
    }

}