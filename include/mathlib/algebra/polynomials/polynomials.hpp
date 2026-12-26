#pragma once

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "mathlib/core/core.hpp"

namespace algebra {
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
     * Supports polynomial arithmetic, evaluation, long division,
     * and recursive Karatsuba multiplication.
     *
     * @tparam T Numeric coefficient type.
     *
     * @note Arithmetic operations are performed using type T.
     * @warning Integer overflow and floating-point precision loss are
     * not checked automatically.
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
        std::pair<Polynomial<T>, Polynomial<T>>
        split(std::size_t k) const;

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
        Polynomial<T>
        karatsuba(const Polynomial<T> &otherPolynomial) const;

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
         * Uses discrete convolution if either operand contains only
         * one coefficient. Otherwise, uses Karatsuba multiplication.
         *
         * @param otherPolynomial Polynomial to multiply with.
         * @return Normalized product of the two polynomials.
         *
         * @note Neither operand is modified.
         * @note Best-case time complexity: O(1).
         * @note Constant-polynomial multiplication is linear in the
         * coefficient count of the other operand.
         * @note For equal-sized nonconstant inputs, time complexity
         * is approximately O(n^1.585).
         *
         * @warning Floating-point Karatsuba multiplication may
         * experience numerical cancellation.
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
         * @return Pair containing the normalized quotient and
         * remainder, respectively.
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
         * @warning Quotient coefficients are calculated using type T.
         * Integer coefficient types cannot represent fractional
         * quotient coefficients.
         *
         * @warning Exact zero comparison is used to verify elimination
         * of the leading coefficient. Floating-point rounding may
         * therefore cause otherwise valid divisions to be rejected.
         */
        std::pair<Polynomial<T>, Polynomial<T>>
        divmod(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Returns the quotient of polynomial division.
         *
         * Performs polynomial long division through divmod()
         * and returns the quotient, discarding the remainder.
         *
         * @param otherPolynomial Nonzero divisor polynomial.
         * @return Normalized quotient polynomial.
         *
         * @throws std::invalid_argument If the divisor is zero.
         * @throws std::domain_error If polynomial division fails
         * to eliminate the leading coefficient.
         *
         * @note Has the same time and space complexity as divmod().
         *
         * @see divmod()
         */
        Polynomial<T> divide(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Returns the remainder of polynomial division.
         *
         * Performs polynomial long division through divmod()
         * and returns the remainder, discarding the quotient.
         *
         * @param otherPolynomial Nonzero divisor polynomial.
         * @return Normalized remainder polynomial.
         *
         * @throws std::invalid_argument If the divisor is zero.
         * @throws std::domain_error If polynomial division fails
         * to eliminate the leading coefficient.
         *
         * @note Has the same time and space complexity as divmod().
         *
         * @see divmod()
         */
        Polynomial<T> mod(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Addition operator for two polynomials.
         * @param otherPolynomial Polynomial to add.
         * @return Sum of the two polynomials.
         * @see add()
         */
        Polynomial<T> operator+(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Subtraction operator for two polynomials.
         * @param otherPolynomial Polynomial to subtract.
         * @return Difference of the two polynomials.
         * @see subtract()
         */
        Polynomial<T> operator-(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Multiplication operator for two polynomials.
         * @param otherPolynomial Polynomial to multiply with.
         * @return Product of the two polynomials.
         * @see multiply()
         */
        Polynomial<T> operator*(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Division operator for two polynomials.
         * @param otherPolynomial Nonzero divisor polynomial.
         * @return Quotient of polynomial division.
         *
         * @throws std::invalid_argument If the divisor is zero.
         * @throws std::domain_error If polynomial division fails.
         *
         * @see divide()
         */
        Polynomial<T> operator/(const Polynomial<T> &otherPolynomial) const;

        /**
         * @brief Remainder operator for two polynomials.
         * @param otherPolynomial Nonzero divisor polynomial.
         * @return Remainder of polynomial division.
         *
         * @throws std::invalid_argument If the divisor is zero.
         * @throws std::domain_error If polynomial division fails.
         *
         * @see mod()
         */
        Polynomial<T> operator%(const Polynomial<T> &otherPolynomial) const;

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
         * @warning Intermediate arithmetic may overflow.
         */
        T evaluate(T x) const;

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