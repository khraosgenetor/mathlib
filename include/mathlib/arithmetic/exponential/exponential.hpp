#pragma once

#include <type_traits>

namespace arithmetic {

    /**
     * @brief Calculates the natural logarithm of a number.
     *
     * @param a A positive finite number.
     * @return The natural logarithm of a.
     *
     * @throws std::domain_error If a is non-positive or non-finite.
     * @throws std::runtime_error If the series fails to converge.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Uses the Maclaurin series with range reduction.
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
     * @throws std::domain_error If a <= 0, b <= 0, b == 1,
     *         or either operand is non-finite.
     * @throws std::runtime_error If the logarithmic series fails
     *         to converge.
     *
     * @note The second operand represents the base.
     * @note Integral common types return double.
     *       Floating-point common types are preserved.
     * @note Uses the change-of-base formula.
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
     * @throws std::domain_error If a is non-positive or non-finite.
     * @throws std::runtime_error If the underlying series fails to converge.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Uses log() with a fixed base of 2.
     * @warning Inherits the numerical limitations of log() and ln().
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
     * @throws std::domain_error If a is non-positive or non-finite.
     * @throws std::runtime_error If the underlying series fails to converge.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Uses log() with a fixed base of 10.
     * @warning Inherits the numerical limitations of log() and ln().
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
     * @param a The exponent.
     * @return Euler's number raised to the power a.
     *
     * @throws std::runtime_error If the series fails to converge.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Uses the Maclaurin series.
     * @warning Large-magnitude and non-finite inputs are not
     *          reliably supported.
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
     * @param a The exponent.
     * @return Two raised to the power a.
     *
     * @throws std::runtime_error If the underlying series fails
     *         to converge.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Uses exp() and ln().
     * @warning Inherits the numerical limitations of exp() and ln().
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
     * @param a The exponent.
     * @return Ten raised to the power a.
     *
     * @throws std::runtime_error If the underlying series fails
     *         to converge.
     *
     * @note Integral inputs return double.
     *       Floating-point inputs preserve their type.
     * @note Uses exp() and ln().
     * @warning Inherits the numerical limitations of exp() and ln().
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