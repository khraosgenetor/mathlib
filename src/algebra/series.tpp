#include "mathlib/algebra/sequences/sequences.hpp"

#include <stdexcept>

namespace algebra {
    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2>
    arithmeticSum(V1 firstTerm, V2 commonDifference, int n) {
        if (n < 0) {
            throw std::invalid_argument(
                "Number of terms can not be negative!");
        }

        using ReturnType = mathlib::common_numeric_type_t<V1, V2>;

        if (n == 0) {
            return ReturnType{0};
        } else if (n == 1) {
            return static_cast<ReturnType>(firstTerm);
        }

        ReturnType a = static_cast<ReturnType>(firstTerm);
        ReturnType l = arithmeticTerm(firstTerm, commonDifference, n);

        auto sum = arithmeticSumFromTerms(a, l, n);

        if constexpr (std::is_integral_v<ReturnType>) {
            return std::get<ReturnType>(sum);
        } else {
            return sum;
        }
    }

    template <typename V1, typename V2>
    PromotedSeriesScalar<mathlib::common_numeric_type_t<V1, V2>>
    arithmeticSumFromTerms(V1 firstTerm, V2 lastTerm, int n) {
        if (n < 0) {
            throw std::invalid_argument(
                "Number of terms can not be negative!");
        }

        using ReturnType = mathlib::common_numeric_type_t<V1, V2>;

        ReturnType a = static_cast<ReturnType>(firstTerm);
        ReturnType l = static_cast<ReturnType>(lastTerm);

        if (n == 0) {
            return ReturnType{0};
        } else if (n == 1) {
            if (a != l) {
                throw std::invalid_argument(
                    "First and last terms must be equal "
                    "for a single-term AP!");
            }

            return a;
        }

        if constexpr (std::is_integral_v<ReturnType>) {
            if (n % 2 == 0) {
                return static_cast<ReturnType>((n / 2) * (a + l));
            }

            ReturnType halves = a / 2 + l / 2;
            auto remainders = a % 2 + l % 2;

            if (remainders % 2 != 0) {
                return static_cast<double>(n) *
                       (static_cast<double>(halves) +
                        static_cast<double>(remainders) / 2.0);
            }

            ReturnType average = halves + remainders / 2;

            return static_cast<ReturnType>(n * average);
        } else {
            return (static_cast<ReturnType>(n) / ReturnType{2}) *
                   (a + l);
        }
    }
}