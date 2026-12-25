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

        constexpr ReturnType max = std::numeric_limits<ReturnType>::max();
        constexpr int maxIterations = 1000;
        ReturnType sum = y, term = y;

        for (int i = 0; i < maxIterations; ++i) {
            term *= ysq * ((2 * i) + 1) / ((2 * i) + 3);
            ReturnType next = sum + term;
            if (!(term >= -max && term <= max && next >= -max && next <= max)) {
                throw std::runtime_error("Non-finite logarithmic series");
            }
            if (tolerance * abs(next) >= abs(term)) {
                return kln2 + 2 * sum;
            }
            sum = next;
        }

        throw std::runtime_error("Logarithmic series failed to converge");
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

        using Limits = std::numeric_limits<ReturnType>;
        long double x = static_cast<long double>(a);
        constexpr ReturnType max = Limits::max();

        if (!(x >= -static_cast<long double>(max) && x <= max)) {
            throw std::domain_error("Expected a finite exponent");
        }
        if (x == 0) {
            return 1;
        }

        // Conservative binary floating-point bounds. Handle inputs whose
        // result is clearly outside the range before calculating k.
        if constexpr (Limits::radix == 2) {
            if (x > (static_cast<long double>(Limits::max_exponent) + 1) * LN2) {
                return Limits::infinity();
            }
            if (x < (static_cast<long double>(Limits::min_exponent) -
                     Limits::digits - 1) * LN2) {
                return 0;
            }
        }

        long double quotient = x / LN2;
        if (!(quotient >= std::numeric_limits<int>::min() &&
              quotient <= std::numeric_limits<int>::max())) {
            throw std::overflow_error("Range-reduction exponent out of range");
        }
        int k = static_cast<int>(round(quotient));
        ReturnType r = x - k * LN2;
        ReturnType tolerance = Limits::epsilon() * 4;
        constexpr int maxIterations = 1000;
        ReturnType sum = 1, term = 1;

        for (int i = 1; i <= maxIterations; ++i) {
            term *= r / i;
            ReturnType next = sum + term;
            if (!(term >= -max && term <= max && next >= -max && next <= max)) {
                throw std::runtime_error("Non-finite exponential series");
            }
            if (tolerance * abs(next) >= abs(term)) {
                ReturnType two = 2;
                // Split only near the scaling boundaries to avoid losing a
                // representable result to intermediate overflow/underflow.
                if (k >= Limits::max_exponent || k < Limits::min_exponent - 1) {
                    int k1 = k / 2;
                    int k2 = k - k1;
                    return (sum * power(two, k1)) * power(two, k2);
                }
                return sum * power(two, k);
            }
            sum = next;
        }

        throw std::runtime_error("Exponential series failed to converge");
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

        using Limits = std::numeric_limits<ReturnType>;
        ReturnType exponent = static_cast<ReturnType>(a);
        constexpr ReturnType max = Limits::max();
        if (!(exponent >= -max && exponent <= max)) {
            throw std::domain_error("Expected a finite exponent");
        }

        ReturnType ln10 = ln(static_cast<ReturnType>(10));
        if (exponent >= max / ln10) {
            return Limits::infinity();
        }
        if (exponent <= -max / ln10) {
            return 0;
        }
        return exp(exponent * ln10);
    }
}