#include "mathlib/core/types/types.hpp"

#include <limits>
#include <stdexcept>
#include <type_traits>

#include "mathlib/arithmetic/basic/basic.hpp"
#include "mathlib/arithmetic/powers/powers.hpp"
#include "mathlib/arithmetic/rounding/rounding.hpp"

namespace arithmetic {
    constexpr long double LN2 = 0.693147180559945309417232121458L;

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> ln(V a) {
        static_assert(mathlib::is_numeric_v<V>,
                      "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        if (a == 1) {
            return 0;
        }

        if (a <= 0) {
            throw std::domain_error(
                "Logarithm is not defined for non-positive numbers.");
        }

        auto resultEXPSearch = exponentSearch(2, a);
        if (resultEXPSearch.exact) {
            return resultEXPSearch.exponent * LN2;
        }

        ReturnType tolerance = std::numeric_limits<ReturnType>::epsilon() * 4;

        int k = resultEXPSearch.exponent;
        ReturnType r = a / resultEXPSearch.value;

        constexpr long double SQRT2 = 1.4142135623730950488016887242097L;

        if (r >= SQRT2) {
            r /= 2;
            ++k;
        }

        ReturnType kln2 = k * LN2;

        ReturnType y = (r - 1) / (r + 1);
        ReturnType ysq = y * y;

        ReturnType sum = y, term = y;
        int i = 0;
        while (true) {
            term *= ysq * ((2 * i) + 1) / ((2 * i) + 3);
            if (tolerance * abs(sum + term) >= abs(term)) {
                break;
            }
            sum += term;
            ++i;
        }

        ReturnType lnr = 2 * sum;
        ReturnType out = kln2 + lnr;
        return out;
    }

    template <typename V1, typename V2>
    std::conditional_t<std::is_integral_v<std::common_type_t<V1, V2>>, double,
                       std::common_type_t<V1, V2>>
    log(V1 a, V2 b) {
        static_assert(mathlib::is_numeric_v<V1> && mathlib::is_numeric_v<V2>,
                      "Expected numeric types excluding bool");

        using CommonVariableType = std::common_type_t<V1, V2>;

        using ReturnType =
            std::conditional_t<std::is_integral_v<CommonVariableType>, double,
                               CommonVariableType>;

        if (a <= 0) {
            throw std::domain_error(
                "Logarithm is not defined for non-positive numbers.");
        }

        if (b <= 0 || b == 1) {
            throw std::domain_error(
                "Logarithmic base must be positive and not equal to one.");
        }

        ReturnType out =
            ln(static_cast<ReturnType>(a)) / ln(static_cast<ReturnType>(b));

        return out;
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> log2(V a) {
        static_assert(mathlib::is_numeric_v<V>,
                      "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        return ln(a) / static_cast<ReturnType>(LN2);
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> log10(V a) {
        static_assert(mathlib::is_numeric_v<V>,
                      "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        ReturnType out =
            log(static_cast<ReturnType>(a), static_cast<ReturnType>(10));

        return out;
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> exp(V a) {
        static_assert(mathlib::is_numeric_v<V>,
                      "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        ReturnType tolerance = std::numeric_limits<ReturnType>::epsilon() * 4;

        if (a == 0) {
            return 1;
        } else {
            int k = round(a / LN2);
            ReturnType r = a - k * LN2;
            ReturnType sum = 1, term = 1;
            int i = 1;
            while (true) {
                term *= r / i;
                if (tolerance * abs(sum + term) >= abs(term)) {
                    break;
                }
                sum += term;
                ++i;
            }
            ReturnType e_r = sum;
            ReturnType power_k = power(static_cast<ReturnType>(2), k);
            ReturnType out = power_k * e_r;
            return out;
        }
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> exp2(V a) {
        static_assert(mathlib::is_numeric_v<V>,
                      "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        return exp(static_cast<ReturnType>(a) * static_cast<ReturnType>(LN2));
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> exp10(V a) {
        static_assert(mathlib::is_numeric_v<V>,
                      "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        ReturnType out =
            exp(static_cast<ReturnType>(a) * ln(static_cast<ReturnType>(10)));

        return out;
    }
}