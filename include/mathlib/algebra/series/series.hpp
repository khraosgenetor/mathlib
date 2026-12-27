#pragma once

#include "mathlib/core/core.hpp"

#include <type_traits>
#include <variant>

namespace algebra {
    template <typename T>
    using PromotedSeriesScalar =
        std::conditional_t<std::is_integral_v<T>, std::variant<T, double>, T>;

    /**
     * @brief Calculates the sum of the first n terms of an arithmetic
     * progression.
     *
     * @param firstTerm First term of the progression.
     * @param commonDifference Difference between consecutive terms.
     * @param n Number of terms to sum.
     *
     * @return Sum represented using the common numeric type.
     *
     * @throws std::invalid_argument If n is negative.
     *
     * @f[
     * S_n = \frac{n}{2}[2a+(n-1)d]
     * @f]
     *
     * @note Returns zero for an empty sum.
     * @warning Intermediate integer arithmetic may overflow.
     *
     * @par Complexity
     * Time complexity: O(1).
     * Auxiliary space complexity: O(1).
     */
    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2>
    arithmeticSum(V1 firstTerm, V2 commonDifference, int n);

    /**
     * @brief Calculates an arithmetic progression sum from its endpoints.
     *
     * @param firstTerm First term of the progression.
     * @param lastTerm Last term of the progression.
     * @param n Number of terms.
     *
     * @return The sum, dynamically promoted to double for fractional
     * results when the common numeric type is integral.
     *
     * @throws std::invalid_argument If n is negative, or if the
     * endpoints differ for a single-term progression.
     *
     * @f[
     * S_n = \frac{n(a+l)}{2}
     * @f]
     *
     * @note Integral return types use parity-aware calculation.
     * @warning Dynamic promotion does not detect integer overflow.
     *
     * @par Complexity
     * Time complexity: O(1).
     * Auxiliary space complexity: O(1).
     */
    template <typename V1, typename V2>
    PromotedSeriesScalar<mathlib::common_numeric_type_t<V1, V2>>
    arithmeticSumFromTerms(V1 firstTerm, V2 lastTerm, int n);

    /**
     * @brief Calculates the sum of the first n terms of a geometric
     * progression.
     *
     * @param firstTerm First term of the progression.
     * @param commonRatio Ratio between consecutive terms.
     * @param n Number of terms to sum.
     *
     * @return Sum represented using the common numeric type.
     *
     * @throws std::invalid_argument If n is negative.
     *
     * @f[
     * S_n = \sum_{k=0}^{n-1} ar^k
     * @f]
     *
     * @note Uses iterative geometric summation by squaring.
     * @note Avoids division and unnecessary floating-point conversion
     * of integral operands.
     * @warning Intermediate arithmetic may overflow or underflow.
     *
     * @par Complexity
     * Time complexity: O(log n) for n > 0.
     * Auxiliary space complexity: O(1).
     */
    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2> geometricSum(V1 firstTerm,
                                                        V2 commonRatio, int n);

    /**
     * @brief Calculates the sum of a convergent infinite geometric
     * progression.
     *
     * @param firstTerm First term of the progression.
     * @param commonRatio Ratio between consecutive terms.
     *
     * @return Sum represented using the common numeric type.
     *
     * @throws std::domain_error If the ratio does not satisfy
     * |r| < 1.
     *
     * @f[
     * S_\infty = \frac{a}{1-r}, \quad |r| < 1
     * @f]
     *
     * @note Integral ratios are accepted only when equal to zero.
     * @warning Floating-point results may overflow or lose precision.
     *
     * @par Complexity
     * Time complexity: O(1).
     * Auxiliary space complexity: O(1).
     */
    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2> infiniteGeometricSum(V1 firstTerm,
                                                                V2 commonRatio);
}

#include "src/algebra/series.tpp"