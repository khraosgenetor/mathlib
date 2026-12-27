#pragma once

#include "mathlib/core/core.hpp"

namespace algebra {
    /**
     * @brief Calculates the nth term of an arithmetic progression.
     *
     * @tparam V1 Type of the first term.
     * @tparam V2 Type of the common difference.
     *
     * @param firstTerm First term of the progression.
     * @param commonDifference Difference between consecutive terms.
     * @param n One-based term index.
     *
     * @return The nth term represented using
     * mathlib::common_numeric_type_t<V1, V2>.
     *
     * @throws std::invalid_argument If n is non-positive.
     *
     * @f[
     * a_n = a + (n-1)d
     * @f]
     *
     * @warning Integer arithmetic may overflow.
     * @warning Floating-point calculations may introduce rounding errors.
     *
     * @par Complexity
     * Time complexity: O(1).
     * Auxiliary space complexity: O(1).
     */
    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2>
    arithmeticTerm(V1 firstTerm, V2 commonDifference, int n);

    /**
     * @brief Calculates the nth term of a geometric progression.
     *
     * @tparam V1 Type of the first term.
     * @tparam V2 Type of the common ratio.
     *
     * @param firstTerm First term of the progression.
     * @param commonRatio Ratio between consecutive terms.
     * @param n One-based term index.
     *
     * @return The nth term represented using
     * mathlib::common_numeric_type_t<V1, V2>.
     *
     * @throws std::invalid_argument If n is non-positive.
     *
     * @f[
     * a_n = ar^{n-1}
     * @f]
     *
     * @note Uses exponentiation by squaring for integral return types.
     * @note Uses arithmetic::power() for floating-point return types.
     *
     * @warning Integer arithmetic may overflow.
     * @warning Floating-point calculations may overflow, underflow or
     * introduce rounding errors.
     *
     * @par Complexity
     * Time complexity: O(log n).
     * Auxiliary space complexity: O(1).
     *
     * @see arithmetic::power()
     */
    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2> geometricTerm(V1 firstTerm,
                                                         V2 commonRatio, int n);
}

#include "src/algebra/sequences.tpp"