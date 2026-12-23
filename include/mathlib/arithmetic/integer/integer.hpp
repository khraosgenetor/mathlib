#pragma once

namespace arithmetic {

    /**
     * @brief Calculates the factorial of a non-negative integer.
     *
     * @param a The non-negative integer.
     * @return The factorial of a as an unsigned long long.
     *
     * @throws std::invalid_argument If a is negative.
     * @throws std::overflow_error If the result exceeds the
     *         maximum representable unsigned long long value.
     *
     * @note Returns 1 when a == 0.
     * @note Produces exact integer results within its supported range.
     * @note Supports inputs from 0 to 20 on systems with
     *       a 64-bit unsigned long long.
     *
     * @par Complexity
     * Time: O(a).
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::factorial(0);   // 1
     * arithmetic::factorial(5);   // 120
     * arithmetic::factorial(10);  // 3628800
     * @endcode
     */
    inline unsigned long long factorial(int a);

    /**
     * @brief Calculates the factorial using extended floating-point
     *        precision.
     *
     * @param a The non-negative integer.
     * @return The factorial of a as a long double.
     *
     * @throws std::invalid_argument If a is negative.
     * @throws std::overflow_error If the result exceeds the
     *         maximum representable long double value.
     *
     * @note Returns 1 when a == 0.
     * @note Supports larger factorials than factorial().
     *
     * @warning Large factorials may lose integer precision.
     * @warning The maximum supported input depends on the
     *          platform's long double representation.
     * @warning Non-integral arguments may be implicitly truncated.
     *
     * @par Complexity
     * Time: O(a).
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::factorial_d(5);    // 120
     * arithmetic::factorial_d(21);   // approximately 5.10909e19
     * arithmetic::factorial_d(100);  // approximately 9.33262e157
     * @endcode
     */
    inline long double factorial_d(int a);

}

#include "src/arithmetic/integer.tpp"