#include "mathlib/core/types/types.hpp"

#include <limits>
#include <stdexcept>
#include <type_traits>

#include "mathlib/arithmetic/basic/basic.hpp"
#include "mathlib/arithmetic/integer/integer.hpp"
#include "mathlib/arithmetic/powers/powers.hpp"

namespace arithmetic {
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> ln(V a) {
        static_assert(mathlib::is_numeric_v<V>, "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        if (a == 1) {
            return 0;
        }

        if (a <= 0) {
            throw std::domain_error(
                "Logarithm is not defined for non-positive numbers.");
        }

        ReturnType m = static_cast<ReturnType>(a);

        if (m != m || m > std::numeric_limits<ReturnType>::max()) {
            throw std::domain_error("Expected a finite input.");
        }

        constexpr long double LN2 = 0.693147180559945309417232121458L;

        int k = 0;

        while (m > 1.5) {
            m /= 2;
            k++;
        }

        while (m < 0.75) {
            m *= 2;
            k--;
        }

        ReturnType tolerance = std::numeric_limits<ReturnType>::epsilon() * 4;

        int max_iterations = 1000;

        auto f = [lnInput = m - 1](int i) -> ReturnType {
            return power(-1, i - 1) * power(lnInput, i) / i;
        };

        ReturnType prev = 0;

        for (int ul = 1; ul <= max_iterations; ul++) {
            ReturnType out = sigma(1, ul, f);

            if (abs(out - prev) <= tolerance * (1 + abs(out))) {
                return out + k * static_cast<ReturnType>(LN2);
            }

            prev = out;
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
        static_assert(mathlib::is_numeric_v<V>, "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        ReturnType out =
            log(static_cast<ReturnType>(a), static_cast<ReturnType>(2));

        return out;
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> log10(V a) {
        static_assert(mathlib::is_numeric_v<V>, "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        ReturnType out =
            log(static_cast<ReturnType>(a), static_cast<ReturnType>(10));

        return out;
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> exp(V a) { // will re-write this using range reduction to turn this from O(n3) to O(log |k|)
        static_assert(mathlib::is_numeric_v<V>, "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        ReturnType tolerance = std::numeric_limits<ReturnType>::epsilon() * 4;

        int max_iterations = 1000;

        auto f = [a](int i) -> ReturnType {
            return power(a, i) / factorial_d(i);
        };

        ReturnType prev = 1;

        for (int ul = 1; ul <= max_iterations; ul++) {
            ReturnType out = sigma(0, ul, f);

            if (abs(out - prev) <= tolerance * abs(out)) {
                return out;
            }

            prev = out;
        }

        throw std::runtime_error("Exponential series failed to converge");
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> exp2(V a) {
        static_assert(mathlib::is_numeric_v<V>, "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        ReturnType out =
            exp(static_cast<ReturnType>(a) * ln(static_cast<ReturnType>(2)));

        return out;
    }

    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> exp10(V a) {
        static_assert(mathlib::is_numeric_v<V>, "Expected a numeric type excluding bool");

        using ReturnType = std::conditional_t<std::is_integral_v<V>, double, V>;

        ReturnType out =
            exp(static_cast<ReturnType>(a) * ln(static_cast<ReturnType>(10)));

        return out;
    }
}