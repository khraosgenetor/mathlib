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
    Polynomial<T>::Polynomial(std::vector<T> vectorArg) {
        if (vectorArg.size() == 0) {
            coefficients = {0};
        } else {
            coefficients = vectorArg;

            normalize();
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
    Polynomial<T>
    Polynomial<T>::multiply(const Polynomial<T> &otherPolynomial) const {
        if (isZero() || otherPolynomial.isZero()) {
            return Polynomial<T>({0});
        }

        if (coefficients.size() > 1 &&
            otherPolynomial.coefficients.size() > 1) {
            return karatsuba(otherPolynomial);
        } else {
            return multiplyTwoSimplePolynomials(otherPolynomial);
        }
    }

    template <typename T>
    Polynomial<T>
    Polynomial<T>::operator*(const Polynomial<T> &otherPolynomial) const {
        return multiply(otherPolynomial);
    }

    template <typename T>
    std::pair<Polynomial<T>, Polynomial<T>>
    Polynomial<T>::divmod(const Polynomial<T> &otherPolynomial) const {
        if (otherPolynomial.isZero()) {
            throw std::invalid_argument("Can not divide by zero!");
        }
        if (coefficients.size() < otherPolynomial.coefficients.size()) {
            return {Polynomial<T>({0}), *this};
        }

        Polynomial<T> remainderPolynomial = coefficients;
        std::vector<T> quotientVector(
            coefficients.size() - otherPolynomial.coefficients.size() + 1, 0);

        while (!remainderPolynomial.isZero() &&
               remainderPolynomial.coefficients.size() >=
                   otherPolynomial.coefficients.size()) {
            std::size_t k = remainderPolynomial.coefficients.size() -
                            otherPolynomial.coefficients.size();

            T quotientFactor = remainderPolynomial.coefficients.back() /
                               otherPolynomial.coefficients.back();

            quotientVector[k] = quotientFactor;

            for (std::size_t i = 0; i < otherPolynomial.coefficients.size();
                 i++) {
                remainderPolynomial.coefficients[i + k] -=
                    quotientFactor * otherPolynomial.coefficients[i];
            }

            if (remainderPolynomial.coefficients.back() != 0) {
                throw std::domain_error("Polynomial division failed to "
                                        "eliminate the leading coefficient.");
            }

            remainderPolynomial.normalize();
        }

        Polynomial<T> quotientPolynomial = Polynomial<T>(quotientVector);
        return {quotientPolynomial, remainderPolynomial};
    }

    template <typename T>
    Polynomial<T>
    Polynomial<T>::divide(const Polynomial<T> &otherPolynomial) const {
        return divmod(otherPolynomial).first;
    }

    template <typename T>
    Polynomial<T>
    Polynomial<T>::mod(const Polynomial<T> &otherPolynomial) const {
        return divmod(otherPolynomial).second;
    }

    template <typename T>
    Polynomial<T>
    Polynomial<T>::operator/(const Polynomial<T> &otherPolynomial) const {
        return divide(otherPolynomial);
    }

    template <typename T>
    Polynomial<T>
    Polynomial<T>::operator%(const Polynomial<T> &otherPolynomial) const {
        return mod(otherPolynomial);
    }

    template <typename T>
    T Polynomial<T>::evaluate(T x) const {
        T sum = coefficients.back();

        for (std::size_t i = coefficients.size() - 1; i > 0; i--) {
            sum *= x;
            sum += coefficients[i - 1];
        }

        return sum;
    }

    template <typename T>
    T Polynomial<T>::getCoefficient(std::size_t i) const {
        if (i >= coefficients.size()) {
            return 0;
        }

        return coefficients[i];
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