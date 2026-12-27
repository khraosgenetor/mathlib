#include <algorithm>
#include <limits>
#include <stdexcept>

#include "mathlib/arithmetic/arithmetic.hpp"

namespace algebra {
    template <typename T>
    void Polynomial<T>::normalize() {
        while (coefficients.size() > 1) {
            if (coefficients.back() == 0) {
                coefficients.pop_back();
            } else {
                break;
            }
        }
    }

    template <typename T>
    std::pair<Polynomial<T>, Polynomial<T>>
    Polynomial<T>::split(std::size_t k) const {
        std::vector<T> vectorLower(arithmetic::min(k, coefficients.size()), 0);

        std::vector<T> vectorUpper(coefficients.size() - vectorLower.size(), 0);

        for (std::size_t i = 0; i < vectorLower.size(); i++) {
            vectorLower[i] = getCoefficient(i);
        }

        for (std::size_t j = 0; j < vectorUpper.size(); j++) {
            vectorUpper[j] = getCoefficient(j + vectorLower.size());
        }

        return {Polynomial<T>(vectorLower), Polynomial<T>(vectorUpper)};
    }

    template <typename T>
    Polynomial<T> Polynomial<T>::multiplyTwoSimplePolynomials(
        const Polynomial<T> &otherPolynomial) const {
        if (isZero() || otherPolynomial.isZero()) {
            return Polynomial<T>({0});
        }

        std::vector<T> resultVector(
            coefficients.size() + otherPolynomial.coefficients.size() - 1, 0);

        for (std::size_t i = 0; i < coefficients.size(); i++) {
            for (std::size_t j = 0; j < otherPolynomial.coefficients.size();
                 j++) {
                resultVector[i + j] +=
                    getCoefficient(i) * otherPolynomial.getCoefficient(j);
            }
        }

        Polynomial<T> result = Polynomial<T>(resultVector);
        return result;
    }

    template <typename T>
    Polynomial<T>
    Polynomial<T>::karatsuba(const Polynomial<T> &otherPolynomial) const {
        if (isZero() || otherPolynomial.isZero()) {
            return Polynomial<T>({0});
        }

        std::size_t k = arithmetic::max(coefficients.size(),
                                        otherPolynomial.coefficients.size()) /
                        2;

        auto [A, B] = split(k);
        auto [C, D] = otherPolynomial.split(k);

        Polynomial<T> U = A * C;
        Polynomial<T> V = B * D;
        Polynomial<T> W = (A + B) * (C + D) - U - V;

        std::vector<T> vectorResult(
            coefficients.size() + otherPolynomial.coefficients.size() - 1, 0);

        for (std::size_t i = 0; i < U.coefficients.size(); i++) {
            vectorResult[i] += U.getCoefficient(i);
        }
        for (std::size_t i = 0; i < W.coefficients.size(); i++) {
            vectorResult[i + k] += W.getCoefficient(i);
        }
        for (std::size_t i = 0; i < V.coefficients.size(); i++) {
            vectorResult[i + 2 * k] += V.getCoefficient(i);
        }
        Polynomial<T> product = Polynomial<T>(vectorResult);
        return product;
    }

    template <typename T>
    template <typename U>
    U Polynomial<T>::horner(const U &input) const {
        static_assert(std::is_same_v<U, T> || std::is_same_v<U, Polynomial<T>>,
                      "Expected coefficient or polynomial type.");

        auto convert = [](T coefficient) -> U {
            if constexpr (std::is_same_v<U, T>) {
                return coefficient;
            } else {
                return Polynomial<T>({coefficient});
            }
        };

        U sum = convert(coefficients.back());

        for (std::size_t i = coefficients.size() - 1; i > 0; i--) {
            sum *= input;
            sum += convert(coefficients[i - 1]);
        }

        return sum;
    }

    template <typename T>
    bool Polynomial<T>::isFinite(long double value) {
        constexpr long double limit = std::numeric_limits<long double>::max();

        return value >= -limit && value <= limit;
    }

    template <typename T>
    double Polynomial<T>::padRootBound(long double bound) {
        // Allow for rounding in coefficient conversion, division, addition
        // and the final conversion to double on ordinary IEEE systems.
        constexpr long double factor =
            1.0L + 8.0L * std::numeric_limits<double>::epsilon();
        constexpr long double maximum = std::numeric_limits<double>::max();

        if (!(bound <= maximum / factor)) {
            throw std::overflow_error(
                "Polynomial root bound exceeds floating-point range!");
        }

        bound *= factor;

        if (!(bound <= maximum)) {
            throw std::overflow_error(
                "Polynomial root bound exceeds floating-point range!");
        }

        return static_cast<double>(bound);
    }

    template <typename T>
    double Polynomial<T>::cauchyRootBound() const {
        if (isZero()) {
            throw std::domain_error(
                "Zero polynomial has no finite root bound!");
        }

        long double maximumCoefficient = 0.0L;

        for (std::size_t i = 0; i < coefficients.size() - 1; i++) {
            long double magnitude =
                arithmetic::abs(static_cast<long double>(coefficients[i]));

            if (!isFinite(magnitude)) {
                throw std::domain_error(
                    "Polynomial coefficients must be finite!");
            }

            maximumCoefficient = arithmetic::max(maximumCoefficient, magnitude);
        }

        long double leadingCoefficient =
            arithmetic::abs(static_cast<long double>(coefficients.back()));

        if (!isFinite(leadingCoefficient)) {
            throw std::domain_error("Polynomial coefficients must be finite!");
        }

        if (maximumCoefficient == 0.0L) {
            return 1.0;
        }

        return padRootBound(1.0L + maximumCoefficient / leadingCoefficient);
    }

    template <typename T>
    std::pair<long double, long double>
    Polynomial<T>::evaluateForRoots(const Polynomial<long double> &polynomial,
                                    long double x) {
        const std::size_t n = polynomial.degree().value_or(0);
        const long double magnitudeX = arithmetic::abs(x);
        long double value;
        long double scale;

        if (magnitudeX <= 1.0L) {
            value = polynomial[n];
            scale = arithmetic::abs(value);

            for (std::size_t i = n; i > 0; i--) {
                const long double coefficient = polynomial[i - 1];
                value = value * x + coefficient;
                scale = scale * magnitudeX + arithmetic::abs(coefficient);
            }
        } else {
            // P(x) / x^n is evaluated in reciprocal Horner form;
            // correcting the sign gives P(x) / |x|^n.
            const long double inverse = 1.0L / x;
            const long double magnitudeInverse = arithmetic::abs(inverse);

            value = polynomial[0];
            scale = arithmetic::abs(value);

            for (std::size_t i = 1; i <= n; i++) {
                const long double coefficient = polynomial[i];
                value = value * inverse + coefficient;
                scale = scale * magnitudeInverse + arithmetic::abs(coefficient);
            }

            if (x < 0.0L && n % 2 != 0) {
                value = -value;
            }
        }

        if (!isFinite(value) || !isFinite(scale)) {
            throw std::overflow_error(
                "Polynomial evaluation exceeds floating-point range!");
        }

        if (scale == 0.0L && x != 0.0L && !polynomial.isZero()) {
            throw std::underflow_error(
                "Polynomial evaluation is below floating-point range!");
        }

        return {value, scale};
    }

    template <typename T>
    long double
    Polynomial<T>::bisectRoot(const Polynomial<long double> &polynomial,
                              long double lower, long double upper) {
        if (!isFinite(lower) || !isFinite(upper)) {
            throw std::invalid_argument("Bisection bounds must be finite!");
        }

        if (lower > upper) {
            throw std::invalid_argument(
                "Lower bound cannot exceed upper bound!");
        }

        auto evaluateChecked = [&polynomial](long double x) {
            return evaluateForRoots(polynomial, x).first;
        };

        long double polyOfLower = evaluateChecked(lower);
        long double polyOfUpper = evaluateChecked(upper);

        if (polyOfLower == 0) {
            return lower;
        }

        if (polyOfUpper == 0) {
            return upper;
        }

        if ((polyOfLower < 0) == (polyOfUpper < 0)) {
            throw std::invalid_argument(
                "Bisection bounds must have opposite signs!");
        }

        while (true) {
            long double M;

            // Avoid overflow when the bounds have opposite signs.
            if (lower < 0 && upper > 0) {
                M = lower / 2.0L + upper / 2.0L;
            } else {
                M = lower + (upper - lower) / 2.0L;
            }

            // Floating-point precision prevents further subdivision.
            if (M == lower || M == upper) {
                return arithmetic::abs(polyOfLower) <
                               arithmetic::abs(polyOfUpper)
                           ? lower
                           : upper;
            }

            long double polyOfM = evaluateChecked(M);

            if (polyOfM == 0) {
                return M;
            }

            if ((polyOfLower < 0) != (polyOfM < 0)) {
                upper = M;
                polyOfUpper = polyOfM;
            } else {
                lower = M;
                polyOfLower = polyOfM;
            }
        }
    }

    template <typename T>
    Polynomial<T>::Polynomial(std::vector<T> vectorArg)
        : coefficients(std::move(vectorArg)) {
        if (coefficients.empty()) {
            coefficients = {0};
        } else {
            normalize();
        }
    }

    template <typename T>
    template <typename U>
    Polynomial<U> Polynomial<T>::cast() const {
        static_assert(mathlib::is_numeric_v<U>,
                      "Expected a numeric type excluding bool");

        using SourceLimits = std::numeric_limits<T>;
        using TargetLimits = std::numeric_limits<U>;

        if constexpr (std::is_same_v<T, U>) {
            return *this;
        } else {
            std::vector<U> result;
            result.reserve(coefficients.size());

            for (T coefficient : coefficients) {
                if constexpr (std::is_integral_v<U>) {
                    if constexpr (std::is_integral_v<T>) {
                        if constexpr (std::is_signed_v<T> &&
                                      std::is_unsigned_v<U>) {
                            if (coefficient < 0) {
                                throw std::out_of_range(
                                    "Coefficient exceeds target type range!");
                            }
                        }

                        if constexpr (SourceLimits::digits >
                                      TargetLimits::digits) {
                            if (coefficient >
                                static_cast<T>(TargetLimits::max())) {
                                throw std::out_of_range(
                                    "Coefficient exceeds target type range!");
                            }

                            if constexpr (std::is_signed_v<T> &&
                                          std::is_signed_v<U>) {
                                if (coefficient <
                                    static_cast<T>(TargetLimits::lowest())) {
                                    throw std::out_of_range(
                                        "Coefficient exceeds target type "
                                        "range!");
                                }
                            }
                        }
                    } else {
                        long double value =
                            static_cast<long double>(coefficient);

                        long double upper = 1.0L;

                        for (int i = 0; i < TargetLimits::digits; i++) {
                            upper *= 2.0L;
                        }

                        long double lower =
                            static_cast<long double>(TargetLimits::lowest());

                        if (!(value < upper &&
                              (value >= lower || value > lower - 1.0L))) {
                            throw std::out_of_range(
                                "Coefficient exceeds target type range!");
                        }
                    }
                } else {
                    long double value = static_cast<long double>(coefficient);

                    long double upper =
                        static_cast<long double>(TargetLimits::max());

                    if (value != value && !TargetLimits::has_quiet_NaN) {
                        throw std::out_of_range(
                            "Target type cannot represent NaN!");
                    }

                    if (value > upper || value < -upper) {
                        if (!(TargetLimits::has_infinity &&
                              std::numeric_limits<long double>::has_infinity &&
                              (value == std::numeric_limits<
                                            long double>::infinity() ||
                               value == -std::numeric_limits<
                                            long double>::infinity()))) {
                            throw std::out_of_range(
                                "Coefficient exceeds target type range!");
                        }
                    }
                }

                result.push_back(static_cast<U>(coefficient));
            }

            return Polynomial<U>(std::move(result));
        }
    }

    template <typename T>
    Polynomial<T> Polynomial<T>::insertBefore(std::size_t index,
                                              std::size_t copiesToInsert,
                                              T valueToInsert) const {
        if (index > coefficients.size()) {
            throw std::out_of_range("Coefficient index out of range.");
        }

        std::vector<T> result;

        if (copiesToInsert > result.max_size() - coefficients.size()) {
            throw std::length_error("Coefficient count exceeds maximum size.");
        }

        result.reserve(coefficients.size() + copiesToInsert);

        result.insert(result.end(), coefficients.begin(),
                      coefficients.begin() + index);

        result.insert(result.end(), copiesToInsert, valueToInsert);

        result.insert(result.end(), coefficients.begin() + index,
                      coefficients.end());

        return Polynomial<T>(std::move(result));
    }

    template <typename T>
    Polynomial<T> Polynomial<T>::insertBefore(std::size_t index,
                                              T valueToInsert) const {
        return insertBefore(index, 1, valueToInsert);
    }

    template <typename T>
    Polynomial<T> Polynomial<T>::insertAfter(std::size_t index,
                                             std::size_t copiesToInsert,
                                             T valueToInsert) const {
        if (index >= coefficients.size()) {
            throw std::out_of_range("Coefficient index out of range.");
        }

        return insertBefore(index + 1, copiesToInsert, valueToInsert);
    }

    template <typename T>
    Polynomial<T> Polynomial<T>::insertAfter(std::size_t index,
                                             T valueToInsert) const {
        return insertAfter(index, 1, valueToInsert);
    }

    template <typename T>
    Polynomial<T> Polynomial<T>::shift(int offset) const {
        if (isZero()) {
            return Polynomial<T>({0});
        }
        if (offset == 0) {
            return *this;
        } else if (offset > 0) {
            Polynomial<T> result = insertBefore(0, offset, T{0});
            return result;
        } else {
            return split(static_cast<std::size_t>(-(offset + 1)) + 1).second;
        }
    }

    template <typename T>
    Polynomial<T> Polynomial<T>::differentiate() const {
        if (coefficients.size() <= 1) {
            return Polynomial<T>({0});
        }
        std::vector<T> result(coefficients.size() - 1);
        for (std::size_t i = 1; i < coefficients.size(); i++) {
            result[i - 1] = coefficients[i] * static_cast<T>(i);
        }
        Polynomial<T> derivative = Polynomial<T>(std::move(result));
        return derivative;
    }

    template <typename T>
    PromotedPolynomial<T> Polynomial<T>::integral(T constant) const {
        const std::size_t count = coefficients.size();

        if constexpr (std::is_integral_v<T>) {
            using UnsignedT = std::make_unsigned_t<T>;
            using MagnitudeType = std::common_type_t<UnsignedT, std::size_t>;

            // Work with unsigned magnitudes so that negative coefficients
            // and exponents larger than T can be handled without overflow.
            auto magnitude = [](T value) -> MagnitudeType {
                UnsignedT unsignedValue = static_cast<UnsignedT>(value);

                if constexpr (std::is_signed_v<T>) {
                    if (value < 0) {
                        unsignedValue = static_cast<UnsignedT>(UnsignedT{0} -
                                                               unsignedValue);
                    }
                }

                return static_cast<MagnitudeType>(unsignedValue);
            };

            for (std::size_t i = 0; i < count; i++) {
                MagnitudeType exponent = static_cast<MagnitudeType>(i + 1);

                if (magnitude(coefficients[i]) % exponent != 0) {
                    std::vector<double> result;
                    if (count >= result.max_size()) {
                        throw std::length_error(
                            "Coefficient count exceeds maximum size.");
                    }

                    result.resize(count + 1);
                    result[0] = static_cast<double>(constant);

                    for (std::size_t j = 0; j < count; j++) {
                        result[j + 1] = static_cast<double>(coefficients[j]) /
                                        static_cast<double>(j + 1);
                    }

                    return Polynomial<double>(std::move(result));
                }
            }

            std::vector<T> result;
            if (count >= result.max_size()) {
                throw std::length_error(
                    "Coefficient count exceeds maximum size.");
            }

            result.resize(count + 1);
            result[0] = constant;

            for (std::size_t i = 0; i < count; i++) {
                if (i == 0) {
                    // Division by one preserves even the lowest signed value.
                    result[1] = coefficients[0];
                    continue;
                }

                MagnitudeType exponent = static_cast<MagnitudeType>(i + 1);
                T quotient =
                    static_cast<T>(magnitude(coefficients[i]) / exponent);

                if constexpr (std::is_signed_v<T>) {
                    if (coefficients[i] < 0) {
                        quotient = static_cast<T>(-quotient);
                    }
                }

                result[i + 1] = quotient;
            }

            return Polynomial<T>(std::move(result));
        } else {
            std::vector<T> result;
            if (count >= result.max_size()) {
                throw std::length_error(
                    "Coefficient count exceeds maximum size.");
            }

            result.resize(count + 1);
            result[0] = constant;

            for (std::size_t i = 0; i < count; i++) {
                result[i + 1] = coefficients[i] / static_cast<T>(i + 1);
            }

            return Polynomial<T>(std::move(result));
        }
    }

    template <typename T>
    PromotedPolynomial<T> Polynomial<T>::antiDerivative(T constant) const {
        return integral(constant);
    }

    template <typename T>
    PromotedScalar<T> Polynomial<T>::integral(T ll, T ul) const {
        auto antiderivative = integral(T{0});

        if constexpr (std::is_integral_v<T>) {
            if (const auto *exact =
                    std::get_if<Polynomial<T>>(&antiderivative)) {
                // Horner evaluation with checked integer multiplication
                // and addition. Promote if an intermediate cannot fit T.
                auto evaluateChecked = [](const Polynomial<T> &p,
                                          T x) -> std::optional<T> {
                    constexpr T upper = std::numeric_limits<T>::max();
                    [[maybe_unused]] constexpr T lower =
                        std::numeric_limits<T>::lowest();

                    T sum = T{0};

                    for (std::size_t i = p.coefficients.size(); i > 0; i--) {
                        if constexpr (std::is_signed_v<T>) {
                            if (sum > 0) {
                                if ((x > 0 && sum > upper / x) ||
                                    (x < 0 && x < lower / sum)) {
                                    return std::nullopt;
                                }
                            } else if (sum < 0) {
                                if ((x > 0 && sum < lower / x) ||
                                    (x < 0 && sum < upper / x)) {
                                    return std::nullopt;
                                }
                            }
                        } else {
                            if (x != 0 && sum > upper / x) {
                                return std::nullopt;
                            }
                        }

                        T product = static_cast<T>(sum * x);
                        T coefficient = p.coefficients[i - 1];

                        if constexpr (std::is_signed_v<T>) {
                            if ((coefficient > 0 &&
                                 product > upper - coefficient) ||
                                (coefficient < 0 &&
                                 product < lower - coefficient)) {
                                return std::nullopt;
                            }
                        } else {
                            if (product > upper - coefficient) {
                                return std::nullopt;
                            }
                        }

                        sum = static_cast<T>(product + coefficient);
                    }

                    return sum;
                };

                auto upperValue = evaluateChecked(*exact, ul);
                auto lowerValue = evaluateChecked(*exact, ll);

                if (upperValue && lowerValue) {
                    T a = *upperValue;
                    T b = *lowerValue;

                    bool overflow;
                    if constexpr (std::is_signed_v<T>) {
                        overflow =
                            (b > 0 &&
                             a < std::numeric_limits<T>::lowest() + b) ||
                            (b < 0 && a > std::numeric_limits<T>::max() + b);
                    } else {
                        overflow = a < b;
                    }

                    if (!overflow) {
                        return static_cast<T>(a - b);
                    }
                }

                // Re-evaluate the exact antiderivative in double rather
                // than using any overflowing or wrapped integer values.
                auto promoted = exact->template cast<double>();

                return promoted.evaluate(static_cast<double>(ul)) -
                       promoted.evaluate(static_cast<double>(ll));
            }

            const auto &promoted = std::get<Polynomial<double>>(antiderivative);
            return promoted.evaluate(static_cast<double>(ul)) -
                   promoted.evaluate(static_cast<double>(ll));
        } else {
            return antiderivative.evaluate(ul) - antiderivative.evaluate(ll);
        }
    }

    template <typename T>
    Polynomial<T>
    Polynomial<T>::add(const Polynomial<T> &otherPolynomial) const {
        std::vector<T> resultVector(arithmetic::max(
            otherPolynomial.coefficients.size(), coefficients.size()));

        for (std::size_t i = 0; i < resultVector.size(); i++) {
            resultVector[i] =
                getCoefficient(i) + otherPolynomial.getCoefficient(i);
        }

        Polynomial<T> result = Polynomial<T>(resultVector);
        return result;
    }

    template <typename T>
    Polynomial<T>
    Polynomial<T>::operator+(const Polynomial<T> &otherPolynomial) const {
        return add(otherPolynomial);
    }

    template <typename T>
    Polynomial<T> &
    Polynomial<T>::operator+=(const Polynomial<T> &otherPolynomial) {
        *this = add(otherPolynomial);
        return *this;
    }

    template <typename T>
    Polynomial<T>
    Polynomial<T>::subtract(const Polynomial<T> &otherPolynomial) const {
        std::vector<T> resultVector(arithmetic::max(
            otherPolynomial.coefficients.size(), coefficients.size()));

        for (std::size_t i = 0; i < resultVector.size(); i++) {
            resultVector[i] =
                getCoefficient(i) - otherPolynomial.getCoefficient(i);
        }

        Polynomial<T> result = Polynomial<T>(resultVector);
        return result;
    }

    template <typename T>
    Polynomial<T>
    Polynomial<T>::operator-(const Polynomial<T> &otherPolynomial) const {
        return subtract(otherPolynomial);
    }

    template <typename T>
    Polynomial<T> &
    Polynomial<T>::operator-=(const Polynomial<T> &otherPolynomial) {
        *this = subtract(otherPolynomial);
        return *this;
    }

    template <typename T>
    Polynomial<T>
    Polynomial<T>::multiply(const Polynomial<T> &otherPolynomial) const {
        if (isZero() || otherPolynomial.isZero()) {
            return Polynomial<T>({0});
        }

        constexpr std::size_t karatsubaThreshold = 32;

        if constexpr (std::is_floating_point_v<T>) {
            return multiplyTwoSimplePolynomials(otherPolynomial);
        }

        if (arithmetic::min(coefficients.size(),
                            otherPolynomial.coefficients.size()) <
            karatsubaThreshold) {
            return multiplyTwoSimplePolynomials(otherPolynomial);
        }

        return karatsuba(otherPolynomial);
    }

    template <typename T>
    Polynomial<T>
    Polynomial<T>::operator*(const Polynomial<T> &otherPolynomial) const {
        return multiply(otherPolynomial);
    }

    template <typename T>
    Polynomial<T> &
    Polynomial<T>::operator*=(const Polynomial<T> &otherPolynomial) {
        *this = multiply(otherPolynomial);
        return *this;
    }

    template <typename T>
    PromotedDivisionResult<T>
    Polynomial<T>::divmod(const Polynomial<T> &otherPolynomial) const {
        if (otherPolynomial.isZero()) {
            throw std::invalid_argument("Can not divide by zero!");
        }
        if (coefficients.size() < otherPolynomial.coefficients.size()) {
            return std::pair<Polynomial<T>, Polynomial<T>>{Polynomial<T>({0}),
                                                           *this};
        }

        // Restart with the original operands instead of continuing
        // from a potentially truncated or overflowing remainder.
        [[maybe_unused]] auto promoteDivision = [&]() {
            return this->template cast<double>().divmod(
                otherPolynomial.template cast<double>());
        };

        Polynomial<T> remainderPolynomial = *this;
        std::vector<T> quotientVector(
            coefficients.size() - otherPolynomial.coefficients.size() + 1, 0);

        while (!remainderPolynomial.isZero() &&
               remainderPolynomial.coefficients.size() >=
                   otherPolynomial.coefficients.size()) {
            std::size_t k = remainderPolynomial.coefficients.size() -
                            otherPolynomial.coefficients.size();

            T leadingRemainder = remainderPolynomial.coefficients.back();
            T leadingDivisor = otherPolynomial.coefficients.back();

            if constexpr (std::is_integral_v<T>) {
                if constexpr (std::is_signed_v<T>) {
                    // Prevent overflow in both division and modulo.
                    if (leadingRemainder == std::numeric_limits<T>::lowest() &&
                        leadingDivisor == T{-1}) {
                        return promoteDivision();
                    }
                }

                if (leadingRemainder % leadingDivisor != 0) {
                    return promoteDivision();
                }
            }

            T quotientFactor = leadingRemainder / leadingDivisor;
            quotientVector[k] = quotientFactor;

            for (std::size_t i = 0; i < otherPolynomial.coefficients.size();
                 i++) {
                T divisorCoefficient = otherPolynomial.coefficients[i];
                T &remainderCoefficient =
                    remainderPolynomial.coefficients[i + k];

                if constexpr (std::is_integral_v<T>) {
                    [[maybe_unused]] constexpr T lower =
                        std::numeric_limits<T>::lowest();
                    constexpr T upper = std::numeric_limits<T>::max();

                    // Check whether the scaled divisor coefficient can
                    // be represented before performing multiplication.
                    if constexpr (std::is_signed_v<T>) {
                        if (quotientFactor > 0) {
                            if ((divisorCoefficient > 0 &&
                                 quotientFactor > upper / divisorCoefficient) ||
                                (divisorCoefficient < 0 &&
                                 divisorCoefficient < lower / quotientFactor)) {
                                return promoteDivision();
                            }
                        } else if (quotientFactor < 0) {
                            if ((divisorCoefficient > 0 &&
                                 quotientFactor < lower / divisorCoefficient) ||
                                (divisorCoefficient < 0 &&
                                 quotientFactor < upper / divisorCoefficient)) {
                                return promoteDivision();
                            }
                        }
                    } else {
                        if (divisorCoefficient != 0 &&
                            quotientFactor > upper / divisorCoefficient) {
                            return promoteDivision();
                        }
                    }

                    T product =
                        static_cast<T>(quotientFactor * divisorCoefficient);

                    // Check the subtraction before modifying the remainder.
                    if constexpr (std::is_signed_v<T>) {
                        if ((product > 0 &&
                             remainderCoefficient < lower + product) ||
                            (product < 0 &&
                             remainderCoefficient > upper + product)) {
                            return promoteDivision();
                        }
                    } else {
                        if (remainderCoefficient < product) {
                            return promoteDivision();
                        }
                    }

                    remainderCoefficient -= product;
                } else {
                    remainderCoefficient -= quotientFactor * divisorCoefficient;
                }
            }

            if constexpr (std::is_floating_point_v<T>) {
                long double residual = arithmetic::abs(static_cast<long double>(
                    remainderPolynomial.coefficients.back()));

                long double scale =
                    arithmetic::abs(static_cast<long double>(leadingRemainder));

                constexpr long double tolerance =
                    8.0L * std::numeric_limits<T>::epsilon();

                if (!isFinite(residual) || !isFinite(scale) || scale == 0.0L ||
                    !(residual / scale <= tolerance)) {
                    throw std::domain_error(
                        "Polynomial division failed to eliminate "
                        "the leading coefficient.");
                }

                remainderPolynomial.coefficients.back() = T{0};
            } else {
                if (remainderPolynomial.coefficients.back() != 0) {
                    throw std::domain_error(
                        "Polynomial division failed to eliminate "
                        "the leading coefficient.");
                }
            }

            remainderPolynomial.normalize();
        }

        Polynomial<T> quotientPolynomial(std::move(quotientVector));
        return std::pair<Polynomial<T>, Polynomial<T>>{
            std::move(quotientPolynomial), std::move(remainderPolynomial)};
    }

    template <typename T>
    PromotedPolynomial<T>
    Polynomial<T>::divide(const Polynomial<T> &otherPolynomial) const {
        auto result = divmod(otherPolynomial);

        if constexpr (std::is_integral_v<T>) {
            return std::visit(
                [](auto &&division) -> PromotedPolynomial<T> {
                    return std::move(division.first);
                },
                std::move(result));
        } else {
            return std::move(result.first);
        }
    }

    template <typename T>
    PromotedPolynomial<T>
    Polynomial<T>::mod(const Polynomial<T> &otherPolynomial) const {
        auto result = divmod(otherPolynomial);

        if constexpr (std::is_integral_v<T>) {
            return std::visit(
                [](auto &&division) -> PromotedPolynomial<T> {
                    return std::move(division.second);
                },
                std::move(result));
        } else {
            return std::move(result.second);
        }
    }

    template <typename T>
    PromotedPolynomial<T>
    Polynomial<T>::operator/(const Polynomial<T> &otherPolynomial) const {
        return divide(otherPolynomial);
    }

    template <typename T>
    PromotedPolynomial<T>
    Polynomial<T>::operator%(const Polynomial<T> &otherPolynomial) const {
        return mod(otherPolynomial);
    }

    template <typename T>
    Polynomial<T> &
    Polynomial<T>::operator/=(const Polynomial<T> &otherPolynomial) {
        auto result = divide(otherPolynomial);

        if constexpr (std::is_integral_v<T>) {
            if (std::holds_alternative<Polynomial<double>>(result)) {
                throw std::domain_error(
                    "Compound division requires coefficient-type promotion.");
            }

            *this = std::get<Polynomial<T>>(std::move(result));
        } else {
            *this = std::move(result);
        }

        return *this;
    }

    template <typename T>
    Polynomial<T> &
    Polynomial<T>::operator%=(const Polynomial<T> &otherPolynomial) {
        auto result = mod(otherPolynomial);

        if constexpr (std::is_integral_v<T>) {
            if (std::holds_alternative<Polynomial<double>>(result)) {
                throw std::domain_error(
                    "Compound remainder requires coefficient-type promotion.");
            }

            *this = std::get<Polynomial<T>>(std::move(result));
        } else {
            *this = std::move(result);
        }

        return *this;
    }

    template <typename T>
    PromotedPolynomial<T> Polynomial<T>::monic() const {
        if (isZero()) {
            throw std::invalid_argument(
                "Can not convert zero polynomial to monic!");
        }
        return divide(Polynomial<T>({coefficients.back()}));
    }

    template <typename T>
    PromotedPolynomial<T>
    Polynomial<T>::gcd(const Polynomial<T> &otherPolynomial) const {
        Polynomial<T> a = *this;
        Polynomial<T> b = otherPolynomial;

        while (!b.isZero()) {
            auto remainder = a.mod(b);

            if constexpr (std::is_integral_v<T>) {
                if (std::holds_alternative<Polynomial<double>>(remainder)) {
                    return b.template cast<double>().gcd(
                        std::get<Polynomial<double>>(remainder));
                }

                a = std::move(b);
                b = std::get<Polynomial<T>>(std::move(remainder));
            } else {
                a = std::move(b);
                b = std::move(remainder);
            }
        }

        if (a.isZero()) {
            return Polynomial<T>({0});
        }

        return a.monic();
    }

    template <typename T>
    PromotedPolynomial<T>
    Polynomial<T>::lcm(const Polynomial<T> &otherPolynomial) const {
        if (isZero() || otherPolynomial.isZero()) {
            return Polynomial<T>({0});
        }

        auto commonDivisor = gcd(otherPolynomial);

        if constexpr (std::is_integral_v<T>) {
            if (const auto *exactGcd =
                    std::get_if<Polynomial<T>>(&commonDivisor)) {
                auto quotient = divide(*exactGcd);

                if (const auto *exactQuotient =
                        std::get_if<Polynomial<T>>(&quotient)) {
                    return exactQuotient->multiply(otherPolynomial).monic();
                }

                return std::get<Polynomial<double>>(quotient)
                    .multiply(otherPolynomial.template cast<double>())
                    .monic();
            }

            return this->template cast<double>()
                .divide(std::get<Polynomial<double>>(commonDivisor))
                .multiply(otherPolynomial.template cast<double>())
                .monic();
        } else {
            return divide(commonDivisor).multiply(otherPolynomial).monic();
        }
    }

    template <typename T>
    Polynomial<T> Polynomial<T>::power(int exponent) const {
        if (exponent < 0) {
            throw std::invalid_argument(
                "Polynomial exponent must be non-negative.");
        }

        if (exponent == 0) {
            return Polynomial<T>({1});
        }

        if (isZero()) {
            return Polynomial<T>({0});
        }

        if (exponent == 1) {
            return *this;
        }

        Polynomial<T> base = *this;
        Polynomial<T> product({1});

        while (exponent != 0) {
            if (arithmetic::isOdd(exponent)) {
                product *= base;
                exponent--;
            } else {
                base *= base;
                exponent /= 2;
            }
        }

        return product;
    }

    template <typename T>
    std::vector<double> Polynomial<T>::roots() const {
        if constexpr (!std::is_same_v<T, long double>) {
            return cast<long double>().roots();
        } else {
            auto internal = rootsLongDouble();
            std::sort(internal.begin(), internal.end());

            std::vector<double> result;
            result.reserve(internal.size());

            constexpr long double limit = std::numeric_limits<double>::max();

            for (long double root : internal) {
                if (!(root >= -limit && root <= limit)) {
                    throw std::overflow_error(
                        "Polynomial root exceeds floating-point range!");
                }

                double converted = static_cast<double>(root);

                if (root != 0.0L && converted == 0.0) {
                    throw std::underflow_error(
                        "Polynomial root is below floating-point range!");
                }

                result.push_back(converted);
            }

            return result;
        }
    }

    template <typename T>
    std::vector<long double> Polynomial<T>::rootsLongDouble() const {
        static_assert(std::is_same_v<T, long double>,
                      "Expected long double coefficients for root isolation");

        if (isZero()) {
            throw std::domain_error(
                "Zero polynomial has infinitely many roots!");
        }

        for (const long double coefficient : coefficients) {
            if (!isFinite(coefficient)) {
                throw std::domain_error(
                    "Polynomial coefficients must be finite!");
            }
        }

        const std::size_t n = coefficients.size() - 1;

        if (n == 0) {
            return {};
        }

        auto checkedRoot = [](long double numerator,
                              long double denominator) -> long double {
            long double root = numerator / denominator;

            if (!isFinite(root)) {
                throw std::overflow_error(
                    "Polynomial root exceeds floating-point range!");
            }

            if (numerator != 0.0L && root == 0.0L) {
                throw std::underflow_error(
                    "Polynomial root is below floating-point range!");
            }

            return root;
        };

        if (degree() == 1) {
            long double a = static_cast<long double>((*this)[1]);
            long double b = static_cast<long double>((*this)[0]);

            return {checkedRoot(-b, a)};
        }

        if (degree() == 2) {
            long double a = static_cast<long double>((*this)[2]);
            long double b = static_cast<long double>((*this)[1]);
            long double c = static_cast<long double>((*this)[0]);

            // Handle x(ax + b) = 0 directly.
            if (c == 0) {
                return {0.0L, checkedRoot(-b, a)};
            }

            // Use a power-of-two scale to avoid arbitrary division
            // rounding changing an exact repeated-root discriminant.
            long double magnitude = arithmetic::max(
                arithmetic::abs(a), arithmetic::abs(b), arithmetic::abs(c));
            long double scale = 1.0L;

            while (magnitude >= 2.0L) {
                magnitude *= 0.5L;
                scale *= 2.0L;
            }

            while (magnitude < 1.0L) {
                magnitude *= 2.0L;
                scale *= 0.5L;
            }

            if (scale == 0.0L || !isFinite(scale)) {
                throw std::underflow_error("Polynomial coefficient scaling is "
                                           "outside floating-point range!");
            }

            auto scaleCoefficient = [scale](long double value) {
                long double scaled = value / scale;

                if (value != 0 && scaled == 0) {
                    throw std::underflow_error(
                        "Polynomial coefficient scaling underflow!");
                }

                return scaled;
            };

            a = scaleCoefficient(a);
            b = scaleCoefficient(b);
            c = scaleCoefficient(c);

            long double bSquared = b * b;
            long double ac = a * c;

            if ((b != 0 && bSquared == 0) || (a != 0 && c != 0 && ac == 0)) {
                throw std::underflow_error(
                    "Polynomial discriminant calculation underflow!");
            }

            long double discriminant = bSquared - 4.0L * ac;

            if (discriminant < 0) {
                return {};
            }

            if (discriminant == 0) {
                long double root = checkedRoot(-b, 2.0L * a);
                return {root, root};
            }

            long double reduced = discriminant;
            long double factor = 1.0L;

            while (reduced < 1.0L) {
                reduced *= 4.0L;
                factor *= 0.5L;

                if (factor == 0.0L) {
                    throw std::underflow_error(
                        "Polynomial discriminant square root underflow!");
                }
            }

            while (reduced >= 4.0L) {
                reduced *= 0.25L;
                factor *= 2.0L;
            }

            long double sqrtReduced =
                arithmetic::sqrt(static_cast<double>(reduced));

            // The seed is in double; refine it in long double for internal
            // derivative-root calculations.
            for (int i = 0; i < 2; i++) {
                sqrtReduced = (sqrtReduced + reduced / sqrtReduced) / 2.0L;
            }

            long double sqrtD = sqrtReduced * factor;

            if (sqrtD == 0.0L) {
                throw std::underflow_error(
                    "Polynomial discriminant square root underflow!");
            }

            long double q = -0.5L * b + (b >= 0 ? -0.5L : 0.5L) * sqrtD;

            return {checkedRoot(q, a), checkedRoot(c, q)};
        }

        // Extract exact factors of x before numerical isolation.
        std::size_t zeroMultiplicity = 0;

        while (zeroMultiplicity < n && coefficients[zeroMultiplicity] == 0.0L) {
            zeroMultiplicity++;
        }

        if (zeroMultiplicity != 0) {
            Polynomial<T> reduced(std::vector<T>(
                coefficients.begin() + zeroMultiplicity, coefficients.end()));

            auto result = reduced.rootsLongDouble();
            result.insert(result.end(), zeroMultiplicity, 0.0L);
            return result;
        }

        const long double bound = static_cast<long double>(cauchyRootBound());

        // Retain ordinary coefficients exactly. Only rescale if their
        // magnitudes could overflow Horner sums or derivative coefficients,
        // or if all coefficients are extremely small.
        long double scale = 0.0L;

        for (long double coefficient : coefficients) {
            scale = arithmetic::max(scale, arithmetic::abs(coefficient));
        }

        constexpr long double limit = std::numeric_limits<long double>::max();

        Polynomial<T> polynomial = *this;

        if (scale > limit / (2.0L * coefficients.size()) ||
            scale < std::numeric_limits<long double>::min()) {
            std::vector<T> scaled;
            scaled.reserve(coefficients.size());

            for (long double coefficient : coefficients) {
                long double value = coefficient / scale;

                if (coefficient != 0.0L && value == 0.0L) {
                    throw std::underflow_error(
                        "Polynomial coefficient scaling underflow!");
                }

                scaled.push_back(value);
            }

            polynomial = Polynomial<T>(std::move(scaled));
        }

        auto derivative = polynomial.differentiate();
        auto criticalPoints = derivative.rootsLongDouble();

        std::sort(criticalPoints.begin(), criticalPoints.end());

        struct Boundary {
            long double x;
            long double value;
            std::size_t multiplicity;
        };

        std::vector<Boundary> boundaries;
        boundaries.reserve(criticalPoints.size() + 2);

        // A relative backward-error test for a root at a critical point.
        // This is a numerical estimate, not an exact multiplicity proof.
        const long double tolerance =
            8.0L * static_cast<long double>(coefficients.size()) *
            std::numeric_limits<long double>::epsilon();

        auto addBoundary = [&](long double x,
                               std::size_t derivativeMultiplicity) {
            auto [value, magnitude] = evaluateForRoots(polynomial, x);

            bool isRoot = value == 0.0L;

            if (!isRoot && derivativeMultiplicity != 0 && magnitude != 0.0L) {
                isRoot = arithmetic::abs(value) / magnitude <= tolerance;
            }

            boundaries.push_back(
                {x, value, isRoot ? derivativeMultiplicity + 1 : 0});
        };

        addBoundary(-bound, 0);

        for (std::size_t i = 0; i < criticalPoints.size();) {
            std::size_t j = i + 1;

            // The derivative solver repeats identical approximations
            // according to estimated multiplicity. Do not merge merely
            // close critical points.
            while (j < criticalPoints.size() &&
                   criticalPoints[j] == criticalPoints[i]) {
                j++;
            }

            const long double point = criticalPoints[i];

            if (point > -bound && point < bound) {
                addBoundary(point, j - i);
            }

            i = j;
        }

        addBoundary(bound, 0);

        std::vector<long double> result;
        result.reserve(n);

        for (std::size_t i = 0; i < boundaries.size(); i++) {
            const auto &left = boundaries[i];

            if (left.multiplicity != 0) {
                if (left.multiplicity > n - result.size()) {
                    throw std::domain_error(
                        "Polynomial root multiplicities exceed its degree!");
                }

                result.insert(result.end(), left.multiplicity, left.x);
            }

            if (i + 1 == boundaries.size()) {
                break;
            }

            const auto &right = boundaries[i + 1];

            // A monotone interval with a root at one endpoint cannot
            // contain another interior root. This avoids double counting
            // repeated roots at adjacent intervals.
            if (left.multiplicity != 0 || right.multiplicity != 0) {
                continue;
            }

            if ((left.value < 0.0L) != (right.value < 0.0L)) {
                if (result.size() == n) {
                    throw std::domain_error(
                        "Polynomial root count exceeds its degree!");
                }

                result.push_back(bisectRoot(polynomial, left.x, right.x));
            }
        }

        return result;
    }

    template <typename T>
    T Polynomial<T>::evaluate(T x) const {
        return horner(x);
    }

    template <typename T>
    Polynomial<T>
    Polynomial<T>::compose(const Polynomial<T> &otherPolynomial) const {
        return horner(otherPolynomial);
    }

    template <typename T>
    T Polynomial<T>::getCoefficient(std::size_t i) const {
        if (i >= coefficients.size()) {
            return 0;
        }

        return coefficients[i];
    }

    template <typename T>
    T Polynomial<T>::operator[](std::size_t i) const {
        return getCoefficient(i);
    }

    template <typename T>
    std::optional<std::size_t> Polynomial<T>::degree() const {
        if (isZero()) {
            return std::nullopt;
        }

        return coefficients.size() - 1;
    }

    template <typename T>
    bool Polynomial<T>::isZero() const {
        if (coefficients.size() == 1 && coefficients[0] == 0) {
            return true;
        }

        return false;
    }
}