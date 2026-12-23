#pragma once

#include <type_traits>
#include <variant>

#include "mathlib/core/types/types.hpp"

namespace arithmetic {

    /**
     * @brief Calculates the sum of two numbers.
     *
     * @param a The first operand.
     * @param b The second operand.
     * @return The sum of a and b.
     *
     * @note The return type is the common type of both operands.
     * @warning Arithmetic overflow is not checked.
     *
     * @code
     * arithmetic::add(2, 3);    // 5
     * arithmetic::add(2, 3.5);  // 5.5
     * @endcode
     */
    template <typename V1, typename V2>
    std::common_type_t<V1, V2> add(V1 a, V2 b);

    /**
     * @brief Calculates the difference between two numbers.
     *
     * @param a The minuend.
     * @param b The subtrahend.
     * @return The result of subtracting b from a.
     *
     * @note The return type is the common type of both operands.
     * @warning Arithmetic overflow and unsigned underflow
     *          are not checked.
     *
     * @code
     * arithmetic::subtract(5, 3);  // 2
     * arithmetic::subtract(3, 5);  // -2
     * @endcode
     */
    template <typename V1, typename V2>
    std::common_type_t<V1, V2> subtract(V1 a, V2 b);

    /**
     * @brief Calculates the absolute value of a number.
     *
     * @param a The input number.
     * @return The absolute value of a.
     *
     * @note Preserves the input type.
     * @warning The minimum representable signed integer may
     *          cause overflow.
     * @warning NaN is not handled correctly.
     *
     * @code
     * arithmetic::abs(-5);    // 5
     * arithmetic::abs(-2.5);  // 2.5
     * @endcode
     */
    template <typename V>
    V abs(V a);

    /**
     * @brief Calculates the absolute difference between two numbers.
     *
     * @param a The first operand.
     * @param b The second operand.
     * @return The absolute value of the difference between a and b.
     *
     * @note The return type is the common type of both operands.
     * @note Uses subtract() and abs().
     * @warning Inherits the numerical limitations of subtract()
     *          and abs().
     * @warning Unsigned operands may produce incorrect results.
     *
     * @code
     * arithmetic::diff(5, 3);  // 2
     * arithmetic::diff(3, 5);  // 2
     * @endcode
     */
    template <typename V1, typename V2>
    std::common_type_t<V1, V2> diff(V1 a, V2 b);

    /**
     * @brief Calculates the product of two numbers.
     *
     * @param a The first operand.
     * @param b The second operand.
     * @return The product of a and b.
     *
     * @note The return type is the common type of both operands.
     * @warning Arithmetic overflow is not checked.
     *
     * @code
     * arithmetic::mul(3, 4);    // 12
     * arithmetic::mul(2, 2.5);  // 5.0
     * @endcode
     */
    template <typename V1, typename V2>
    std::common_type_t<V1, V2> mul(V1 a, V2 b);

    /**
     * @brief Calculates the remainder of a division.
     *
     * @param a The dividend.
     * @param b The non-zero divisor.
     * @return The remainder obtained after dividing a by b.
     *
     * @throws std::invalid_argument If b == 0.
     *
     * @note The return type is the common type of both operands.
     * @note Supports integral and floating-point operands.
     * @note Uses truncation toward zero for the quotient.
     * @note A non-zero remainder normally has the sign of
     *       the dividend.
     *
     * @warning Floating-point precision errors may occur.
     * @warning Floating-point quotients outside the long long
     *          range are not supported.
     * @warning Non-finite floating-point inputs are not supported.
     * @warning Signed integer division overflow is not checked.
     *
     * @code
     * arithmetic::mod(7, 3);    // 1
     * arithmetic::mod(-7, 3);   // -1
     * arithmetic::mod(7.5, 2);  // 1.5
     * @endcode
     */
    template <typename V1, typename V2>
    std::common_type_t<V1, V2> mod(V1 a, V2 b);

    /**
     * @brief Calculates the quotient of two numbers.
     *
     * @param a The dividend.
     * @param b The non-zero divisor.
     * @return The quotient obtained by dividing a by b.
     *
     * @throws std::invalid_argument If b == 0.
     *
     * @note If the common type is integral, returns a std::variant
     *       containing either the common integral type or double.
     * @note Exact integral quotients use the integral alternative.
     * @note Fractional quotients use the double alternative.
     * @note Floating-point common types are returned directly.
     * @note Uses mod() to determine whether integral division
     *       produces a remainder.
     *
     * @warning Arithmetic overflow is not checked.
     * @warning Large integral operands may lose precision when
     *          converted to double.
     *
     * @code
     * auto a = arithmetic::div(10, 2);
     * std::get<int>(a);     // 5
     *
     * auto b = arithmetic::div(5, 2);
     * std::get<double>(b);  // 2.5
     *
     * arithmetic::div(5.0, 2);  // 2.5
     * @endcode
     */
    template <typename V1, typename V2>
    std::conditional_t<std::is_integral_v<std::common_type_t<V1, V2>>,
                       std::variant<std::common_type_t<V1, V2>, double>,
                       std::common_type_t<V1, V2>>
    div(V1 a, V2 b);

    /**
     * @brief Calculates the multiplicative inverse of a number.
     *
     * @param a The non-zero input number.
     * @return The reciprocal of a, equivalent to 1 divided by a.
     *
     * @throws std::invalid_argument If a == 0.
     *
     * @note Uses div().
     * @note The return type is deduced from div(1, a).
     * @note Integral inputs return a std::variant containing
     *       either the common integral type or double.
     * @note Floating-point inputs preserve their type.
     *
     * @warning Inherits the numerical limitations of div().
     *
     * @code
     * auto a = arithmetic::reciprocal(2);
     * std::get<double>(a);  // 0.5
     *
     * arithmetic::reciprocal(4.0);  // 0.25
     * @endcode
     */
    template <typename V>
    auto reciprocal(V a);

    /**
     * @brief Determines the sign of a number.
     *
     * @param a The input number.
     * @return 1 if a is positive, -1 if a is negative,
     *         or 0 if a is zero.
     *
     * @note Always returns int regardless of the input type.
     * @warning NaN is not handled correctly and returns zero.
     *
     * @code
     * arithmetic::sgn(5);   // 1
     * arithmetic::sgn(-5);  // -1
     * arithmetic::sgn(0);   // 0
     * @endcode
     */
    template <typename V>
    int sgn(V a);

    /**
     * @brief Calculates the additive inverse of a number.
     *
     * @param a The input number.
     * @return The negation of a.
     *
     * @note Preserves the input type.
     * @note Uses mul() with a multiplier of -1.
     *
     * @warning The minimum representable signed integer may
     *          cause overflow.
     * @warning Unsigned types cannot represent negative results.
     *
     * @code
     * arithmetic::negate(5);   // -5
     * arithmetic::negate(-5);  // 5
     * arithmetic::negate(0);   // 0
     * @endcode
     */
    template <typename V>
    V negate(V a);

    /**
     * @brief Calculates the finite summation of a callable expression.
     *
     * @tparam Func The type of the callable expression.
     *
     * @param ll The inclusive lower summation limit.
     * @param ul The inclusive upper summation limit.
     * @param f The callable expression evaluated at each index.
     *
     * @return The sum of f(i) for all integer indices from ll to ul.
     *
     * @note Both summation limits are inclusive.
     * @note Negative summation limits are supported.
     * @note Returns zero if ll > ul.
     * @note The return type is deduced from decltype(f(0)).
     * @note Supports compatible functions, function objects,
     *       and capturing or non-capturing lambdas.
     *
     * @pre The callable must accept an integer argument.
     * @pre The result type must support initialization from zero
     *      and compound addition.
     *
     * @warning Accumulator overflow is not checked.
     * @warning Floating-point accumulation errors may occur.
     * @warning An upper limit equal to INT_MAX may cause
     *          signed integer overflow.
     *
     * @par Complexity
     * Time: O(n), assuming constant-time callable evaluation.
     * Auxiliary space: O(1).
     *
     * @code
     * arithmetic::sigma(1, 5, [](int i) {
     *     return i;
     * });  // 15
     *
     * arithmetic::sigma(1, 3, [](int i) {
     *     return i * i;
     * });  // 14
     * @endcode
     */
    template <typename Func>
    auto sigma(int ll, int ul, Func f);

    /**
     * @brief Calculates the product of a function over an inclusive
     *        integer interval.
     *
     * @tparam Func The callable type representing the function
     *         to be evaluated.
     *
     * @param ll The lower limit of the product.
     * @param ul The upper limit of the product.
     * @param f The callable evaluated at each integer index.
     *
     * @return The product of f(i) for all integer indices
     *         from ll to ul, inclusive.
     *         The return type is deduced from decltype(f(0)).
     *
     * @note Supports positive, negative, and zero indices.
     * @note Both the lower and upper limits are inclusive.
     * @note Returns the multiplicative identity (1) when ll > ul.
     * @note Returns f(ll) when ll == ul.
     * @note Supports lambda expressions, function pointers,
     *       and compatible function objects.
     * @note The callable must accept an integer argument.
     * @note The return type of the callable must support
     *       initialization from 1 and multiplication assignment.
     * @note Exceptions thrown by the callable are propagated
     *       to the caller.
     *
     * @warning Arithmetic overflow and underflow are not checked.
     * @warning Floating-point rounding errors may accumulate
     *          over successive multiplications.
     * @warning Large intervals may result in long execution times.
     * @warning An upper limit equal to INT_MAX may cause signed
     *          integer overflow in the iteration counter.
     * @warning The callable's return type determines the
     *          precision and representable range of the result.
     *
     * @par Return type deduction
     * The return type is deduced from decltype(f(0)).
     * - Callable returning int: int.
     * - Callable returning long long: long long.
     * - Callable returning float: float.
     * - Callable returning double: double.
     * - Callable returning long double: long double.
     *
     * @par Complexity
     * Time: O(n), assuming constant-time callable evaluation
     * and multiplication, where n = max(0, ul - ll + 1).
     * Auxiliary space: O(1), excluding callable-specific storage.
     *
     * @code
     * // Product of integers from 1 to 5
     * arithmetic::pi(1, 5, [](int i) {
     *     return i;
     * }); // 120
     *
     * // Product of squares
     * arithmetic::pi(1, 3, [](int i) {
     *     return i * i;
     * }); // 36
     *
     * // Negative indices
     * arithmetic::pi(-3, -1, [](int i) {
     *     return i;
     * }); // -6
     *
     * // Floating-point product
     * arithmetic::pi(1, 3, [](int i) {
     *     return 0.5 * i;
     * }); // 0.75
     *
     * // Empty product
     * arithmetic::pi(5, 1, [](int i) {
     *     return i;
     * }); // 1
     *
     * // Single-element product
     * arithmetic::pi(3, 3, [](int i) {
     *     return i;
     * }); // 3
     *
     * // Capturing lambda
     * int k = 2;
     * arithmetic::pi(1, 3, [k](int i) {
     *     return k * i;
     * }); // 48
     * @endcode
     */
    template <typename Func>
    auto pi(int ll, int ul, Func f);

    // Reject bool bounds instead of silently converting them to int.
    template <typename L, typename U, typename Func,
              std::enable_if_t<mathlib::detail::is_boolean_v<L> ||
                                   mathlib::detail::is_boolean_v<U>, int> = 0>
    auto sigma(L ll, U ul, Func f) = delete;

    template <typename L, typename U, typename Func,
              std::enable_if_t<mathlib::detail::is_boolean_v<L> ||
                                   mathlib::detail::is_boolean_v<U>, int> = 0>
    auto pi(L ll, U ul, Func f) = delete;

}

#include "src/arithmetic/basic.tpp"