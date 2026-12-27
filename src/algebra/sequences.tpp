#include "mathlib/arithmetic/integer/integer.hpp"
#include "mathlib/arithmetic/powers/powers.hpp"

#include <stdexcept>
#include <type_traits>

namespace algebra {
    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2>
    arithmeticTerm(V1 firstTerm, V2 commonDifference, int n) {
        if (n <= 0) {
            throw std::invalid_argument(
                "Non-Positive index not possible for AP!");
        } else if (n == 1) {
            return firstTerm;
        }
        using ReturnType = mathlib::common_numeric_type_t<V1, V2>;

        ReturnType term = static_cast<ReturnType>(firstTerm) +
                          static_cast<ReturnType>(commonDifference) * (n - 1);

        return term;
    }

    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2>
    geometricTerm(V1 firstTerm, V2 commonRatio, int n) {
        if (n <= 0) {
            throw std::invalid_argument(
                "Non-Positive index not possible for GP!");
        } else if (n == 1) {
            return firstTerm;
        }
        using ReturnType = mathlib::common_numeric_type_t<V1, V2>;

        if constexpr (std::is_integral_v<ReturnType>) {
            ReturnType base = static_cast<ReturnType>(commonRatio);
            ReturnType term = static_cast<ReturnType>(firstTerm);
            int exponent = n - 1;

            if (term == 0) {
                return term;
            }

            while (exponent > 0) {
                if (arithmetic::isOdd(exponent)) {
                    term *= base;
                }

                exponent /= 2;

                if (exponent > 0) {
                    base *= base;
                }
            }

            return term;
        } else {
            return static_cast<ReturnType>(firstTerm) *
                   arithmetic::power(static_cast<ReturnType>(commonRatio),
                                     n - 1);
        }
    }
}