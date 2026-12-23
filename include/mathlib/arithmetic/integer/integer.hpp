#pragma once

#include <type_traits>

#include "mathlib/core/types/types.hpp"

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

    /**
     * @brief Computes the greatest common divisor of two integers.
     *
     * Uses the recursive Euclidean algorithm to determine the greatest
     * common divisor of the non-negative magnitudes of two integral
     * operands.
     *
     * @tparam V1 Integral type of the first operand, excluding bool.
     * @tparam V2 Integral type of the second operand, excluding bool.
     *
     * @param a First integer operand.
     * @param b Second integer operand.
     *
     * @return The non-negative greatest common divisor of a and b,
     *         represented by the unsigned equivalent of their common
     *         numeric type as determined by std::common_type_t.
     *
     * @par Mathematical definition
     * @f[
     * \gcd(a,b)=\gcd(|a|,|b|)
     * @f]
     *
     * The Euclidean recurrence is defined as:
     *
     * @f[
     * \gcd(a,b)=
     * \begin{cases}
     * a, & b=0,\\
     * \gcd(b,a\bmod b), & b\neq 0.
     * \end{cases}
     * @f]
     *
     * @note Supports signed and unsigned integral operands, including
     *       combinations of different integral types.
     * @note Negative operands are converted to unsigned magnitudes
     *       before evaluating the Euclidean recurrence.
     * @note Unsigned magnitude conversion avoids signed overflow when
     *       handling the minimum representable signed integer.
     * @note If exactly one operand is zero, the magnitude of the
     *       non-zero operand is returned.
     * @note gcd(0, 0) returns zero by convention.
     * @note Operand ordering does not affect the mathematical result.
     * @note No explicit operand sorting is required.
     * @note Uses the built-in remainder operator rather than mod().
     * @note Does not depend on std::gcd().
     *
     * @warning Floating-point, boolean, and non-integral operands
     *          are rejected at compile time.
     * @warning Invalid template arguments may produce type-trait
     *          diagnostics before reaching the static assertion.
     * @warning The return type is always unsigned, even when both
     *          operands are signed.
     * @warning The exact return type may vary across platforms due
     *          to differences in integral type widths and promotion.
     * @warning Uses recursive evaluation and therefore requires
     *          additional call-stack storage.
     *
     * @par Complexity
     * Time complexity: O(log(min(|a|, |b|))) for non-zero operands.
     *
     * Auxiliary space complexity: O(log(min(|a|, |b|))) due to
     * recursive function calls.
     *
     * Zero-operand cases require constant time and auxiliary space.
     *
     * @par Examples
     * @code
     * arithmetic::gcd(12, 18);       // 6
     * arithmetic::gcd(48, 36);       // 12
     * arithmetic::gcd(7, 13);        // 1
     * arithmetic::gcd(-12, 18);      // 6
     * arithmetic::gcd(-12, -18);     // 6
     * arithmetic::gcd(0, 15);        // 15
     * arithmetic::gcd(15, 0);        // 15
     * arithmetic::gcd(0, 0);         // 0
     * arithmetic::gcd(-12, 18ULL);   // 6
     * @endcode
     *
     * @see lcm()
     */
    template <typename V1, typename V2>
    std::make_unsigned_t<std::common_type_t<V1, V2>> gcd(V1 a, V2 b);

    /**
     * @brief Computes the least common multiple of two integers.
     *
     * Evaluates the least common multiple using the greatest common
     * divisor of the unsigned magnitudes of both operands.
     *
     * @tparam V1 Integral type of the first operand, excluding bool.
     * @tparam V2 Integral type of the second operand, excluding bool.
     *
     * @param a First integer operand.
     * @param b Second integer operand.
     *
     * @return The non-negative least common multiple, represented
     *         by the unsigned equivalent of the common operand type.
     *
     * @throws std::overflow_error If the mathematical result exceeds
     *         the maximum representable value of the return type.
     *
     * @par Mathematical definition
     * @f[
     * \operatorname{lcm}(a,b)=
     * \begin{cases}
     * 0, & a=0 \text{ or } b=0,\\
     * \dfrac{|a|}{\gcd(a,b)}|b|, & \text{otherwise}.
     * \end{cases}
     * @f]
     *
     * @note Supports signed and unsigned integral operands.
     * @note Supports mixed integral types.
     * @note Negative operands are converted to unsigned magnitudes.
     * @note Handles minimum signed integer magnitudes without
     *       signed overflow.
     * @note Returns zero if either operand is zero.
     * @note Division is performed before multiplication to avoid
     *       unnecessary intermediate overflow.
     * @note Multiplication is checked against the maximum
     *       representable return value before execution.
     * @note Does not depend on std::lcm().
     *
     * @warning Boolean and non-integral operands are rejected
     *          at compile time.
     * @warning Invalid types may produce type-trait diagnostics
     *          before reaching the static assertion.
     * @warning The return type is always unsigned.
     * @warning Inherits recursive call-stack requirements from gcd().
     * @warning Supported result ranges depend on the promoted
     *          integral type and platform-specific integer widths.
     *
     * @par Complexity
     * Time complexity: O(log(min(|a|, |b|))) for non-zero operands.
     *
     * Auxiliary space complexity: O(log(min(|a|, |b|))) due to
     * recursive greatest common divisor evaluation.
     *
     * Zero-operand cases require constant time and auxiliary space.
     *
     * @par Examples
     * @code
     * arithmetic::lcm(12, 18);       // 36
     * arithmetic::lcm(4, 6);         // 12
     * arithmetic::lcm(7, 13);        // 91
     * arithmetic::lcm(-12, 18);      // 36
     * arithmetic::lcm(-12, -18);     // 36
     * arithmetic::lcm(0, 15);        // 0
     * arithmetic::lcm(0, 0);         // 0
     * arithmetic::lcm(-12, 18ULL);   // 36
     * @endcode
     *
     * @see gcd()
     */
    template <typename V1, typename V2>
    std::make_unsigned_t<std::common_type_t<V1, V2>> lcm(V1 a, V2 b);

    /**
     * @brief Determines whether an integer is prime.
     *
     * Uses trial division to determine whether the input has any
     * positive divisors other than one and itself.
     *
     * @tparam V Integral input type, excluding bool.
     *
     * @param a Integer to evaluate.
     *
     * @return true if the input is prime; false otherwise.
     *
     * @par Mathematical definition
     * @f[
     * \operatorname{isPrime}(n)=
     * \begin{cases}
     * \mathrm{true}, &
     * n>1 \text{ and } \nexists d\in\mathbb{Z}:
     * 2\leq d\leq\sqrt{n},\ d\mid n,\\
     * \mathrm{false}, & \text{otherwise}.
     * \end{cases}
     * @f]
     *
     * @note Negative integers, zero, and one are not prime.
     * @note Two is the only even prime number.
     * @note Even integers greater than two are rejected immediately.
     * @note Only odd potential divisors are evaluated.
     * @note Evaluation terminates immediately upon finding a divisor.
     * @note Uses integer division instead of floating-point square
     *       root evaluation to determine the divisor search boundary.
     * @note Avoids multiplication overflow by checking i <= a / i
     *       instead of i * i <= a.
     * @note Supports signed and unsigned integral types.
     *
     * @warning Boolean and non-integral inputs are rejected at
     *          compile time.
     * @warning Trial division may require significant computation
     *          time for sufficiently large prime numbers.
     * @warning Advanced primality testing algorithms are not
     *          implemented.
     *
     * @par Complexity
     * Worst-case time complexity: O(sqrt(n)).
     *
     * Best-case time complexity: O(1).
     *
     * Auxiliary space complexity: O(1).
     *
     * @par Examples
     * @code
     * arithmetic::isPrime(-7);   // false
     * arithmetic::isPrime(0);    // false
     * arithmetic::isPrime(1);    // false
     * arithmetic::isPrime(2);    // true
     * arithmetic::isPrime(3);    // true
     * arithmetic::isPrime(4);    // false
     * arithmetic::isPrime(17);   // true
     * arithmetic::isPrime(49);   // false
     * arithmetic::isPrime(97);   // true
     * @endcode
     *
     * @see isEven()
     * @see isOdd()
     */
    template <typename V>
    bool isPrime(V a);

    /**
     * @brief Determines whether an integer is even.
     *
     * Evaluates whether the input is exactly divisible by two
     * using the built-in remainder operator.
     *
     * @tparam V Integral input type, excluding bool.
     *
     * @param a Integer to evaluate.
     *
     * @return true if the input is even; false otherwise.
     *
     * @par Mathematical definition
     * @f[
     * \operatorname{isEven}(n)=
     * \begin{cases}
     * \mathrm{true}, & n\bmod 2=0,\\
     * \mathrm{false}, & \text{otherwise}.
     * \end{cases}
     * @f]
     *
     * Equivalently, an integer is even if:
     *
     * @f[
     * n=2k,\quad k\in\mathbb{Z}
     * @f]
     *
     * @note Zero is classified as even.
     * @note Supports positive and negative integers.
     * @note Supports signed and unsigned integral types.
     * @note Supports the entire representable input range.
     * @note Does not require absolute magnitude conversion.
     * @note Uses the built-in remainder operator rather than mod().
     * @note Does not perform floating-point arithmetic.
     * @note Does not require loops or recursive evaluation.
     *
     * @warning Boolean, floating-point, and other non-integral
     *          inputs are rejected at compile time.
     *
     * @par Complexity
     * Time complexity: O(1).
     *
     * Auxiliary space complexity: O(1).
     *
     * @par Examples
     * @code
     * arithmetic::isEven(-5);      // false
     * arithmetic::isEven(-4);      // true
     * arithmetic::isEven(0);       // true
     * arithmetic::isEven(1);       // false
     * arithmetic::isEven(2);       // true
     * arithmetic::isEven(100);     // true
     * arithmetic::isEven(100ULL);  // true
     * @endcode
     *
     * @see isOdd()
     * @see isPrime()
     */
    template <typename V>
    bool isEven(V a);

    /**
     * @brief Determines whether an integer is odd.
     *
     * Evaluates the logical complement of isEven() to determine
     * whether the input is not divisible by two.
     *
     * @tparam V Integral input type, excluding bool.
     *
     * @param a Integer to evaluate.
     *
     * @return true if the input is odd; false otherwise.
     *
     * @par Mathematical definition
     * @f[
     * \operatorname{isOdd}(n)=
     * \begin{cases}
     * \mathrm{true}, & n\bmod 2\neq 0,\\
     * \mathrm{false}, & \text{otherwise}.
     * \end{cases}
     * @f]
     *
     * Equivalently, an integer is odd if:
     *
     * @f[
     * n=2k+1,\quad k\in\mathbb{Z}
     * @f]
     *
     * The relationship between the parity predicates is:
     *
     * @f[
     * \operatorname{isOdd}(n)=
     * \neg\operatorname{isEven}(n)
     * @f]
     *
     * @note Zero is not classified as odd.
     * @note Supports positive and negative integers.
     * @note Supports signed and unsigned integral types.
     * @note Supports the entire representable input range.
     * @note Delegates parity evaluation to isEven().
     * @note Inherits compile-time type validation from isEven().
     * @note Does not require absolute magnitude conversion.
     * @note Does not perform floating-point arithmetic.
     * @note Does not require loops or recursive evaluation.
     *
     * @warning Boolean, floating-point, and other non-integral
     *          inputs are rejected at compile time.
     *
     * @par Complexity
     * Time complexity: O(1).
     *
     * Auxiliary space complexity: O(1).
     *
     * @par Examples
     * @code
     * arithmetic::isOdd(-5);     // true
     * arithmetic::isOdd(-4);     // false
     * arithmetic::isOdd(-1);     // true
     * arithmetic::isOdd(0);      // false
     * arithmetic::isOdd(1);      // true
     * arithmetic::isOdd(2);      // false
     * arithmetic::isOdd(99ULL);  // true
     * @endcode
     *
     * @see isEven()
     * @see isPrime()
     */
    template <typename V>
    bool isOdd(V a);


    // Reject bool arguments before they can convert to int.
    template <typename V,
              std::enable_if_t<mathlib::detail::is_boolean_v<V>, int> = 0>
    unsigned long long factorial(V a) = delete;

    template <typename V,
              std::enable_if_t<mathlib::detail::is_boolean_v<V>, int> = 0>
    long double factorial_d(V a) = delete;

}

#include "src/arithmetic/integer.tpp"