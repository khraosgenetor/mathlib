#include <stdexcept>
#include <type_traits>
#include <limits>

#include "mathlib/arithmetic/integer/integer.hpp"
#include "mathlib/arithmetic/powers/powers.hpp"
#include "mathlib/arithmetic/basic/basic.hpp"

namespace arithmetic {
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> exp(V a) {
        static_assert(std::is_arithmetic_v<V>,
                      "Expected a numeric type");

        using ReturnType = std::conditional_t<
            std::is_integral_v<V>, double, V>;

        ReturnType tolerance =
            std::numeric_limits<ReturnType>::epsilon() * 4;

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

        throw std::runtime_error(
            "Exponential series failed to converge");
    }
}