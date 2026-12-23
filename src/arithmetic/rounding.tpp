#include "mathlib/core/types/types.hpp"

#include <limits>
#include <stdexcept>
#include <type_traits>

#include "mathlib/arithmetic/basic/basic.hpp"

namespace arithmetic {
    template <typename V>
    V trunc(V a) {
        static_assert(mathlib::is_numeric_v<V>, "Expected a numeric type excluding bool");

        if constexpr (std::is_integral_v<V>) {
            return a;
        } else {
            constexpr V max = std::numeric_limits<V>::max();

            if (a != a || a > max || a < -max) {
                throw std::domain_error("Expected a finite input");
            }

            constexpr long double lower = std::numeric_limits<long long>::min();

            constexpr long double upper = -lower;

            long double value = static_cast<long double>(a);

            if (value < lower || value >= upper) {
                throw std::overflow_error(
                    "Input outside supported integer range");
            }

            return static_cast<V>(static_cast<long long>(a));
        }
    }

    template <typename V>
    V floor(V a) {
        V truncated = trunc(a);

        if (a < 0 && truncated > a) {
            return truncated - 1;
        }

        return truncated;
    }

    template <typename V>
    V ceil(V a) {
        V truncated = trunc(a);

        if (a > 0 && truncated < a) {
            return truncated + 1;
        }

        return truncated;
    }

    template <typename V>
    V round(V a) {
        V truncated = trunc(a);

        if (abs(a-truncated) >= 0.5) {
            return truncated + sgn(a);
        }
        return truncated;
    }

    template <typename V>
    V box(V a) {
        return floor(a);
    }

    template <typename V>
    V frac(V a) {
        return a - floor(a);
    }
}