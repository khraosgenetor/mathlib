#pragma once

#include "mathlib/core/types/types.hpp"

namespace arithmetic {
    /**
     * @brief Returns the smaller of two numeric values.
     *
     * @tparam V1 Type of the first operand.
     * @tparam V2 Type of the second operand.
     *
     * @param a First numeric value.
     * @param b Second numeric value.
     *
     * @return The smaller value, represented using
     *         mathlib::common_numeric_type_t<V1, V2>.
     *
     * @par Mathematical definition
     * @f[
     * \min(a,b)=
     * \begin{cases}
     * a, & a < b \\
     * b, & a \geq b
     * \end{cases}
     * @f]
     *
     * @note Supports mixed signed and unsigned integer types
     *       when a suitable signed representation exists.
     * @note Both operands are converted to the promoted type
     *       before comparison.
     * @note If both converted values are equal, the second
     *       converted value is returned.
     *
     * @warning Boolean and non-numeric types are rejected
     *          at compile time.
     * @warning Mixed integer types without a suitable signed
     *          representation are rejected at compile time.
     * @warning Mixed integer and floating-point operands may
     *          lose precision during type conversion.
     * @warning NaN handling is operand-order dependent.
     *
     * @par Complexity
     * Time complexity: O(1).
     * Auxiliary space complexity: O(1).
     *
     * @code
     * arithmetic::min(3, 7);       // 3
     * arithmetic::min(-5, 3u);     // -5
     * arithmetic::min(2.5, 4);     // 2.5
     * arithmetic::min(-3, -7);     // -7
     * @endcode
     *
     * @see max
     * @see mathlib::common_numeric_type_t
     */
    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2> min(V1 a, V2 b);

    /**
     * @brief Returns the larger of two numeric values.
     *
     * @tparam V1 Type of the first operand.
     * @tparam V2 Type of the second operand.
     *
     * @param a First numeric value.
     * @param b Second numeric value.
     *
     * @return The larger value, represented using
     *         mathlib::common_numeric_type_t<V1, V2>.
     *
     * @par Mathematical definition
     * @f[
     * \max(a,b)=
     * \begin{cases}
     * a, & a > b \\
     * b, & a \leq b
     * \end{cases}
     * @f]
     *
     * @note Supports mixed signed and unsigned integer types
     *       when a suitable signed representation exists.
     * @note Both operands are converted to the promoted type
     *       before comparison.
     * @note If both converted values are equal, the second
     *       converted value is returned.
     *
     * @warning Boolean and non-numeric types are rejected
     *          at compile time.
     * @warning Mixed integer types without a suitable signed
     *          representation are rejected at compile time.
     * @warning Mixed integer and floating-point operands may
     *          lose precision during type conversion.
     * @warning NaN handling is operand-order dependent.
     *
     * @par Complexity
     * Time complexity: O(1).
     * Auxiliary space complexity: O(1).
     *
     * @code
     * arithmetic::max(3, 7);       // 7
     * arithmetic::max(-5, 3u);     // 3
     * arithmetic::max(2.5, 4);     // 4.0
     * arithmetic::max(-3, -7);     // -3
     * @endcode
     *
     * @see min
     * @see mathlib::common_numeric_type_t
     */
    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2> max(V1 a, V2 b);

    /**
     * @brief Returns the largest of three or more numeric values.
     *
     * @tparam V1 Type of the first operand.
     * @tparam V2 Type of the second operand.
     * @tparam V3 Type of the third operand.
     * @tparam Vs Types of the remaining operands.
     *
     * @param a First numeric value.
     * @param b Second numeric value.
     * @param c Third numeric value.
     * @param rest Remaining numeric values.
     *
     * @return The largest value, represented using
     *         mathlib::common_numeric_type_t<V1, V2, V3, Vs...>.
     *
     * @par Mathematical definition
     * @f[
     * \max(a_1,a_2,\ldots,a_n)
     * @f]
     *
     * @note Supports three or more numeric operands.
     * @note All operands are converted to a common promoted type
     *       determined from the complete set of operand types.
     * @note Supports mixed signed and unsigned integer types
     *       when a suitable signed representation exists.
     * @note If multiple converted values share the maximum,
     *       the last such value is returned.
     *
     * @warning Boolean and non-numeric types are rejected
     *          at compile time.
     * @warning Unsupported mixed integer combinations are
     *          rejected at compile time.
     * @warning Mixed integer and floating-point operands may
     *          lose precision during type conversion.
     * @warning NaN handling is operand-order dependent.
     *
     * @par Complexity
     * Time complexity: O(n).
     * Auxiliary space complexity: O(1).
     * Performs n-1 comparisons for n operands.
     *
     * @code
     * arithmetic::max(3, 7, 5);          // 7
     * arithmetic::max(-5, 3u, 8);        // 8
     * arithmetic::max(2.5, 4, 6.5);      // 6.5
     * arithmetic::max(1, 2, 3, 4, 5);    // 5
     * @endcode
     *
     * @see min
     * @see mathlib::common_numeric_type_t
     */
    template <typename V1, typename V2, typename V3, typename... Vs>
    mathlib::common_numeric_type_t<V1, V2, V3, Vs...> max(V1 a, V2 b, V3 c,
                                                          Vs... rest);

    /**
     * @brief Returns the smallest of three or more numeric values.
     *
     * @tparam V1 Type of the first operand.
     * @tparam V2 Type of the second operand.
     * @tparam V3 Type of the third operand.
     * @tparam Vs Types of the remaining operands.
     *
     * @param a First numeric value.
     * @param b Second numeric value.
     * @param c Third numeric value.
     * @param rest Remaining numeric values.
     *
     * @return The smallest value, represented using
     *         mathlib::common_numeric_type_t<V1, V2, V3, Vs...>.
     *
     * @par Mathematical definition
     * @f[
     * \min(a_1,a_2,\ldots,a_n)
     * @f]
     *
     * @note Supports three or more numeric operands.
     * @note All operands are converted to a common promoted type
     *       determined from the complete set of operand types.
     * @note Supports mixed signed and unsigned integer types
     *       when a suitable signed representation exists.
     * @note If multiple converted values share the minimum,
     *       the last such value is returned.
     *
     * @warning Boolean and non-numeric types are rejected
     *          at compile time.
     * @warning Unsupported mixed integer combinations are
     *          rejected at compile time.
     * @warning Mixed integer and floating-point operands may
     *          lose precision during type conversion.
     * @warning NaN handling is operand-order dependent.
     *
     * @par Complexity
     * Time complexity: O(n).
     * Auxiliary space complexity: O(1).
     * Performs n-1 comparisons for n operands.
     *
     * @code
     * arithmetic::min(3, 7, 5);          // 3
     * arithmetic::min(-5, 3u, 8);        // -5
     * arithmetic::min(2.5, 4, 6.5);      // 2.5
     * arithmetic::min(1, 2, 3, 4, 5);    // 1
     * @endcode
     *
     * @see max
     * @see mathlib::common_numeric_type_t
     */
    template <typename V1, typename V2, typename V3, typename... Vs>
    mathlib::common_numeric_type_t<V1, V2, V3, Vs...> min(V1 a, V2 b, V3 c,
                                                          Vs... rest);

    /**
     * @brief Restricts a numeric value to a specified closed interval.
     *
     * @tparam V1 Type of the input value.
     * @tparam V2 Type of the lower bound.
     * @tparam V3 Type of the upper bound.
     *
     * @param x Numeric value to restrict.
     * @param l Lower bound of the interval.
     * @param u Upper bound of the interval.
     *
     * @return The clamped value, represented using
     *         mathlib::common_numeric_type_t<
     *             V1, mathlib::common_numeric_type_t<V2, V3>>.
     *
     * @throws std::invalid_argument If the converted lower bound
     *         exceeds the converted upper bound.
     *
     * @par Mathematical definition
     * @f[
     * \operatorname{clamp}(x,l,u)=
     * \begin{cases}
     * l, & x < l \\
     * x, & l \leq x \leq u \\
     * u, & x > u
     * \end{cases}
     * @f]
     *
     * @par Mathematical identity
     * @f[
     * \operatorname{clamp}(x,l,u)=\min(\max(x,l),u)
     * @f]
     *
     * @note The interval is inclusive at both endpoints.
     * @note Equal lower and upper bounds are permitted.
     * @note All three operands are converted to the promoted
     *       return type before validation and comparison.
     * @note Supports mixed signed and unsigned integer types
     *       when a suitable signed representation exists.
     * @note Internally uses arithmetic::min() and arithmetic::max().
     *
     * @warning Boolean and non-numeric types are rejected
     *          at compile time.
     * @warning Unsupported mixed integer combinations are
     *          rejected at compile time.
     * @warning Mixed integer and floating-point operands may
     *          lose precision during type conversion.
     * @warning Bound validation is performed after conversion.
     *          Precision loss may affect interval validation.
     * @warning NaN inputs are not explicitly validated.
     *          Results involving NaN are operand-order dependent.
     *
     * @par Complexity
     * Time complexity: O(1).
     * Auxiliary space complexity: O(1).
     *
     * @code
     * arithmetic::clamp(5, 0, 10);       // 5
     * arithmetic::clamp(-3, 0, 10);      // 0
     * arithmetic::clamp(15, 0, 10);      // 10
     * arithmetic::clamp(5, 3, 3);        // 3
     * arithmetic::clamp(2.5, 0, 2);     // 2.0
     * arithmetic::clamp(-5, 0u, 10u);   // 0
     * arithmetic::clamp(5, 10, 0);      // throws invalid_argument
     * @endcode
     *
     * @see min
     * @see max
     * @see mathlib::common_numeric_type_t
     */
    template <typename V1, typename V2, typename V3>
    mathlib::common_numeric_type_t<V1, V2, V3>
    clamp(V1 x, V2 l, V3 u);
}

#include "src/arithmetic/comparison.tpp"