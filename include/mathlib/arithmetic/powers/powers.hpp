#pragma once

#include <type_traits>

#include "mathlib/core/types/types.hpp"

namespace arithmetic {

    /**
     * @brief Raises a real number to an integer exponent.
     *
     * @tparam V The arithmetic type of the base.
     *
     * @param a The base.
     * @param b The integer exponent.
     *
     * @return The value of a raised to the power b.
     *         Returns double for integral base types and preserves
     *         the original type for floating-point bases.
     *
     * @throws std::domain_error If a == 0 and b is negative.
     *
     * @note Only arithmetic base types are accepted.
     *       Non-arithmetic types cause a compile-time error.
     * @note Integral bases return double.
     *       Floating-point bases preserve their type.
     * @note Supports positive, negative, and zero exponents.
     * @note Supports positive, negative, and zero bases.
     * @note Returns 1 when b == 0.
     * @note Defines zero raised to zero as 1.
     * @note Uses repeated multiplication for positive exponents
     *       and repeated division for negative exponents.
     *
     * @warning Arithmetic overflow and underflow are not checked.
     * @warning Floating-point rounding errors may accumulate.
     * @warning Non-finite bases are not explicitly handled.
     * @warning Large integral bases may lose precision when
     *          converted to double.
     * @warning Non-integral exponents may be implicitly truncated
     *          when converted to int.
     * @warning Exponents equal to INT_MIN or INT_MAX may cause
     *          signed integer overflow in the iteration counter.
     * @warning Large exponents may require significant computation time.
     *
     * @par Return type deduction
     * - Integral types: double.
     * - float: float.
     * - double: double.
     * - long double: long double.
     *
     * @par Complexity
     * Time: O(|b|) in the worst case.
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::power(2, 3);     // 8.0
     * arithmetic::power(2, -3);    // 0.125
     * arithmetic::power(-2, 3);    // -8.0
     * arithmetic::power(-2, 4);    // 16.0
     * arithmetic::power(2.5, 2);   // 6.25
     * arithmetic::power(0, 0);     // 1.0
     *
     * // Return type deduction
     * auto a = arithmetic::power(2, 3);     // double
     * auto b = arithmetic::power(2.0f, 3);  // float
     * auto c = arithmetic::power(2.0, 3);   // double
     * auto d = arithmetic::power(2.0L, 3);  // long double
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
     *         Returns double for integral common types and preserves
     *         floating-point common types.
     *
     * @throws std::domain_error If either operand is non-finite.
     * @throws std::domain_error If a == 0 and b is negative.
     * @throws std::domain_error If a is negative and b is non-integral.
     * @throws std::domain_error If a is negative and b is outside
     *         the supported integer exponent range.
     * @throws std::runtime_error If the underlying exponential or
     *         logarithmic series fails to converge.
     *
     * @note Only arithmetic operand types are accepted.
     *       Non-arithmetic types cause a compile-time error.
     * @note Supports positive, negative, and zero exponents.
     * @note Supports fractional exponents for positive bases.
     * @note Negative bases require integer-valued exponents
     *       strictly between INT_MIN and INT_MAX.
     * @note Returns 1 when b == 0 for finite bases.
     * @note Defines zero raised to zero as 1.
     * @note Uses the identity a^b = exp(b * ln(a)) for positive
     *       bases and positive exponents.
     * @note Uses reciprocal exponentiation for negative exponents
     *       with positive bases.
     * @note Delegates negative-base calculations to power().
     * @note Converts both operands to the deduced return type
     *       before performing calculations.
     *
     * @warning Inherits the numerical limitations of exp(),
     *          ln(), and power().
     * @warning Arithmetic overflow and underflow are not checked.
     * @warning Floating-point rounding errors may accumulate.
     * @warning Conversion to the common return type may cause
     *          precision loss, including loss of exponent parity.
     * @warning Large-magnitude exponents may produce inaccurate
     *          results or cause convergence failure.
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
     * Positive bases: O(n^3 + m^3 + k), where n and m are the
     * exponential and logarithmic series iteration counts,
     * and k is the number of logarithmic range-reduction steps.
     *
     * Negative bases: O(|b|).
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
     *
     * // Return type deduction
     * auto a = arithmetic::power_d(2, 3);        // double
     * auto b = arithmetic::power_d(2.0f, 3.5f);  // float
     * auto c = arithmetic::power_d(2, 3.5);      // double
     * auto d = arithmetic::power_d(2.0L, 3.5L);  // long double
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
     *         Returns double for integral types and preserves
     *         floating-point types.
     *
     * @note Delegates computation to power().
     * @note Supports positive, negative, and zero inputs.
     *
     * @warning Arithmetic overflow and underflow are not checked.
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
     *         Returns double for integral types and preserves
     *         floating-point types.
     *
     * @note Delegates computation to power().
     * @note Supports positive, negative, and zero inputs.
     *
     * @warning Arithmetic overflow and underflow are not checked.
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


    // Reject bool exponents before they can convert to int.
    template <typename V, typename E,
              std::enable_if_t<mathlib::detail::is_boolean_v<E>, int> = 0>
    auto power(V a, E b) = delete;

}

#include "src/arithmetic/powers.tpp"