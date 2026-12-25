#pragma once

#include <type_traits>

namespace arithmetic {

    /**
     * @brief Calculates the natural logarithm of a number.
     *
     * @param a A positive finite number.
     * @return The natural logarithm of a.
     *
     * @throws std::domain_error If a is non-positive.
     * @throws std::invalid_argument If a is NaN or positive infinity.
     * @throws std::runtime_error If the logarithmic series fails to converge
     *         within 1000 iterations or produces non-finite intermediates.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Uses binary range reduction and the arctanh Maclaurin
     *       series with a term recurrence.
     * @note Centers the reduced argument in [1/sqrt(2), sqrt(2)).
     *       This avoids cancellation near one and improves convergence.
     * @warning Floating-point rounding errors remain possible.
     *
     * @par Complexity
     * Time: O(1 + n + log^2(1 + |k|)), where n is the number of
     * terms and k is the binary range-reduction exponent.
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::ln(1);   // 0
     * arithmetic::ln(2);   // approximately 0.693147
     * @endcode
     */
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> ln(V a);

    /**
     * @brief Calculates the logarithm of a number to a specified base.
     *
     * @param a The positive finite number whose logarithm is calculated.
     * @param b The positive finite base, which must not equal one.
     * @return The logarithm of a to base b.
     *
     * @throws std::domain_error If a <= 0, b <= 0, or b == 1.
     * @throws std::invalid_argument If either operand is NaN or
     *         positive infinity and passes domain validation.
     * @throws std::runtime_error If an underlying logarithmic series
     *         fails to converge or produces non-finite intermediates.
     *
     * @note Integral common types return double.
     *       Floating-point common types are preserved.
     * @note Uses the change-of-base formula.
     * @warning Inherits the numerical limitations of ln().
     *
     * @par Complexity
     * Time: O(1 + p + q + log^2(1 + |k1|) + log^2(1 + |k2|)),
     * where p, q and k1, k2 describe the two logarithm evaluations.
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::log(8, 2);     // approximately 3
     * arithmetic::log(100, 10);  // approximately 2
     * @endcode
     */
    template <typename V1, typename V2>
    std::conditional_t<std::is_integral_v<std::common_type_t<V1, V2>>, double,
                       std::common_type_t<V1, V2>>
    log(V1 a, V2 b);

    /**
     * @brief Calculates the base-2 logarithm of a number.
     *
     * @param a A positive finite number.
     * @return The logarithm of a to base 2.
     *
     * @throws std::domain_error If a is non-positive.
     * @throws std::invalid_argument If a is NaN or positive infinity.
     * @throws std::runtime_error If the logarithmic series fails to converge
     *         within 1000 iterations or produces non-finite intermediates.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Divides ln(a) by the stored ln(2) constant.
     * @warning Inherits the numerical limitations of ln().
     *
     * @par Complexity
     * Time: O(1 + n + log^2(1 + |k|)), inherited from ln().
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::log2(8);    // approximately 3
     * arithmetic::log2(1024); // approximately 10
     * arithmetic::log2(0.5);  // approximately -1
     * @endcode
     */
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> log2(V a);

    /**
     * @brief Calculates the base-10 logarithm of a number.
     *
     * @param a A positive finite number.
     * @return The logarithm of a to base 10.
     *
     * @throws std::domain_error If a is non-positive.
     * @throws std::invalid_argument If a is NaN or positive infinity.
     * @throws std::runtime_error If the logarithmic series fails to converge
     *         within 1000 iterations or produces non-finite intermediates.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Uses log() with a fixed base of 10.
     * @warning Inherits the numerical limitations of log() and ln().
     *
     * @par Complexity
     * Time: O(1 + n + log^2(1 + |k|)), treating ln(10) as constant.
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::log10(100);  // approximately 2
     * arithmetic::log10(1000); // approximately 3
     * arithmetic::log10(0.1);  // approximately -1
     * @endcode
     */
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> log10(V a);

    /**
     * @brief Calculates Euler's number raised to a given exponent.
     *
     * @param a A finite exponent.
     * @return Euler's number raised to the power a.
     *
     * @throws std::domain_error If a is non-finite.
     * @throws std::overflow_error If the remaining range-reduction exponent
     *         cannot be represented as int.
     * @throws std::runtime_error If the series fails to converge within
     *         1000 iterations or produces non-finite intermediates.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Uses binary range reduction, the exponential Maclaurin
     *       series with a term recurrence, and binary exponentiation.
     * @note On binary floating-point formats, uses conservative range
     *       bounds and splits scaling near overflow and underflow boundaries.
     * @warning Results outside the representable range may be infinity
     *          or zero. Correct rounding is not guaranteed.
     *
     * @par Complexity
     * Time: O(1 + n + log(1 + |k|)), where n is the number of
     * terms and k is the binary range-reduction exponent.
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::exp(0);   // 1
     * arithmetic::exp(1);   // approximately 2.718282
     * @endcode
     */
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> exp(V a);

    /**
     * @brief Calculates two raised to a given exponent.
     *
     * @param a A finite exponent.
     * @return Two raised to the power a.
     *
     * @throws std::domain_error If a is non-finite.
     * @throws std::overflow_error If a range-reduction exponent is unsupported.
     * @throws std::runtime_error If an underlying series fails to converge
     *         or produces non-finite intermediates.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Uses exp(a * LN2) with the stored ln(2) constant.
     * @warning Inherits the numerical limitations of exp().
     *
     * @par Complexity
     * Time: O(1 + n + log(1 + |k|)), inherited from exp().
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::exp2(3);    // approximately 8
     * arithmetic::exp2(-2);   // approximately 0.25
     * @endcode
     */
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> exp2(V a);

    /**
     * @brief Calculates ten raised to a given exponent.
     *
     * @param a A finite exponent.
     * @return Ten raised to the power a.
     *
     * @throws std::domain_error If a is non-finite.
     * @throws std::overflow_error If a range-reduction exponent is unsupported.
     * @throws std::runtime_error If an underlying series fails to converge
     *         or produces non-finite intermediates.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Uses the identity exp(a * ln(10)).
     * @warning Inherits the numerical limitations of exp() and ln().
     *
     * @par Complexity
     * Time: O(1 + n + log(1 + |k|)), treating ln(10) as constant.
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::exp10(3);    // approximately 1000
     * arithmetic::exp10(-2);   // approximately 0.01
     * @endcode
     */
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> exp10(V a);

}

#include "src/arithmetic/exponential.tpp"