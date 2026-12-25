#pragma once

#include <type_traits>

#include "mathlib/core/types/types.hpp"

namespace arithmetic {
    /**
     * @brief Calculates the nth root of a real number.
     *
     * @tparam V The arithmetic type of the input.
     *
     * @param a The radicand.
     * @param n The non-zero integer root index.
     *
     * @return The value of a raised to the power 1/n.
     *         Returns double for integral types and preserves
     *         floating-point types.
     *
     * @throws std::domain_error If n == 0.
     * @throws std::domain_error If a is negative and n is even.
     * @throws std::domain_error If a == 0 and n is negative.
     * @throws std::domain_error If a is non-finite.
     * @throws std::runtime_error If the underlying exponential
     *         or logarithmic series fails to converge.
     *
     * @note Only arithmetic input types are accepted.
     *       Non-arithmetic types cause a compile-time error.
     * @note Supports positive and negative integer root indices.
     * @note Negative radicands require odd root indices.
     * @note Negative root indices produce reciprocal roots.
     * @note Returns zero when a == 0 and n is positive.
     * @note Uses the identity a^(1/n) through power_d().
     * @note Negative radicands are handled separately using
     *       the magnitude of the radicand and restoring its sign.
     *
     * @warning Inherits the numerical limitations of power_d(),
     *          exp(), ln(), and power().
     * @warning Arithmetic overflow and underflow are not checked.
     * @warning Floating-point rounding errors may accumulate.
     * @warning Large integral inputs may lose precision when
     *          converted to double.
     * @warning Non-integral root indices may be implicitly
     *          truncated when converted to int.
     * @warning Large-magnitude root indices may cause precision
     *          loss when calculating the reciprocal exponent.
     *
     * @par Return type deduction
     * - Integral types: double.
     * - float: float.
     * - double: double.
     * - long double: long double.
     *
     * @par Complexity
     * Time: O(1 + p + q + log^2(1 + |kl|) + log(1 + |ke|)),
     * where p and q are the logarithmic and exponential series
     * iteration counts, and kl and ke are their range-reduction exponents.
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::nth_root(16, 2);     // approximately 4
     * arithmetic::nth_root(27, 3);     // approximately 3
     * arithmetic::nth_root(32, 5);     // approximately 2
     * arithmetic::nth_root(-27, 3);    // approximately -3
     * arithmetic::nth_root(16, -2);    // approximately 0.25
     * arithmetic::nth_root(-8, -3);    // approximately -0.5
     * arithmetic::nth_root(0, 5);      // 0
     *
     * // Return type deduction
     * auto a = arithmetic::nth_root(16, 2);     // double
     * auto b = arithmetic::nth_root(16.0f, 2);  // float
     * auto c = arithmetic::nth_root(16.0, 2);   // double
     * auto d = arithmetic::nth_root(16.0L, 2);  // long double
     * @endcode
     */
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V>
    nth_root(V a, int n);

    /**
     * @brief Calculates the principal square root of a real number.
     *
     * @tparam V The arithmetic type of the input.
     *
     * @param a The non-negative radicand.
     *
     * @return The non-negative square root of a.
     *         Returns double for integral types and preserves
     *         floating-point types.
     *
     * @throws std::domain_error If a is negative or non-finite.
     * @throws std::runtime_error If the underlying exponential
     *         or logarithmic series fails to converge.
     *
     * @note Only arithmetic input types are accepted.
     *       Non-arithmetic types cause a compile-time error.
     * @note Delegates computation to nth_root(a, 2).
     * @note Returns zero when a == 0.
     * @note Returns the principal, non-negative square root.
     *
     * @warning Inherits the numerical limitations of nth_root().
     * @warning Arithmetic overflow and underflow are not checked.
     * @warning Floating-point rounding errors may accumulate.
     * @warning Large integral inputs may lose precision when
     *          converted to double.
     *
     * @par Return type deduction
     * - Integral types: double.
     * - float: float.
     * - double: double.
     * - long double: long double.
     *
     * @par Complexity
     * Time: O(1 + p + q + log^2(1 + |kl|) + log(1 + |ke|)),
     * where p and q are the logarithmic and exponential series
     * iteration counts, and kl and ke are their range-reduction exponents.
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::sqrt(16);      // approximately 4
     * arithmetic::sqrt(2);       // approximately 1.41421
     * arithmetic::sqrt(0.25);    // approximately 0.5
     * arithmetic::sqrt(0);       // 0
     *
     * // Return type deduction
     * auto a = arithmetic::sqrt(16);     // double
     * auto b = arithmetic::sqrt(16.0f);  // float
     * auto c = arithmetic::sqrt(16.0);   // double
     * auto d = arithmetic::sqrt(16.0L);  // long double
     * @endcode
     */
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> sqrt(V a);

    /**
     * @brief Calculates the real cube root of a real number.
     *
     * @tparam V The arithmetic type of the input.
     *
     * @param a The radicand.
     *
     * @return The real cube root of a.
     *         Returns double for integral types and preserves
     *         floating-point types.
     *
     * @throws std::domain_error If a is non-finite.
     * @throws std::runtime_error If the underlying exponential
     *         or logarithmic series fails to converge.
     *
     * @note Only arithmetic input types are accepted.
     *       Non-arithmetic types cause a compile-time error.
     * @note Delegates computation to nth_root(a, 3).
     * @note Supports positive, negative, and zero inputs.
     * @note Preserves the sign of non-zero radicands.
     * @note Returns zero when a == 0.
     *
     * @warning Inherits the numerical limitations of nth_root().
     * @warning Arithmetic overflow and underflow are not checked.
     * @warning Floating-point rounding errors may accumulate.
     * @warning Large integral inputs may lose precision when
     *          converted to double.
     *
     * @par Return type deduction
     * - Integral types: double.
     * - float: float.
     * - double: double.
     * - long double: long double.
     *
     * @par Complexity
     * Time: O(1 + p + q + log^2(1 + |kl|) + log(1 + |ke|)),
     * where p and q are the logarithmic and exponential series
     * iteration counts, and kl and ke are their range-reduction exponents.
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::cbrt(27);       // approximately 3
     * arithmetic::cbrt(-27);      // approximately -3
     * arithmetic::cbrt(0.125);    // approximately 0.5
     * arithmetic::cbrt(-0.125);   // approximately -0.5
     * arithmetic::cbrt(0);        // 0
     *
     * // Return type deduction
     * auto a = arithmetic::cbrt(27);     // double
     * auto b = arithmetic::cbrt(27.0f);  // float
     * auto c = arithmetic::cbrt(27.0);   // double
     * auto d = arithmetic::cbrt(27.0L);  // long double
     * @endcode
     */
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> cbrt(V a);

    // Reject bool indices before they can convert to int.
    template <typename V, typename N,
              std::enable_if_t<mathlib::detail::is_boolean_v<N>, int> = 0>
    auto nth_root(V a, N n) = delete;

}

#include "src/arithmetic/roots.tpp"