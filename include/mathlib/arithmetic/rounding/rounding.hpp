#pragma once

/**
 * @file rounding.hpp
 * @brief Arithmetic rounding and fractional part functions.
 */

namespace arithmetic {
    /**
     * @brief Truncates a number towards zero.
     *
     * @tparam V Arithmetic input and return type.
     * @param a Value to be truncated.
     * @return The integer part of a, represented in the
     *         original input type.
     *
     * @throws std::domain_error If a is NaN or infinity.
     * @throws std::overflow_error If a floating-point input
     *         is outside the supported long long range.
     *
     * @note Integral inputs are returned unchanged.
     * @note Floating-point inputs are converted to long long
     *       and subsequently converted back to the input type.
     * @note Serves as the foundational function for floor(),
     *       ceil(), and round().
     *
     * @warning Floating-point inputs outside the supported
     *          integer range are rejected, even if they
     *          already represent whole numbers.
     * @warning Does not preserve negative floating-point zero.
     *
     * @par Mathematical definition
     * @f[
     *     \operatorname{trunc}(a) =
     *     \operatorname{sgn}(a)\lfloor |a| \rfloor
     * @f]
     *
     * @par Complexity
     * Time: O(1).
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::trunc(3.7);   // 3.0
     * arithmetic::trunc(-3.7);  // -3.0
     * arithmetic::trunc(-0.5);  // 0.0
     * arithmetic::trunc(5);     // 5
     * @endcode
     *
     * @see floor()
     * @see ceil()
     * @see round()
     */
    template <typename V>
    V trunc(V a);

    /**
     * @brief Computes the greatest integer less than or equal to a.
     *
     * @tparam V Arithmetic input and return type.
     * @param a Value to be rounded towards negative infinity.
     * @return The greatest integer less than or equal to a,
     *         represented in the original input type.
     *
     * @throws std::domain_error If a is NaN or infinity.
     * @throws std::overflow_error If a floating-point input
     *         is outside the supported long long range.
     *
     * @note Integral inputs are returned unchanged.
     * @note Uses trunc() and adjusts negative non-integral
     *       inputs towards negative infinity.
     * @note Inherits the input restrictions of trunc().
     *
     * @warning Floating-point inputs outside the supported
     *          integer range are rejected.
     * @warning Does not preserve negative floating-point zero.
     *
     * @par Mathematical definition
     * @f[
     *     \lfloor a \rfloor =
     *     \max\{n \in \mathbb{Z} : n \leq a\}
     * @f]
     *
     * @par Complexity
     * Time: O(1).
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::floor(3.7);   // 3.0
     * arithmetic::floor(-3.7);  // -4.0
     * arithmetic::floor(-3.0);  // -3.0
     * arithmetic::floor(-0.5);  // -1.0
     * arithmetic::floor(5);     // 5
     * @endcode
     *
     * @see trunc()
     * @see ceil()
     * @see box()
     * @see frac()
     */
    template <typename V>
    V floor(V a);

    /**
     * @brief Computes the least integer greater than or equal to a.
     *
     * @tparam V Arithmetic input and return type.
     * @param a Value to be rounded towards positive infinity.
     * @return The least integer greater than or equal to a,
     *         represented in the original input type.
     *
     * @throws std::domain_error If a is NaN or infinity.
     * @throws std::overflow_error If a floating-point input
     *         is outside the supported long long range.
     *
     * @note Integral inputs are returned unchanged.
     * @note Uses trunc() and adjusts positive non-integral
     *       inputs towards positive infinity.
     * @note Inherits the input restrictions of trunc().
     *
     * @warning Floating-point inputs outside the supported
     *          integer range are rejected.
     * @warning Does not preserve negative floating-point zero.
     *
     * @par Mathematical definition
     * @f[
     *     \lceil a \rceil =
     *     \min\{n \in \mathbb{Z} : n \geq a\}
     * @f]
     *
     * @par Complexity
     * Time: O(1).
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::ceil(3.7);   // 4.0
     * arithmetic::ceil(-3.7);  // -3.0
     * arithmetic::ceil(3.0);   // 3.0
     * arithmetic::ceil(-0.5);  // 0.0
     * arithmetic::ceil(5);     // 5
     * @endcode
     *
     * @see trunc()
     * @see floor()
     * @see round()
     */
    template <typename V>
    V ceil(V a);

    /**
     * @brief Rounds a number to the nearest integer.
     *
     * @details Values exactly halfway between two consecutive
     *          integers are rounded away from zero.
     *
     * @tparam V Arithmetic input and return type.
     * @param a Value to be rounded.
     * @return The nearest integer to a, represented in the
     *         original input type.
     *
     * @throws std::domain_error If a is NaN or infinity.
     * @throws std::overflow_error If a floating-point input
     *         is outside the supported long long range.
     *
     * @note Integral inputs are returned unchanged.
     * @note Uses trunc() to obtain the integer part.
     * @note Uses abs() to determine the magnitude of the
     *       difference between the input and truncated value.
     * @note Uses sgn() to determine the direction of rounding.
     * @note Inherits the input restrictions of trunc().
     *
     * @warning Floating-point inputs outside the supported
     *          integer range are rejected.
     * @warning Floating-point representation may affect
     *          rounding decisions near halfway boundaries.
     * @warning Does not preserve negative floating-point zero.
     *
     * @par Mathematical definition
     * @f[
     *     \operatorname{round}(a) =
     *     \operatorname{sgn}(a)
     *     \left\lfloor |a| + \frac{1}{2} \right\rfloor
     * @f]
     *
     * @par Complexity
     * Time: O(1).
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::round(3.2);   // 3.0
     * arithmetic::round(3.7);   // 4.0
     * arithmetic::round(3.5);   // 4.0
     * arithmetic::round(-3.5);  // -4.0
     * arithmetic::round(0.5);   // 1.0
     * arithmetic::round(-0.5);  // -1.0
     * arithmetic::round(-0.2);  // 0.0
     * arithmetic::round(5);     // 5
     * @endcode
     *
     * @see trunc()
     * @see floor()
     * @see ceil()
     * @see abs()
     * @see sgn()
     */
    template <typename V>
    V round(V a);

    /**
     * @brief Evaluates the box (greatest integer) function.
     *
     * @tparam V Arithmetic input and return type.
     * @param a Value whose greatest integer is to be computed.
     * @return The greatest integer less than or equal to a,
     *         represented in the original input type.
     *
     * @throws std::domain_error If a is NaN or infinity.
     * @throws std::overflow_error If a floating-point input
     *         is outside the supported long long range.
     *
     * @note This function is a mathematical alias for floor().
     * @note Integral inputs are returned unchanged.
     * @note Inherits all behaviour, restrictions and
     *       limitations of floor().
     *
     * @par Mathematical definition
     * @f[
     *     [a] = \lfloor a \rfloor
     * @f]
     *
     * @par Complexity
     * Time: O(1).
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::box(3.7);   // 3.0
     * arithmetic::box(-3.7);  // -4.0
     * arithmetic::box(-0.5);  // -1.0
     * arithmetic::box(0.0);   // 0.0
     * arithmetic::box(5);     // 5
     * @endcode
     *
     * @see floor()
     * @see frac()
     */
    template <typename V>
    V box(V a);

    /**
     * @brief Computes the fractional part of a number.
     *
     * @tparam V Arithmetic input and return type.
     * @param a Value whose fractional part is to be computed.
     * @return The fractional part of a, represented in the
     *         original input type.
     *
     * @throws std::domain_error If a is NaN or infinity.
     * @throws std::overflow_error If a floating-point input
     *         is outside the supported long long range.
     *
     * @note Integral inputs always return zero.
     * @note The mathematical result belongs to [0, 1),
     *       including for negative inputs.
     * @note Unlike a signed fractional remainder, the
     *       mathematical fractional part is non-negative.
     * @note Inherits the restrictions and limitations of floor().
     *
     * @warning Floating-point rounding may affect accuracy
     *          and may produce a result equal to 1.
     * @warning Floating-point inputs outside the supported
     *          integer range are rejected.
     *
     * @par Mathematical definition
     * @f[
     *     \{a\} = a - \lfloor a \rfloor
     * @f]
     *
     * @par Complexity
     * Time: O(1).
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::frac(3.75);   // 0.75
     * arithmetic::frac(-3.75);  // 0.25
     * arithmetic::frac(5.0);    // 0.0
     * arithmetic::frac(-0.5);   // 0.5
     * arithmetic::frac(7);      // 0
     * @endcode
     *
     * @see floor()
     * @see box()
     * @see trunc()
     */
    template <typename V>
    V frac(V a);
}

#include "src/arithmetic/rounding.tpp"