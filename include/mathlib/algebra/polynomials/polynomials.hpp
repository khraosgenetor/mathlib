#pragma once

#include <cstddef>
#include <optional>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#include "mathlib/core/core.hpp"

namespace algebra {

    template <typename T>
    class Polynomial;

    /**
     * @brief Result type for polynomial operations that may require
     * fractional coefficients.
     *
     * Integral input types may produce either an integral polynomial
     * or a double-coefficient polynomial. Floating-point types are
     * preserved.
     *
     * @tparam T Input coefficient type.
     */
    template <typename T>
    using PromotedPolynomial =
        std::conditional_t<std::is_integral_v<T>,
                           std::variant<Polynomial<T>, Polynomial<double>>,
                           Polynomial<T>>;

    /**
     * @brief Result type for scalar operations that may require promotion.
     *
     * Integral input types may return either type T or double.
     * Floating-point input types are preserved.
     *
     * @tparam T Input coefficient type.
     */
    template <typename T>
    using PromotedScalar =
        std::conditional_t<std::is_integral_v<T>, std::variant<T, double>, T>;

    /**
     * @brief Result type for polynomial quotient and remainder.
     *
     * Both polynomials in the returned pair share the same coefficient
     * type. Integral inputs may produce a pair of integral polynomials
     * or a pair of double-coefficient polynomials.
     *
     * @tparam T Input coefficient type.
     */
    template <typename T>
    using PromotedDivisionResult = std::conditional_t<
        std::is_integral_v<T>,
        std::variant<std::pair<Polynomial<T>, Polynomial<T>>,
                     std::pair<Polynomial<double>, Polynomial<double>>>,
        std::pair<Polynomial<T>, Polynomial<T>>>;

    /**
     * @brief Represents a dense, univariate polynomial.
     *
     * A polynomial of degree n is represented as
     *
     * @f[
     * P(x) = \sum_{i=0}^{n} a_i x^i
     * @f]
     *
     * where the coefficients are stored in ascending order of exponent.
     * The coefficient at index i corresponds to the coefficient of x^i.
     *
     * Trailing zero coefficients are removed through normalization.
     * The zero polynomial is represented by a single zero coefficient.
     * Its degree is considered undefined.
     *
     * Supports polynomial arithmetic, evaluation, composition,
     * differentiation, integration, integer exponentiation, long
     * division, and recursive Karatsuba multiplication.
     *
     * @tparam T Numeric coefficient type.
     *
     * @note Coefficients are stored using type T. Division and integration
     * may promote integral coefficients to double where required.
     * @warning Integer overflow and floating-point precision loss are
     * not checked automatically by all operations.
     * @warning A polynomial moved from by the implicit move constructor
     * or move assignment may have an empty coefficient vector. Assign a
     * valid polynomial before using mathematical operations on it.
     *
     * @code
     * algebra::Polynomial<int> p({5, 2, 3});
     * algebra::Polynomial<int> q({1, 4});
     *
     * auto sum = p + q;
     * auto product = p * q;
     * auto value = p.evaluate(2);
     * @endcode
     */
    template <typename T>
    class Polynomial {
        static_assert(mathlib::is_numeric_v<T>, "Expected a numeric type.");

      private:
        /**
         * @brief Stores coefficients in ascending order of exponent.
         *
         * The element at index i represents the coefficient of x^i.
         * Interior zero coefficients are preserved.
         */
        std::vector<T> coefficients;

        /**
         * @brief Removes redundant trailing zero coefficients.
         *
         * Repeatedly removes the highest coefficient while it is zero
         * and more than one coefficient remains in the vector.
         *
         * Preserves the mathematical value of the polynomial and
         * maintains its canonical representation.
         *
         * @pre The coefficient vector is nonempty.
         *
         * @note The zero polynomial remains represented by {0}.
         * @note Zero comparisons are exact; no tolerance is applied.
         * @note Best-case time complexity: O(1).
         * @note Worst-case time complexity: O(n).
         * @note Auxiliary space complexity: O(1).
         */
        void normalize();

        /**
         * @brief Splits the polynomial at a specified coefficient index.
         *
         * Decomposes the polynomial into two smaller polynomials:
         *
         * @f[
         * P(x) = A(x) + x^k B(x)
         * @f]
         *
         * where A contains the coefficients below index k and B
         * contains the remaining coefficients, with their indices
         * shifted down by k.
         *
         * @param k Index at which the polynomial is split.
         *
         * @return Pair containing the lower polynomial A and
         * upper polynomial B, respectively.
         *
         * @note If k exceeds the coefficient count, the upper
         * polynomial is zero.
         * @note Both resulting polynomials are normalized.
         * @note Time complexity: O(n).
         * @note Space complexity: O(n).
         */
        std::pair<Polynomial<T>, Polynomial<T>> split(std::size_t k) const;

        /**
         * @brief Multiplies two polynomials using discrete convolution.
         *
         * The coefficients of the resulting polynomial are calculated
         * using
         *
         * @f[
         * c_k = \sum_{i+j=k} a_i b_j
         * @f]
         *
         * Each pair of input coefficients is multiplied and accumulated
         * at the corresponding output index.
         *
         * @param otherPolynomial Polynomial to multiply with.
         * @return Normalized product of the two polynomials.
         *
         * @note Returns the zero polynomial immediately if either
         * operand is zero.
         * @note Best-case time complexity: O(1).
         * @note Worst-case time complexity: O(nm).
         * @note Space complexity: O(n+m).
         *
         * @warning Intermediate coefficient operations may overflow.
         */
        Polynomial<T> multiplyTwoSimplePolynomials(
            const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Multiplies two polynomials using Karatsuba's algorithm.
         *
         * Both polynomials are split at a common index k:
         *
         * @f[
         * P(x) = A(x) + x^k B(x)
         * @f]
         *
         * @f[
         * Q(x) = C(x) + x^k D(x)
         * @f]
         *
         * Three smaller polynomial products are calculated:
         *
         * @f[
         * U = AC
         * @f]
         *
         * @f[
         * V = BD
         * @f]
         *
         * @f[
         * W = (A+B)(C+D)-U-V
         * @f]
         *
         * The final product is reconstructed using
         *
         * @f[
         * PQ = U + x^k W + x^{2k} V
         * @f]
         *
         * Recursive multiplication is dispatched through multiply(),
         * allowing smaller inputs to use discrete convolution.
         *
         * @param otherPolynomial Polynomial to multiply with.
         * @return Normalized product of the two polynomials.
         *
         * @note Supports polynomial operands of unequal degrees.
         * @note Time complexity for equal-sized inputs:
         * O(n^log_2(3)), approximately O(n^1.585).
         *
         * @warning Intermediate coefficient operations may overflow.
         * @warning Floating-point cancellation may cause significant
         * precision loss in the intermediate products.
         */
        Polynomial<T> karatsuba(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Evaluates the polynomial by Horner's method.
         *
         * Starting with the leading coefficient, computes the recurrence
         * @f[
         * r_n=a_n,\qquad r_i=r_{i+1}z+a_i
         * @f]
         *
         * where z is either a scalar of coefficient type T or another
         * polynomial of coefficient type T. In the polynomial case,
         * scalar coefficients are converted to constant polynomials.
         *
         * @tparam U Scalar coefficient type T or Polynomial<T>.
         * @param input Scalar or polynomial substituted for the variable.
         * @return Evaluated scalar or normalized composed polynomial,
         * with the same type as input.
         *
         * @pre The coefficient vector is nonempty.
         * @note Uses n multiply-add steps for a polynomial of degree n.
         * @note Scalar evaluation takes O(n) time and O(1) auxiliary space.
         * @note Polynomial composition uses O(n) polynomial
         * multiplications and additions; their costs depend on the
         * intermediate polynomial degrees.
         * @note Neither the original polynomial nor input is modified.
         * @warning Intermediate coefficient operations may overflow
         * or lose precision.
         * @see evaluate()
         * @see compose()
         */
        template <typename U>
        U horner(const U &input) const;

        /**
         * @brief Checks whether a floating-point value is finite.
         * @param value Value to check.
         * @return True for finite values, false for NaN and infinity.
         */
        static bool isFinite(long double value);

        /**
         * @brief Conservatively pads a root bound before conversion to double.
         * @param bound Positive approximate root bound.
         * @return Padded bound using ordinary IEEE floating-point arithmetic.
         * @throws std::overflow_error If the padded bound exceeds double range.
         * @note Does not require an adjacent-representable-number operation.
         */
        static double padRootBound(long double bound);

        /**
         * @brief Calculates a conservative Cauchy bound for real roots.
         * @return Positive bound containing all real roots, subject to
         * floating-point precision.
         * @throws std::domain_error For zero or nonfinite coefficient input.
         * @throws std::overflow_error If the bound exceeds double range.
         */
        double cauchyRootBound() const;

        /**
         * @brief Evaluates a polynomial for root isolation.
         * @param polynomial Polynomial with finite coefficients.
         * @param x Evaluation point.
         * @return Signed polynomial value and absolute-coefficient sum,
         * both scaled by |x|^n when |x| exceeds one.
         * @throws std::overflow_error If evaluation is not finite.
         * @throws std::underflow_error If all scaled contributions vanish.
         * @note Uses reciprocal Horner evaluation outside [-1, 1] to
         * reduce intermediate overflow risk while preserving the sign.
         */
        static std::pair<long double, long double>
        evaluateForRoots(const Polynomial<long double> &polynomial,
                         long double x);

        /**
         * @brief Isolates a real root in an interval with a sign change.
         * @param polynomial Polynomial with long double coefficients.
         * @param lower Lower interval endpoint.
         * @param upper Upper interval endpoint.
         * @return Approximate root or an endpoint when further subdivision
         * is impossible in long double.
         * @throws std::invalid_argument If bounds are invalid or do not
         * bracket a root.
         * @throws std::overflow_error If evaluation is not finite.
         */
        static long double bisectRoot(const Polynomial<long double> &polynomial,
                                      long double lower, long double upper);

        /**
         * @brief Calculates real roots internally using long double.
         * @return Approximate real roots, including estimated multiplicities.
         * @note Instantiated only for Polynomial<long double>.
         * @warning Closely spaced and ill-conditioned roots may not be
         * numerically distinguishable.
         */
        std::vector<long double> rootsLongDouble() const;

      public:
        /**
         * @brief Constructs a polynomial from a coefficient vector.
         *
         * Coefficients are supplied in ascending order of exponent.
         * The resulting polynomial is normalized by removing
         * redundant trailing zero coefficients.
         *
         * @param vectorArg Vector containing the polynomial coefficients.
         *
         * @note An empty vector constructs the zero polynomial.
         * @note Interior zero coefficients are preserved.
         * @note Time complexity: O(n).
         * @note Space complexity: O(n).
         */
        Polynomial(std::vector<T> vectorArg);

        /**
         * @brief Converts the coefficient type of the polynomial.
         *
         * Converts each stored coefficient from type T to type U,
         * then constructs a normalized polynomial of the target type.
         * Conversion to the existing coefficient type returns a copy.
         *
         * @tparam U Target numeric coefficient type, excluding bool.
         * @return Normalized polynomial with coefficients of type U.
         *
         * @throws std::out_of_range If a coefficient exceeds the target
         * type's supported range or a non-finite coefficient cannot
         * be represented by the target type.
         * @throws std::length_error If the coefficient count exceeds
         * the maximum supported vector size of the target type.
         *
         * @note Floating-point to integral conversion truncates toward
         * zero, with range validation performed before the cast.
         * @note Negative integral values cannot be cast to unsigned
         * coefficient types.
         * @note The original polynomial is not modified.
         * @note Time complexity: O(n).
         * @note Space complexity: O(n).
         * @warning Explicit conversions may lose precision or truncate
         * fractional coefficients. The resulting polynomial degree may
         * decrease if leading coefficients convert to zero.
         */
        template <typename U>
        Polynomial<U> cast() const;

        /**
         * @brief Shifts the coefficients by a signed exponent offset.
         *
         * A positive offset increases each exponent by the offset,
         * inserting zero coefficients at the beginning of the vector.
         * A negative offset decreases each exponent by its magnitude,
         * discarding coefficients whose resulting exponents are negative.
         * A zero offset returns a copy of the original polynomial.
         *
         * @param offset Signed number of coefficient positions to shift.
         * @return Normalized polynomial with the shifted coefficients.
         * @throws std::length_error If a positive offset causes the
         * coefficient count to exceed the maximum supported vector size.
         *
         * @note The original polynomial is not modified.
         * @note Shifting the zero polynomial returns the zero polynomial.
         * @note A negative shift that removes all coefficients returns
         * the zero polynomial.
         * @note Time and space complexity for the zero polynomial: O(1).
         * @note Time and space complexity for a zero or negative offset: O(n).
         * @note Time and space complexity for a positive offset: O(n+k).
         * @note n is the coefficient count and k is the offset magnitude.
         */
        Polynomial<T> shift(int offset) const;

        /**
         * @brief Inserts a coefficient after the specified index.
         *
         * All coefficients following the specified index are shifted
         * one position towards higher exponents.
         *
         * @param index Zero-based coefficient index.
         * @param valueToInsert Coefficient to insert.
         * @return Normalized polynomial containing the inserted coefficient.
         *
         * @throws std::out_of_range If index is greater than or equal to
         * the coefficient count.
         * @throws std::length_error If the resulting coefficient count
         * exceeds the maximum supported vector size.
         * @note The original polynomial is not modified.
         * @note Trailing zero coefficients are removed through normalization.
         * @note Time complexity: O(n).
         * @note Space complexity: O(n).
         */
        Polynomial<T> insertAfter(std::size_t index, T valueToInsert) const;

        /**
         * @brief Inserts multiple copies of a coefficient after the
         * specified index.
         *
         * All coefficients following the specified index are shifted
         * towards higher exponents by the number of inserted coefficients.
         *
         * @param index Zero-based coefficient index.
         * @param copiesToInsert Number of copies to insert.
         * @param valueToInsert Coefficient to insert.
         * @return Normalized polynomial containing the inserted coefficients.
         *
         * @throws std::out_of_range If index is greater than or equal to
         * the coefficient count.
         * @throws std::length_error If the resulting coefficient count
         * exceeds the maximum supported vector size.
         * @note The original polynomial is not modified.
         * @note Trailing zero coefficients are removed through normalization.
         * @note Time complexity: O(n+k).
         * @note Space complexity: O(n+k).
         * @note n is the coefficient count and k is the number of copies.
         */
        Polynomial<T> insertAfter(std::size_t index, std::size_t copiesToInsert,
                                  T valueToInsert) const;

        /**
         * @brief Inserts a coefficient before the specified index.
         *
         * The coefficient at the specified index and all subsequent
         * coefficients are shifted one position towards higher exponents.
         *
         * @param index Zero-based insertion index.
         * @param valueToInsert Coefficient to insert.
         * @return Normalized polynomial containing the inserted coefficient.
         *
         * @throws std::out_of_range If index exceeds the coefficient count.
         * @throws std::length_error If the resulting coefficient count
         * exceeds the maximum supported vector size.
         * @note An index equal to the coefficient count appends the
         * coefficient.
         * @note The original polynomial is not modified.
         * @note Trailing zero coefficients are removed through normalization.
         * @note Time complexity: O(n).
         * @note Space complexity: O(n).
         */
        Polynomial<T> insertBefore(std::size_t index, T valueToInsert) const;

        /**
         * @brief Inserts multiple copies of a coefficient before the
         * specified index.
         *
         * The coefficient at the specified index and all subsequent
         * coefficients are shifted towards higher exponents by the
         * number of inserted coefficients.
         *
         * @param index Zero-based insertion index.
         * @param copiesToInsert Number of copies to insert.
         * @param valueToInsert Coefficient to insert.
         * @return Normalized polynomial containing the inserted coefficients.
         *
         * @throws std::out_of_range If index exceeds the coefficient count.
         * @throws std::length_error If the resulting coefficient count
         * exceeds the maximum supported vector size.
         * @note An index equal to the coefficient count appends the
         * coefficients.
         * @note The original polynomial is not modified.
         * @note Trailing zero coefficients are removed through normalization.
         * @note Time complexity: O(n+k).
         * @note Space complexity: O(n+k).
         * @note n is the coefficient count and k is the number of copies.
         */
        Polynomial<T> insertBefore(std::size_t index,
                                   std::size_t copiesToInsert,
                                   T valueToInsert) const;

        /**
         * @brief Calculates the first derivative of the polynomial.
         *
         * @f[
         * P'(x) = \sum_{i=1}^{n} ia_i x^{i-1}
         * @f]
         *
         * @return Normalized derivative polynomial of coefficient type T.
         * @note Constant and zero polynomials differentiate to zero.
         * @note The original polynomial is not modified.
         * @note Time and space complexity: O(n), where n is the
         * coefficient count.
         * @warning Intermediate coefficient operations may overflow
         * or lose precision. Converting large exponents to narrow
         * integral coefficient types may also lose information.
         */
        Polynomial<T> differentiate() const;

        /**
         * @brief Calculates an antiderivative of the polynomial.
         *
         * @f[
         * F(x) = C+\sum_{i=0}^{n}\frac{a_i}{i+1}x^{i+1}
         * @f]
         *
         * @param constant Constant of integration, defaulting to zero.
         * @return Normalized antiderivative. For integral coefficient
         * types, returns a variant containing Polynomial<T> if all
         * coefficient divisions are exact, or Polynomial<double>
         * otherwise. Floating-point types retain their coefficient type.
         *
         * @throws std::length_error If the resulting coefficient count
         * exceeds the maximum supported vector size.
         *
         * @note The original polynomial is not modified.
         * @note Time and space complexity: O(n), where n is the
         * coefficient count.
         * @warning Promotion to double may lose precision for large
         * integer coefficients.
         */
        PromotedPolynomial<T> integral(T constant = T{0}) const;

        /**
         * @brief Calculates an antiderivative of the polynomial.
         *
         * @param constant Constant of integration, defaulting to zero.
         * @return Antiderivative with the same promotion policy as integral().
         * @note Equivalent to integral(constant), including its
         * exception behavior and complexity.
         * @see integral(T)
         */
        PromotedPolynomial<T> antiDerivative(T constant = T{0}) const;

        /**
         * @brief Evaluates the definite integral over a specified interval.
         *
         * @f[
         * \int_{ll}^{ul} P(x)\,dx = F(ul)-F(ll)
         * @f]
         *
         * where F is an antiderivative with integration constant zero.
         *
         * @param ll Lower integration limit.
         * @param ul Upper integration limit.
         * @return Scalar definite integral. For integral coefficient
         * types, returns a variant containing T or double. A fractional
         * antiderivative or unrepresentable integral intermediate
         * arithmetic promotes the result to double.
         * Floating-point types retain their coefficient type.
         *
         * @throws std::length_error If the antiderivative's coefficient
         * count exceeds the maximum supported vector size.
         *
         * @note Reversing the limits reverses the sign of the integral,
         * subject to floating-point precision.
         * @note Equal finite limits mathematically give zero, but the
         * current evaluation can produce a non-finite result if the
         * antiderivative overflows at the endpoints.
         * @note The original polynomial is not modified.
         * @note Time and space complexity: O(n), where n is the
         * coefficient count.
         * @warning Floating-point evaluation and subtraction may lose
         * precision or overflow. Promotion to double may lose integer
         * precision.
         */
        PromotedScalar<T> integral(T ll, T ul) const;

        /**
         * @brief Adds another polynomial to the current polynomial.
         *
         * For two polynomials P and Q, the resulting coefficients
         * are calculated using
         *
         * @f[
         * c_i = a_i+b_i
         * @f]
         *
         * Missing coefficients are treated as zero.
         *
         * @param otherPolynomial Polynomial to add.
         * @return Normalized sum of the two polynomials.
         *
         * @note Supports operands of unequal degrees.
         * @note Neither operand is modified.
         * @note Time complexity: O(max(n,m)).
         * @note Space complexity: O(max(n,m)).
         */
        Polynomial<T> add(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Subtracts another polynomial from the current polynomial.
         *
         * The resulting coefficients are calculated using
         *
         * @f[
         * c_i = a_i-b_i
         * @f]
         *
         * Missing coefficients are treated as zero.
         *
         * @param otherPolynomial Polynomial to subtract.
         * @return Normalized difference of the two polynomials.
         *
         * @note Supports operands of unequal degrees.
         * @note Neither operand is modified.
         * @note Time complexity: O(max(n,m)).
         * @note Space complexity: O(max(n,m)).
         *
         * @warning Unsigned coefficient types cannot represent
         * negative coefficient results.
         */
        Polynomial<T> subtract(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Multiplies two polynomials using automatic algorithm
         * selection.
         *
         * Returns the zero polynomial if either operand is zero.
         * Uses discrete convolution for floating-point coefficients and
         * when the shorter integral operand contains fewer than 32
         * coefficients. Otherwise, uses Karatsuba multiplication.
         *
         * @param otherPolynomial Polynomial to multiply with.
         * @return Normalized product of the two polynomials.
         *
         * @note Neither operand is modified.
         * @note Best-case time complexity: O(1).
         * @note Constant-polynomial multiplication is linear in the
         * coefficient count of the other operand.
         * @note Convolution takes O(nm) time.
         * @note Balanced integral Karatsuba takes approximately O(n^1.585).
         * @note The 32-coefficient crossover is provisional.
         *
         * @warning Coefficient arithmetic may overflow or lose precision.
         * Floating-point convolution avoids the Karatsuba-specific
         * cancellation mechanism, but remains subject to rounding.
         *
         * @see multiplyTwoSimplePolynomials()
         * @see karatsuba()
         */
        Polynomial<T> multiply(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Performs polynomial long division.
         *
         * Calculates a quotient Q and remainder R satisfying
         *
         * @f[
         * P(x) = D(x)Q(x)+R(x)
         * @f]
         *
         * where R is zero or
         *
         * @f[
         * \deg(R) < \deg(D)
         * @f]
         *
         * Each iteration calculates the next quotient coefficient
         * by dividing the leading coefficient of the current remainder
         * by the leading coefficient of the divisor.
         *
         * The scaled divisor is then subtracted from the remainder
         * at the appropriate exponent offset. The remainder is
         * normalized before the next iteration.
         *
         * @param otherPolynomial Nonzero divisor polynomial.
         *
         * @return Pair containing the normalized quotient and remainder,
         * respectively. For integral coefficient types, returns a variant
         * containing either a pair of polynomials of type T or a pair of
         * polynomials of type double.
         *
         * @throws std::invalid_argument If the divisor is zero.
         * @throws std::domain_error If an iteration fails to
         * eliminate the leading coefficient of the remainder.
         *
         * @note If the dividend has a smaller degree than the divisor,
         * the quotient is zero and the remainder is the dividend.
         * @note Neither operand is modified.
         * @note For n >= m, worst-case time complexity:
         * O((n-m+1)m).
         * @note Space complexity: O(n).
         *
         * @note Integral division restarts with both original operands
         * converted to double if a fractional quotient coefficient is
         * required or an intermediate integer result cannot be represented
         * by T. Floating-point inputs retain their original coefficient type.
         *
         * @warning Conversion to double may lose precision for large
         * integer coefficients.
         *
         * @note Integral leading-coefficient elimination is checked exactly.
         * Floating-point leading residuals must be finite and no greater
         * than 8 times the coefficient type's epsilon relative to the
         * original leading remainder coefficient. Accepted residuals
         * are set to zero before normalization.
         * @warning This tolerance does not bound error in other remainder
         * or quotient coefficients; poorly scaled inputs may still fail.
         */
        PromotedDivisionResult<T>
        divmod(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Returns the quotient of polynomial division.
         *
         * Performs polynomial long division through divmod()
         * and returns the quotient, discarding the remainder.
         *
         * @param otherPolynomial Nonzero divisor polynomial.
         * @return Normalized quotient polynomial, using the same
         * coefficient type selected by divmod(). Integral inputs return
         * a variant of Polynomial<T> and Polynomial<double>.
         *
         * @throws std::invalid_argument If the divisor is zero.
         * @throws std::domain_error If polynomial division fails
         * to eliminate the leading coefficient.
         *
         * @note Has the same time and space complexity as divmod().
         *
         * @see divmod()
         */
        PromotedPolynomial<T>
        divide(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Returns the remainder of polynomial division.
         *
         * Performs polynomial long division through divmod()
         * and returns the remainder, discarding the quotient.
         *
         * @param otherPolynomial Nonzero divisor polynomial.
         * @return Normalized remainder polynomial, using the same
         * coefficient type selected by divmod(). Integral inputs return
         * a variant of Polynomial<T> and Polynomial<double>.
         *
         * @throws std::invalid_argument If the divisor is zero.
         * @throws std::domain_error If polynomial division fails
         * to eliminate the leading coefficient.
         *
         * @note Has the same time and space complexity as divmod().
         *
         * @see divmod()
         */
        PromotedPolynomial<T> mod(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Addition operator for two polynomials.
         * @param otherPolynomial Polynomial to add.
         * @return Sum of the two polynomials.
         * @see add()
         */
        Polynomial<T> operator+(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Adds another polynomial to the current polynomial in place.
         *
         * Replaces the current polynomial with the normalized result
         * of add().
         *
         * @param otherPolynomial Polynomial to add.
         * @return Reference to the modified polynomial.
         *
         * @note Supports self-assignment and chained compound assignments.
         * @note Has the same time and space complexity as add().
         * @see add()
         */
        Polynomial<T> &operator+=(const Polynomial<T> &otherPolynomial);

        /**
         * @brief Subtraction operator for two polynomials.
         * @param otherPolynomial Polynomial to subtract.
         * @return Difference of the two polynomials.
         * @see subtract()
         */
        Polynomial<T> operator-(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Subtracts another polynomial from the current polynomial in
         * place.
         *
         * Replaces the current polynomial with the normalized result
         * of subtract().
         *
         * @param otherPolynomial Polynomial to subtract.
         * @return Reference to the modified polynomial.
         *
         * @note Supports self-assignment and chained compound assignments.
         * @note Has the same time and space complexity as subtract().
         * @see subtract()
         */
        Polynomial<T> &operator-=(const Polynomial<T> &otherPolynomial);

        /**
         * @brief Multiplication operator for two polynomials.
         * @param otherPolynomial Polynomial to multiply with.
         * @return Product of the two polynomials.
         * @see multiply()
         */
        Polynomial<T> operator*(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Multiplies the current polynomial by another polynomial in
         * place.
         *
         * Replaces the current polynomial with the normalized result
         * of multiply().
         *
         * @param otherPolynomial Polynomial to multiply by.
         * @return Reference to the modified polynomial.
         *
         * @note Supports self-assignment and chained compound assignments.
         * @note Has the same time and space complexity as multiply().
         * @see multiply()
         */
        Polynomial<T> &operator*=(const Polynomial<T> &otherPolynomial);

        /**
         * @brief Division operator for two polynomials.
         * @param otherPolynomial Nonzero divisor polynomial.
         * @return Quotient of polynomial division, with the same
         * promotion policy as divide().
         *
         * @throws std::invalid_argument If the divisor is zero.
         * @throws std::domain_error If polynomial division fails.
         *
         * @see divide()
         */
        PromotedPolynomial<T>
        operator/(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Remainder operator for two polynomials.
         * @param otherPolynomial Nonzero divisor polynomial.
         * @return Remainder of polynomial division, with the same
         * promotion policy as mod().
         *
         * @throws std::invalid_argument If the divisor is zero.
         * @throws std::domain_error If polynomial division fails.
         *
         * @see mod()
         */
        PromotedPolynomial<T>
        operator%(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Divides the current polynomial by another polynomial in place.
         *
         * Replaces the current polynomial with the normalized quotient
         * returned by divide().
         *
         * @param otherPolynomial Nonzero divisor polynomial.
         * @return Reference to the modified polynomial.
         *
         * @throws std::invalid_argument If the divisor is zero.
         * @throws std::domain_error If division fails or requires
         * coefficient-type promotion.
         *
         * @note The coefficient type T is preserved.
         * @note The original polynomial remains unchanged if division
         * fails or coefficient-type promotion is required.
         * @note Has the same time and space complexity as divide().
         *
         * @see divide()
         */
        Polynomial<T> &operator/=(const Polynomial<T> &otherPolynomial);

        /**
         * @brief Replaces the current polynomial with the remainder
         * of polynomial division.
         *
         * Calculates the remainder through mod() and assigns it
         * to the current polynomial.
         *
         * @param otherPolynomial Nonzero divisor polynomial.
         * @return Reference to the modified polynomial.
         *
         * @throws std::invalid_argument If the divisor is zero.
         * @throws std::domain_error If division fails or requires
         * coefficient-type promotion.
         *
         * @note The coefficient type T is preserved.
         * @note The original polynomial remains unchanged if division
         * fails or coefficient-type promotion is required.
         * @note Has the same time and space complexity as mod().
         *
         * @see mod()
         */
        Polynomial<T> &operator%=(const Polynomial<T> &otherPolynomial);

        /**
         * @brief Converts the polynomial into a monic polynomial.
         *
         * Divides every coefficient by the leading coefficient
         * so that the resulting polynomial has a leading coefficient
         * of one.
         *
         * @f[
         * Q(x)=\frac{P(x)}{a_n}
         * @f]
         *
         * where a_n is the leading coefficient of the original polynomial.
         *
         * @return Normalized monic polynomial. For integral coefficient
         * types, returns a variant containing Polynomial<T> if division
         * preserves the coefficient type, or Polynomial<double> if
         * promotion is required.
         *
         * @throws std::invalid_argument If the polynomial is zero.
         * @throws std::domain_error If polynomial division fails to
         * eliminate the leading coefficient.
         *
         * @note The original polynomial is not modified.
         * @note Nonzero constant polynomials become the polynomial one.
         * @note Time complexity: O(n).
         * @note Space complexity: O(n).
         * @warning Floating-point division may introduce precision loss.
         *
         * @see divide()
         */
        PromotedPolynomial<T> monic() const;

        /**
         * @brief Calculates the monic greatest common divisor of two
         * polynomials.
         *
         * Uses the Euclidean algorithm based on the recurrence
         *
         * @f[
         * \gcd(P,Q)=\gcd(Q,P\bmod Q)
         * @f]
         *
         * The algorithm iteratively updates the operands until the
         * remainder becomes zero.
         * The final nonzero polynomial is converted to monic form,
         * ensuring a canonical greatest common divisor.
         *
         * @param otherPolynomial Polynomial with which to calculate
         * the greatest common divisor.
         * @return Normalized monic greatest common divisor. For integral
         * coefficient types, returns a variant containing Polynomial<T>
         * or Polynomial<double> if coefficient-type promotion is required.
         *
         * @throws std::domain_error If polynomial division fails to
         * eliminate the leading coefficient.
         *
         * @note Returns the zero polynomial if both operands are zero.
         * @note If only one operand is zero, returns the monic form
         * of the nonzero operand.
         * @note Neither operand is modified.
         * @note Once promotion occurs, subsequent calculations use double.
         * @note Time complexity with ordinary polynomial long division:
         * O(nm) for degrees n and m, excluding constant-degree edge cases.
         * @note Space complexity: O(n+m) for polynomials of degrees n and m.
         * @note Auxiliary call stack complexity: O(1).
         *
         * @warning Floating-point rounding and cancellation may affect
         * remainder calculation and GCD accuracy.
         *
         * @see mod()
         * @see divmod()
         * @see monic()
         */
        PromotedPolynomial<T> gcd(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Calculates the monic least common multiple of two polynomials.
         *
         * Uses the relationship between the greatest common divisor
         * and least common multiple:
         *
         * @f[
         * \operatorname{lcm}(P,Q)=
         * \operatorname{monic}\left(\frac{P}{\gcd(P,Q)}\cdot Q\right)
         * @f]
         *
         * Division is performed before multiplication to reduce intermediate
         * polynomial degrees and the risk of coefficient overflow.
         *
         * @param otherPolynomial Polynomial with which to calculate
         * the least common multiple.
         * @return Normalized monic least common multiple. For integral
         * coefficient types, returns a variant containing Polynomial<T>
         * or Polynomial<double> if coefficient-type promotion is required.
         *
         * @throws std::domain_error If polynomial division fails to
         * eliminate the leading coefficient.
         *
         * @note Returns the zero polynomial if either operand is zero.
         * @note Neither operand is modified.
         * @note Once promotion occurs, subsequent calculations use double.
         * @note Time complexity depends on gcd(), divide(), multiply()
         * and monic().
         * @note Space complexity depends on the intermediate polynomial
         * degrees and multiplication algorithm.
         *
         * @warning Intermediate coefficient operations may overflow.
         * Floating-point rounding and cancellation may affect LCM accuracy.
         *
         * @see gcd()
         * @see divide()
         * @see multiply()
         * @see monic()
         */
        PromotedPolynomial<T> lcm(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Raises the polynomial to a non-negative integer exponent.
         *
         * Uses exponentiation by squaring to reduce the number of
         * polynomial multiplications needed to calculate
         * @f[
         * P(x)^k
         * @f]
         *
         * @param exponent Non-negative integer exponent k.
         * @return Normalized polynomial power of coefficient type T.
         * @throws std::invalid_argument If the exponent is negative.
         *
         * @note An exponent of zero returns the constant polynomial one,
         * including when the input is the zero polynomial.
         * @note The original polynomial is not modified.
         * @note Uses O(log k) polynomial multiplications for k > 1.
         * The cost of each multiplication depends on the operand degrees.
         * @warning Intermediate coefficient operations may overflow
         * or lose precision.
         */
        Polynomial<T> power(int exponent) const;

        /**
         * @brief Approximates all real roots, counting multiplicities.
         *
         * Uses direct formulas for linear and quadratic polynomials.
         * Higher degrees are solved by recursively isolating derivative
         * roots, partitioning a Cauchy-bounded interval and applying
         * bisection to sign-changing subintervals. Critical points whose
         * scaled residual is sufficiently small are treated as repeated
         * roots.
         *
         * @return Real roots in ascending order as double values,
         * with estimated multiplicities. Nonreal roots are omitted.
         * @throws std::domain_error If the polynomial is zero, coefficients
         * are nonfinite or numerical isolation produces inconsistent results.
         * @throws std::overflow_error If a required bound, evaluation or
         * root exceeds the available floating-point range.
         * @throws std::underflow_error If a nonzero coefficient, evaluation
         * or root underflows during calculation or conversion.
         * @note Constant nonzero polynomials return an empty vector.
         * @note Neither the original polynomial nor its coefficients are
         * modified. Internal root calculations use long double.
         * @warning Numerical root finding is approximate. Nearly coincident
         * roots, cancellation and ill-conditioned polynomials can cause
         * inaccurate roots or incorrect estimated multiplicities.
         * @warning Complex roots are not returned.
         */
        std::vector<double> roots() const;

        /**
         * @brief Evaluates the polynomial using Horner's method.
         *
         * Rewrites the polynomial into the nested form
         *
         * @f[
         * P(x) = a_0+x(a_1+x(a_2+\cdots+x a_n))
         * @f]
         *
         * Evaluation begins at the highest coefficient and proceeds
         * toward the constant coefficient using
         *
         * @f[
         * r_i = x r_{i+1}+a_i
         * @f]
         *
         * This avoids calculating individual powers of x.
         *
         * @param x Value at which the polynomial is evaluated.
         * @return Evaluated polynomial value.
         *
         * @note A polynomial of degree n requires n multiplications
         * and n additions.
         * @note Time complexity: O(n).
         * @note Auxiliary space complexity: O(1).
         *
         * @warning Intermediate arithmetic may overflow or lose precision.
         * @see horner()
         */
        T evaluate(T x) const;

        /**
         * @brief Computes the composition of the current polynomial
         * with another polynomial.
         *
         * For the current polynomial P and the input polynomial Q,
         * calculates
         * @f[
         * (P\circ Q)(x)=P(Q(x))=\sum_{i=0}^{n}a_i Q(x)^i
         * @f]
         *
         * Uses Horner's method with polynomial operands rather than
         * computing each power of Q separately.
         *
         * @param otherPolynomial Polynomial Q to substitute for x.
         * @return Normalized composition P(Q(x)) of coefficient type T.
         *
         * @note Neither operand is modified.
         * @note Composing with a constant polynomial produces a
         * constant polynomial.
         * @note In exact arithmetic over a field, nonzero polynomials
         * of positive degrees n and m have a composition of degree nm.
         * @note Uses n polynomial multiplications and additions for
         * an outer polynomial of degree n. Their costs depend on the
         * intermediate polynomial degrees.
         * @warning Intermediate coefficient operations may overflow.
         * Floating-point cancellation may cause precision loss.
         * @see horner()
         * @see evaluate()
         */
        Polynomial<T> compose(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Retrieves the coefficient of a specified exponent.
         *
         * Coefficients outside the stored range are mathematically
         * treated as zero.
         *
         * @param i Non-negative integer exponent.
         * @return Corresponding coefficient, or zero if the exponent
         * exceeds the stored coefficient range.
         *
         * @note Time complexity: O(1).
         * @note Auxiliary space complexity: O(1).
         */
        T getCoefficient(std::size_t i) const;

        /**
         * @brief Retrieves the coefficient at the specified index.
         *
         * Provides subscript access to the coefficient corresponding
         * to the exponent i.
         *
         * @param i Zero-based coefficient index.
         * @return Coefficient at index i, or zero if the index is
         * outside the stored coefficient range.
         *
         * @note The original polynomial is not modified.
         * @note Time complexity: O(1).
         * @note Space complexity: O(1).
         *
         * @see getCoefficient()
         */
        T operator[](std::size_t i) const;

        /**
         * @brief Returns the degree of the polynomial.
         *
         * For a normalized nonzero polynomial,
         *
         * @f[
         * \deg(P) = \operatorname{size}(P)-1
         * @f]
         *
         * The zero polynomial has no finite degree.
         *
         * @return Polynomial degree, or std::nullopt if the
         * polynomial is zero.
         *
         * @note Nonzero constant polynomials have degree zero.
         * @note Time complexity: O(1).
         * @note Auxiliary space complexity: O(1).
         */
        std::optional<std::size_t> degree() const;

        /**
         * @brief Determines whether the polynomial is zero.
         *
         * Checks whether the normalized polynomial contains exactly
         * one coefficient whose value is zero.
         *
         * @return True if the polynomial is zero; false otherwise.
         *
         * @note Zero comparison is exact; no numerical tolerance
         * is applied.
         * @note Time complexity: O(1).
         * @note Auxiliary space complexity: O(1).
         */
        bool isZero() const;
    };
}

#include "src/algebra/polynomials.tpp"