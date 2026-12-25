#pragma once

#include <type_traits>

#include "mathlib/core/types/types.hpp"

namespace arithmetic {

    /**
     * @brief Stores the result of an integer exponent search.
     *
     * @tparam V The numeric type of the calculated power.
     *
     * @note Contains the exponent, its corresponding power,
     *       and whether the target was matched exactly.
     */
    template <typename V>
    struct ExponentSearchResult;

    /**
     * @brief Raises a real number to an integer exponent.
     *
     * @tparam V The arithmetic type of the base.
     *
     * @param a The base.
     * @param b The integer exponent.
     *
     * @return The value of a raised to the power b.
     *
     * @throws std::invalid_argument If a == 0 and b is negative.
     *
     * @note Only arithmetic base types excluding bool are accepted.
     * @note Integral bases return double.
     *       Floating-point bases preserve their type.
     * @note Supports positive, negative, and zero exponents.
     * @note Supports positive, negative, and zero bases.
     * @note Returns 1 when b == 0, including when a == 0.
     * @note Uses binary exponentiation through repeated squaring.
     *
     * @warning Arithmetic overflow and underflow are not checked.
     * @warning Intermediate overflow may occur for large negative
     *          exponents when calculating squared bases.
     * @warning Floating-point rounding errors may accumulate.
     * @warning Non-finite bases are not explicitly handled.
     * @warning Large integral bases may lose precision when
     *          converted to double.
     * @warning Non-integral exponents may be implicitly truncated
     *          when converted to int.
     *
     * @par Return type deduction
     * - Integral types: double.
     * - float: float.
     * - double: double.
     * - long double: long double.
     *
     * @par Complexity
     * Time: O(1 + log(1 + |b|)).
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::power(2, 3);     // 8.0
     * arithmetic::power(2, -3);    // 0.125
     * arithmetic::power(-2, 3);    // -8.0
     * arithmetic::power(-2, 4);    // 16.0
     * arithmetic::power(2.5, 2);   // 6.25
     * arithmetic::power(0, 0);     // 1.0
     * @endcode
     */
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> power(V a, int b);

    /**
     * @brief Raises a real number to a real exponent.
     *
     * @tparam V1 The arithmetic type of the base.
     * @tparam V2 The arithmetic type of the exponent.
     *
     * @param a The finite base.
     * @param b The finite exponent.
     *
     * @return The value of a raised to the power b.
     *
     * @throws std::domain_error If either operand is non-finite.
     * @throws std::domain_error If a == 0 and b is negative.
     * @throws std::domain_error If a is negative and b is non-integral.
     * @throws std::domain_error If a is negative and b is outside
     *         the supported integer exponent range.
     *
     * @note Only arithmetic operand types excluding bool are accepted.
     * @note Integral common types return double.
     *       Floating-point common types are preserved.
     * @note Supports positive, negative, and zero exponents.
     * @note Supports fractional exponents for positive bases.
     * @note Negative bases require integer-valued exponents
     *       strictly between INT_MIN and INT_MAX.
     * @note Returns 1 when b == 0 for finite bases, including a == 0.
     * @note Uses the identity a^b = exp(b * ln(a)) for positive
     *       bases and positive exponents.
     * @note Uses reciprocal exponentiation for negative exponents
     *       with positive bases.
     * @note Delegates negative-base calculations to power().
     * @note Converts both operands to the deduced return type
     *       before performing calculations.
     *
     * @warning Inherits the numerical limitations and preconditions
     *          of exp(), ln(), and power().
     * @warning Arithmetic overflow and underflow are not checked.
     * @warning Reciprocal exponentiation may cause intermediate
     *          overflow for large negative exponents.
     * @warning Floating-point rounding errors may accumulate.
     * @warning Conversion to the common return type may cause
     *          precision loss, including loss of exponent parity.
     * @warning Non-finite input detection may be unreliable
     *          when compiled with fast-math optimizations.
     *
     * @par Return type deduction
     * - Integral common types: double.
     * - float common type: float.
     * - double common type: double.
     * - long double common type: long double.
     *
     * @par Complexity
     * Positive bases:
     * O(1 + n + m + log^2(1 + |kl|) + log(1 + |ke|)),
     * where n and m are the exponential and logarithmic series
     * iteration counts, and kl and ke are their respective
     * logarithmic and exponential range-reduction exponents.
     *
     * Negative bases: O(1 + log(1 + |b|)).
     *
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::power_d(4, 0.5);     // approximately 2
     * arithmetic::power_d(8, 1.5);     // approximately 22.6274
     * arithmetic::power_d(4, -0.5);    // approximately 0.5
     * arithmetic::power_d(-2, 3.0);    // -8
     * arithmetic::power_d(-2, -3.0);   // -0.125
     * arithmetic::power_d(-2, 4.0);    // 16
     * arithmetic::power_d(0, 0);       // 1
     * @endcode
     */
    template <typename V1, typename V2>
    std::conditional_t<std::is_integral_v<std::common_type_t<V1, V2>>, double,
                       std::common_type_t<V1, V2>>
    power_d(V1 a, V2 b);

    /**
     * @brief Calculates the square of a real number.
     *
     * @tparam V The arithmetic type of the input.
     *
     * @param a The number to square.
     *
     * @return The value of a raised to the power 2.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Delegates computation to power().
     * @note Supports positive, negative, and zero inputs.
     *
     * @warning Inherits the numerical limitations of power().
     *
     * @par Complexity
     * Time: O(1).
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::square(5);     // 25.0
     * arithmetic::square(-5);    // 25.0
     * arithmetic::square(2.5);   // 6.25
     * arithmetic::square(0);     // 0.0
     * @endcode
     */
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> square(V a);

    /**
     * @brief Calculates the cube of a real number.
     *
     * @tparam V The arithmetic type of the input.
     *
     * @param a The number to cube.
     *
     * @return The value of a raised to the power 3.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Delegates computation to power().
     * @note Supports positive, negative, and zero inputs.
     *
     * @warning Inherits the numerical limitations of power().
     *
     * @par Complexity
     * Time: O(1).
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::cube(5);     // 125.0
     * arithmetic::cube(-5);    // -125.0
     * arithmetic::cube(2.5);   // 15.625
     * arithmetic::cube(0);     // 0.0
     * @endcode
     */
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> cube(V a);

    /**
     * @brief Finds the greatest integer exponent whose corresponding
     *        power is less than or equal to the target value.
     *
     * @tparam V1 The arithmetic type of the base.
     * @tparam V2 The arithmetic type of the target value.
     *
     * @param base A finite base greater than one.
     * @param compareValue A positive finite target value.
     *
     * @return An ExponentSearchResult containing:
     *         - exponent: the greatest valid integer exponent.
     *         - value: the corresponding calculated power.
     *         - exact: whether the power equals the target.
     *
     * @throws std::invalid_argument If the base or target is outside
     *         the supported domain.
     * @throws std::overflow_error If the exponent search range is exceeded.
     *
     * @note Uses exponential search followed by binary refinement.
     * @note Supports positive, negative, and zero resulting exponents.
     * @note Uses power() to evaluate candidate exponents.
     *
     * @warning Inherits the numerical limitations of power().
     * @warning Floating-point rounding may affect exponent selection
     *          and exact-match detection.
     *
     * @par Complexity
     * Time: O(1 + log^2(1 + |k|)), where k is the resulting exponent.
     * Auxiliary space: O(1).
     *
     * @code
     * auto result = arithmetic::exponentSearch(2, 1000);
     * // result.exponent == 9
     * // result.value == 512
     * // result.exact == false
     * @endcode
     */
    template <typename V1, typename V2>
    ExponentSearchResult<
        std::conditional_t<std::is_integral_v<std::common_type_t<V1, V2>>,
                           double, std::common_type_t<V1, V2>>>
    exponentSearch(V1 base, V2 compareValue);

    /**
     * @brief Finds the greatest integer exponent whose corresponding
     *        power is less than or equal to the target value.
     *
     * @param base A finite base greater than one.
     * @param compareValue A positive finite target value.
     *
     * @return The greatest integer k satisfying base^k <= compareValue.
     *
     * @throws std::invalid_argument If the base or target is outside
     *         the supported domain.
     * @throws std::overflow_error If the exponent search range is exceeded.
     *
     * @note Delegates computation to exponentSearch().
     * @warning Inherits the numerical limitations of exponentSearch().
     *
     * @par Complexity
     * Time: O(1 + log^2(1 + |k|)).
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::hdpe(2, 1000);  // 9
     * arithmetic::hdpe(2, 8);     // 3
     * arithmetic::hdpe(2, 0.2);   // -3
     * @endcode
     */
    template <typename V1, typename V2>
    int hdpe(V1 base, V2 compareValue);

    /**
     * @brief Finds the smallest integer exponent whose corresponding
     *        power is greater than or equal to the target value.
     *
     * @param base A finite base greater than one.
     * @param compareValue A positive finite target value.
     *
     * @return The smallest integer k satisfying base^k >= compareValue.
     *
     * @throws std::invalid_argument If the base or target is outside
     *         the supported domain.
     * @throws std::overflow_error If the exponent search range is exceeded.
     *
     * @note Delegates computation to exponentSearch().
     * @warning Inherits the numerical limitations of exponentSearch().
     *
     * @par Complexity
     * Time: O(1 + log^2(1 + |k|)).
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::lpge(2, 1000);  // 10
     * arithmetic::lpge(2, 8);     // 3
     * arithmetic::lpge(2, 0.2);   // -2
     * @endcode
     */
    template <typename V1, typename V2>
    int lpge(V1 base, V2 compareValue);

    // Reject bool exponents before they can convert to int.
    template <typename V, typename E,
              std::enable_if_t<mathlib::detail::is_boolean_v<E>, int> = 0>
    auto power(V a, E b) = delete;

}

#include "src/arithmetic/powers.tpp"