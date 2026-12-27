// Standalone C++17 tests for mathlib's Polynomial<T> public API.
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

#include "mathlib/algebra/algebra.hpp"

namespace {

    using algebra::Polynomial;

    std::size_t checks = 0;
    std::size_t failures = 0;

    void check(bool condition, const std::string &label) {
        ++checks;
        if (!condition) {
            ++failures;
            if (failures <= 30) {
                std::cerr << "FAIL: " << label << '\n';
            }
        }
    }

    template <typename T>
    bool equal(T actual, T expected) {
        if constexpr (std::is_floating_point_v<T>) {
            if (actual == expected) {
                return true;
            }
            if (!std::isfinite(actual) || !std::isfinite(expected)) {
                return false;
            }
            const T scale = std::max(T{1}, std::abs(expected));
            return std::abs(actual - expected) <=
                   T{64} * std::numeric_limits<T>::epsilon() * scale;
        } else {
            return actual == expected;
        }
    }

    template <typename T>
    void checkValue(T actual, T expected, const std::string &label) {
        const bool ok = equal(actual, expected);
        check(ok, label);
        if (!ok && failures <= 30) {
            std::cerr << "      expected " << expected << ", got " << actual
                      << '\n';
        }
    }

    template <typename T>
    std::vector<T> normalized(std::vector<T> values) {
        if (values.empty()) {
            return {T{0}};
        }
        while (values.size() > 1 && values.back() == T{0}) {
            values.pop_back();
        }
        return values;
    }

    template <typename T>
    void checkPolynomial(const Polynomial<T> &p, std::vector<T> expected,
                         const std::string &label) {
        expected = normalized(expected);
        const bool zero = expected.size() == 1 && expected[0] == T{0};

        check(p.isZero() == zero, label + ": isZero()");
        const auto degree = p.degree();
        check(degree == (zero
                             ? std::nullopt
                             : std::optional<std::size_t>(expected.size() - 1)),
              label + ": degree()");

        for (std::size_t i = 0; i < expected.size(); ++i) {
            checkValue(p.getCoefficient(i), expected[i],
                       label + ": coefficient " + std::to_string(i));
        }
        checkValue(p.getCoefficient(expected.size()), T{0},
                   label + ": coefficient just beyond degree");
        checkValue(p.getCoefficient(expected.size() + 7), T{0},
                   label + ": distant coefficient");
    }

    template <typename T>
    std::vector<T> referenceAdd(const std::vector<T> &a,
                                const std::vector<T> &b,
                                bool subtract = false) {
        std::vector<T> result(std::max(a.size(), b.size()), T{0});
        for (std::size_t i = 0; i < a.size(); ++i) {
            result[i] = a[i];
        }
        for (std::size_t i = 0; i < b.size(); ++i) {
            if (subtract) {
                result[i] -= b[i];
            } else {
                result[i] += b[i];
            }
        }
        return result;
    }

    // Independent schoolbook convolution: never calls the implementation under
    // test.
    template <typename T>
    std::vector<T> referenceMultiply(const std::vector<T> &a,
                                     const std::vector<T> &b) {
        if (a.empty() || b.empty()) {
            return {T{0}};
        }
        std::vector<T> result(a.size() + b.size() - 1, T{0});
        for (std::size_t i = 0; i < a.size(); ++i) {
            for (std::size_t j = 0; j < b.size(); ++j) {
                result[i + j] += a[i] * b[j];
            }
        }
        return result;
    }

    // Independent forward evaluation, deliberately not Horner's method.
    template <typename T>
    T referenceEvaluate(const std::vector<T> &a, T x) {
        T result = T{0};
        T power = T{1};
        for (std::size_t i = 0; i < a.size(); ++i) {
            result += a[i] * power;
            if (i + 1 < a.size()) {
                power *= x;
            }
        }
        return result;
    }

    void constructorsAndQueries() {
        checkPolynomial(Polynomial<int>(std::vector<int>{}), {0}, "empty");
        checkPolynomial(Polynomial<int>({0, 0, 0}), {0}, "all zeros");
        checkPolynomial(Polynomial<int>({7}), {7}, "constant");
        checkPolynomial(Polynomial<int>({-5}), {-5}, "negative constant");
        checkPolynomial(Polynomial<int>({5, 2, 3, 0, 0}), {5, 2, 3},
                        "trailing zeros");
        checkPolynomial(Polynomial<int>({0, 0, 7, 0}), {0, 0, 7},
                        "leading low-order zeros");
        const Polynomial<int> p({5, 0, -3, 0, 2});
        checkPolynomial(p, {5, 0, -3, 0, 2}, "interior zeros / const object");
        checkValue(p.getCoefficient(std::numeric_limits<std::size_t>::max()), 0,
                   "maximum index");

        std::vector<int> source{1, 2, 3};
        const Polynomial<int> copy(source);
        source[0] = 99;
        checkPolynomial(copy, {1, 2, 3}, "constructor owns coefficient copy");
    }

    void additionAndSubtraction() {
        const Polynomial<int> p({5, 2, 3});
        const Polynomial<int> q({7, 0, -1, 4});
        const Polynomial<int> zero({0});

        checkPolynomial(p.add(q), {12, 2, 2, 4}, "add different degrees");
        checkPolynomial(q.add(p), {12, 2, 2, 4}, "addition commutative");
        checkPolynomial(p + q, {12, 2, 2, 4}, "operator+");
        checkPolynomial(p.subtract(q), {-2, 2, 4, -4},
                        "subtract different degrees");
        checkPolynomial(q - p, {2, -2, -4, 4}, "operator- reversed");
        checkPolynomial(p + zero, {5, 2, 3}, "add zero");
        checkPolynomial(zero - p, {-5, -2, -3}, "zero minus polynomial");
        checkPolynomial(p - p, {0}, "subtract self");
        checkPolynomial(p + Polynomial<int>({4, -2, -3}), {9},
                        "addition leading coefficient cancellation");
        checkPolynomial(p - Polynomial<int>({1, 2, 3}), {4},
                        "subtraction leading coefficient cancellation");
        checkPolynomial(p, {5, 2, 3}, "addition preserves lhs");
        checkPolynomial(q, {7, 0, -1, 4}, "addition preserves rhs");
    }

    void evaluation() {
        const Polynomial<int> p({5, 2, 3, 4});
        checkValue(p.evaluate(2), 53, "Horner positive input");
        checkValue(p.evaluate(-2), -19, "Horner negative input");
        checkValue(p.evaluate(0), 5, "Horner at zero");
        checkValue(p.evaluate(1), 14, "Horner at one");
        checkValue(p.evaluate(-1), 2, "Horner at minus one");
        checkValue(Polynomial<int>({-7}).evaluate(5), -7, "evaluate constant");
        checkValue(Polynomial<int>({0}).evaluate(-100), 0, "evaluate zero");
        checkValue(Polynomial<double>({1.25, -0.5, 2.0}).evaluate(0.5), 1.5,
                   "fractional evaluation");
        checkValue(Polynomial<double>({0.5, 2.0}).evaluate(0.25), 1.0,
                   "linear floating evaluation");
    }

    void knownMultiplications() {
        checkPolynomial(Polynomial<int>({2, 3}) * Polynomial<int>({4, 5}),
                        {8, 22, 15}, "2 by 2 Karatsuba");
        checkPolynomial(Polynomial<int>({1, 2, 3}) * Polynomial<int>({4, 5, 6}),
                        {4, 13, 28, 27, 18}, "3 by 3 odd split");
        checkPolynomial(Polynomial<int>({1, 2}) *
                            Polynomial<int>({1, 2, 3, 4, 5}),
                        {1, 4, 7, 10, 13, 10}, "unequal 2 by 5");
        checkPolynomial(Polynomial<int>({1, 2, 3, 4, 5}) *
                            Polynomial<int>({1, 2}),
                        {1, 4, 7, 10, 13, 10}, "unequal 5 by 2");
        checkPolynomial(Polynomial<int>({1, 1}) * Polynomial<int>({1, -1}),
                        {1, 0, -1}, "product internal cancellation");
        checkPolynomial(Polynomial<int>({2, 3, 4, 5}) *
                            Polynomial<int>({1, 2, 3, 4}),
                        {2, 7, 16, 30, 34, 31, 20}, "4 by 4 recursive split");
        checkPolynomial(Polynomial<int>({0, 0, 1}) *
                            Polynomial<int>({0, 0, 0, 1}),
                        {0, 0, 0, 0, 0, 1}, "monomial shifts");

        const Polynomial<int> p({2, -3, 0, 4});
        const Polynomial<int> zero({0});
        checkPolynomial(p.multiply(Polynomial<int>({-2})), {-4, 6, 0, -8},
                        "constant rhs");
        checkPolynomial(Polynomial<int>({-2}).multiply(p), {-4, 6, 0, -8},
                        "constant lhs");
        checkPolynomial(p * zero, {0}, "zero rhs");
        checkPolynomial(zero * p, {0}, "zero lhs");
        checkPolynomial(zero * zero, {0}, "zero times zero");
        checkPolynomial(p * Polynomial<int>({1}), {2, -3, 0, 4},
                        "multiplicative identity");
        checkPolynomial(Polynomial<int>({-3}) * Polynomial<int>({-2}), {6},
                        "constant product");
        checkPolynomial(p * p,
                        referenceMultiply<int>({2, -3, 0, 4}, {2, -3, 0, 4}),
                        "self multiplication");
        checkPolynomial(p, {2, -3, 0, 4}, "multiplication preserves input");
    }

    void randomizedIntegerTests() {
        std::mt19937 rng(0x4D415448u);
        std::uniform_int_distribution<int> coefficient(-5, 5);
        const std::vector<std::size_t> sizes{0,  1,  2,  3,  4,   5,   7,
                                             8,  9,  15, 16, 17,  31,  32,
                                             33, 63, 64, 65, 127, 128, 129};

        // Cross every selected size with every other size. Includes odd, even,
        // power-of-two, highly unbalanced and empty inputs.
        for (const auto n : sizes) {
            for (const auto m : sizes) {
                for (int trial = 0; trial < 3; ++trial) {
                    std::vector<int> a(n), b(m);
                    for (auto &x : a) {
                        x = coefficient(rng);
                    }
                    for (auto &x : b) {
                        x = coefficient(rng);
                    }

                    // Deliberately exercise normalization and zero halves.
                    if (trial == 1 && !a.empty()) {
                        a.back() = 0;
                    }
                    if (trial == 2 && b.size() > 2) {
                        std::fill(b.begin(), b.begin() + b.size() / 2, 0);
                    }

                    const Polynomial<int> p(a), q(b);
                    const std::string tag = "int n=" + std::to_string(n) +
                                            " m=" + std::to_string(m) +
                                            " trial=" + std::to_string(trial);
                    const auto expectedProduct = referenceMultiply(a, b);

                    checkPolynomial(p.multiply(q), expectedProduct,
                                    tag + " multiply");
                    checkPolynomial(p * q, expectedProduct, tag + " operator*");
                    checkPolynomial(p + q, referenceAdd(a, b),
                                    tag + " operator+");
                    checkPolynomial(p - q, referenceAdd(a, b, true),
                                    tag + " operator-");
                    checkPolynomial(p, a, tag + " lhs unchanged");
                    checkPolynomial(q, b, tag + " rhs unchanged");
                    for (const int x : {-1, 0, 1}) {
                        checkValue(p.evaluate(x), referenceEvaluate(a, x),
                                   tag + " evaluate " + std::to_string(x));
                    }
                }
            }
        }
    }

    void otherCoefficientTypes() {
        checkPolynomial(Polynomial<long long>({100000LL, 200000LL}) *
                            Polynomial<long long>({300000LL, 400000LL}),
                        {30000000000LL, 100000000000LL, 80000000000LL},
                        "long long coefficients exceed int range");
        checkPolynomial(Polynomial<unsigned int>({1u, 2u, 3u}) *
                            Polynomial<unsigned int>({4u, 5u}),
                        {4u, 13u, 22u, 15u}, "unsigned multiplication");

        std::mt19937 rng(0x504F4C59u);
        std::uniform_int_distribution<int> coefficient(-8, 8);
        // Binary fractions keep arithmetic exact for these small magnitudes.
        for (std::size_t n = 2; n <= 25; ++n) {
            for (const std::size_t m : {2u, 3u, 7u, 16u, 25u}) {
                std::vector<double> a(n), b(m);
                for (auto &x : a) {
                    x = coefficient(rng) / 8.0;
                }
                for (auto &x : b) {
                    x = coefficient(rng) / 8.0;
                }
                const Polynomial<double> p(a), q(b);
                checkPolynomial(p * q, referenceMultiply(a, b),
                                "fractional n=" + std::to_string(n) +
                                    " m=" + std::to_string(m));
            }
        }

        checkPolynomial(Polynomial<float>({0.5f, 1.25f}) *
                            Polynomial<float>({2.0f, -0.5f}),
                        {1.0f, 2.25f, -0.625f}, "float multiplication");
    }

    template <typename Exception, typename Function>
    void checkThrows(Function function, const std::string &label) {
        try {
            function();
            check(false, label + ": expected exception");
        } catch (const Exception &) {
            check(true, label);
        } catch (const std::exception &e) {
            check(false, label + ": wrong exception: " + e.what());
        } catch (...) {
            check(false, label + ": unexpected non-standard exception");
        }
    }

    // Check both the active variant alternative and its mathematical value.
    // Exact integral results must not be silently promoted, and promoted
    // results must not be silently truncated.
    template <typename T, typename R>
    void checkPromotedPolynomial(const algebra::PromotedPolynomial<T> &actual,
                                 std::vector<R> expected,
                                 const std::string &label) {
        if constexpr (std::is_integral_v<T>) {
            const auto *p = std::get_if<Polynomial<R>>(&actual);
            check(p != nullptr, label + ": coefficient type");
            if (p != nullptr) {
                checkPolynomial(*p, std::move(expected), label);
            }
        } else {
            static_assert(std::is_same_v<T, R>);
            checkPolynomial(actual, std::move(expected), label);
        }
    }

    template <typename T, typename R>
    void checkPromotedScalar(const algebra::PromotedScalar<T> &actual,
                             R expected, const std::string &label) {
        if constexpr (std::is_integral_v<T>) {
            const auto *value = std::get_if<R>(&actual);
            check(value != nullptr, label + ": scalar type");
            if (value != nullptr) {
                checkValue(*value, expected, label);
            }
        } else {
            static_assert(std::is_same_v<T, R>);
            checkValue(actual, expected, label);
        }
    }

    template <typename T, typename R = T>
    void checkDivision(const std::vector<T> &dividend,
                       const std::vector<T> &divisor,
                       const std::vector<R> &expectedQuotient,
                       const std::vector<R> &expectedRemainder,
                       const std::string &label) {
        const Polynomial<T> p(dividend), d(divisor);
        try {
            const auto result = p.divmod(d);

            const auto verify =
                [&](const std::pair<Polynomial<R>, Polynomial<R>> &division) {
                    const auto &[q, r] = division;
                    checkPolynomial(q, expectedQuotient, label + " quotient");
                    checkPolynomial(r, expectedRemainder, label + " remainder");

                    const auto rd = r.degree();
                    const auto dd = d.degree();
                    check(r.isZero() || (rd && dd && *rd < *dd),
                          label + " remainder degree bound");

                    // Convert the original operands independently of cast(), so
                    // reconstruction works even when division promotes.
                    const Polynomial<R> promotedDivisor(
                        std::vector<R>(divisor.begin(), divisor.end()));
                    checkPolynomial(
                        promotedDivisor * q + r,
                        std::vector<R>(dividend.begin(), dividend.end()),
                        label + " P = DQ + R");
                };

            if constexpr (std::is_integral_v<T>) {
                using ExpectedPair = std::pair<Polynomial<R>, Polynomial<R>>;
                const auto *division = std::get_if<ExpectedPair>(&result);
                check(division != nullptr, label + " divmod coefficient type");
                if (division != nullptr) {
                    verify(*division);
                }
            } else {
                static_assert(std::is_same_v<T, R>);
                verify(result);
            }

            checkPromotedPolynomial<T, R>(p.divide(d), expectedQuotient,
                                          label + " divide()");
            checkPromotedPolynomial<T, R>(p.mod(d), expectedRemainder,
                                          label + " mod()");
            checkPromotedPolynomial<T, R>(p / d, expectedQuotient,
                                          label + " operator/");
            checkPromotedPolynomial<T, R>(p % d, expectedRemainder,
                                          label + " operator%");

            checkPolynomial(p, dividend, label + " dividend unchanged");
            checkPolynomial(d, divisor, label + " divisor unchanged");
        } catch (const std::exception &e) {
            check(false, label + ": unexpected exception: " + e.what());
        }
    }

    void knownDivisions() {
        checkDivision<int>({2, 3, 1}, {1, 1}, {2, 1}, {0}, "exact division");
        checkDivision<int>({7, 7, 2}, {1, 2}, {3, 1}, {4}, "nonzero remainder");
        checkDivision<double>({7, 6, 11, 6}, {3, 2}, {1.5, 1.0, 3.0}, {2.5},
                              "fractional quotient and remainder");
        checkDivision<int>({1, 2}, {1, 2, 3}, {0}, {1, 2},
                           "divisor degree larger than dividend");
        checkDivision<int>({4, 6}, {1, 3}, {2}, {2},
                           "equal degrees with remainder");
        checkDivision<int>({-2, 4, -6}, {2}, {-1, 2, -3}, {0},
                           "nonzero constant divisor");
        checkDivision<int>({10}, {-2}, {-5}, {0}, "constant by constant");
        checkDivision<int>({0}, {3}, {0}, {0}, "zero by constant");
        checkDivision<int>({0, 0, 0}, {1, 2}, {0}, {0},
                           "normalized zero dividend");
        checkDivision<int>({}, {1, 2}, {0}, {0}, "empty dividend");
        checkDivision<int>({2, 3, 1, 0, 0}, {1, 1, 0}, {2, 1}, {0},
                           "trailing zeros in both operands");
        checkDivision<int>({0, 0, 0, 5}, {0, 1}, {0, 0, 5}, {0},
                           "monomial divisor with zero constant term");
        checkDivision<int>({1, 2, 1, 1}, {1, 1}, {2, 0, 1}, {-1},
                           "degree drops after interior cancellation");
        checkDivision<int>({1, 2, 1}, {1, 2, 1}, {1}, {0}, "self division");
        checkDivision<long long>({100000000000LL, 200000000000LL}, {100000LL},
                                 {1000000LL, 2000000LL}, {0LL},
                                 "long long division");
        checkDivision<unsigned int>({2u, 5u, 2u}, {1u, 2u}, {2u, 1u}, {0u},
                                    "unsigned exact division");
        checkDivision<float>({1.25f, 3.0f, 1.0f}, {1.0f, 2.0f}, {1.25f, 0.5f},
                             {0.0f}, "float dyadic division");
    }

    void divisionExceptions() {
        const Polynomial<int> p({1, 2, 3});
        const Polynomial<int> zero({0, 0});
        checkThrows<std::invalid_argument>([&] { (void)p.divmod(zero); },
                                           "divmod by zero");
        checkThrows<std::invalid_argument>([&] { (void)p.divide(zero); },
                                           "divide by zero");
        checkThrows<std::invalid_argument>([&] { (void)p.mod(zero); },
                                           "mod by zero");
        checkThrows<std::invalid_argument>([&] { (void)(p / zero); },
                                           "operator/ by zero");
        checkThrows<std::invalid_argument>([&] { (void)(p % zero); },
                                           "operator% by zero");
        checkThrows<std::invalid_argument>([&] { (void)zero.divmod(zero); },
                                           "zero divided by zero");
        checkThrows<std::invalid_argument>(
            [&] { (void)p.divmod(Polynomial<int>(std::vector<int>{})); },
            "empty divisor");
    }

    void promotedDivisions() {
        checkDivision<int, double>({0, 3}, {0, 2}, {1.5}, {0.0},
                                   "fractional leading quotient");
        checkDivision<int, double>({1}, {2}, {0.5}, {0.0},
                                   "integer quotient smaller than one");
        checkDivision<int, double>({1, 3, 4}, {1, 2}, {0.5, 2.0}, {0.5},
                                   "promotion after an exact first iteration");
        checkDivision<int, double>({1, -3}, {2}, {0.5, -1.5}, {0.0},
                                   "negative promoted quotient");
        checkDivision<long long, double>({3LL}, {2LL}, {1.5}, {0.0},
                                         "long long fractional division");
        checkDivision<unsigned int, double>({3u}, {2u}, {1.5}, {0.0},
                                            "unsigned fractional division");
        checkDivision<unsigned int, double>({1u, 2u}, {2u, 1u}, {2.0}, {-3.0},
                                            "unsigned negative remainder");

        const int lo = std::numeric_limits<int>::lowest();
        const int hi = std::numeric_limits<int>::max();

        checkDivision<int, double>(
            {lo}, {-1}, {-static_cast<double>(lo)}, {0.0},
            "minimum signed coefficient divided by minus one");
        checkDivision<int, double>({0, hi}, {-2, 1}, {static_cast<double>(hi)},
                                   {2.0 * hi},
                                   "scaled divisor multiplication overflow");
        checkDivision<int, double>({lo, 1}, {1, 1}, {1.0},
                                   {static_cast<double>(lo) - 1.0},
                                   "remainder subtraction overflow");

        // Random dyadic fractional quotients ensure both the promotion branch
        // and reconstruction are exercised without non-dyadic roundoff.
        std::mt19937 rng(0x50524F4Du);
        std::uniform_int_distribution<int> coefficient(-4, 4);
        for (std::size_t n = 1; n <= 12; ++n) {
            for (std::size_t m = 1; m <= 8; ++m) {
                std::vector<int> divisor(m);
                std::vector<double> quotient(n), remainder(m - 1);
                for (auto &c : divisor) {
                    c = 2 * coefficient(rng);
                }
                for (auto &c : quotient) {
                    c = coefficient(rng) / 2.0;
                }
                for (auto &c : remainder) {
                    c = coefficient(rng);
                }
                divisor.back() = 2;
                quotient.back() = 1.5;

                const auto dividend = referenceAdd(
                    referenceMultiply(
                        std::vector<double>(divisor.begin(), divisor.end()),
                        quotient),
                    remainder);
                checkDivision<int, double>(
                    std::vector<int>(dividend.begin(), dividend.end()), divisor,
                    quotient, remainder,
                    "random promoted division n=" + std::to_string(n) +
                        " m=" + std::to_string(m));
            }
        }
    }

    template <typename T>
    void randomizedDivisions(bool fractional) {
        std::mt19937 rng(0x4449564Du);
        std::uniform_int_distribution<int> coefficient(-4, 4);
        const std::vector<std::size_t> sizes{1, 2, 3, 5, 8, 16, 32, 64};

        for (const auto qn : sizes) {
            for (const auto dn : sizes) {
                for (int trial = 0; trial < 4; ++trial) {
                    std::vector<T> q(qn), d(dn), r(dn - 1);
                    const auto randomCoefficient = [&]() -> T {
                        if (fractional) {
                            return static_cast<T>(coefficient(rng)) / T{4};
                        }
                        return static_cast<T>(coefficient(rng));
                    };
                    for (auto &c : q) {
                        c = randomCoefficient();
                    }
                    for (auto &c : d) {
                        c = randomCoefficient();
                    }
                    for (auto &c : r) {
                        c = randomCoefficient();
                    }

                    // Nonzero leading divisor coefficients, including negative
                    // and non-monic cases. Powers of two preserve dyadic
                    // exactness.
                    d.back() = trial % 2 == 0 ? T{2} : T{-4};
                    if (trial == 1) {
                        q.back() = T{0};
                    }
                    if (trial == 2) {
                        std::fill(r.begin(), r.end(), T{0});
                    }
                    if (trial == 3) {
                        q.front() = T{0};
                    }

                    // Construct P from a known quotient and remainder using
                    // independent reference arithmetic, not the library itself.
                    const auto p = referenceAdd(referenceMultiply(d, q), r);
                    const std::string tag =
                        std::string(fractional ? "double" : "int") +
                        " division qn=" + std::to_string(qn) +
                        " dn=" + std::to_string(dn) +
                        " trial=" + std::to_string(trial);

                    checkDivision(p, d, q, r, tag);
                }
            }
        }
    }

    // Public API type contracts, independent of runtime value checks.
    using IntPolynomial = Polynomial<int>;
    using FloatPolynomial = Polynomial<float>;
    using IntPolyVariant = std::variant<IntPolynomial, Polynomial<double>>;
    using IntPair = std::pair<IntPolynomial, IntPolynomial>;
    using DoublePair = std::pair<Polynomial<double>, Polynomial<double>>;

    static_assert(std::is_same_v<decltype(std::declval<IntPolynomial>().divmod(
                                     std::declval<IntPolynomial>())),
                                 std::variant<IntPair, DoublePair>>);
    static_assert(std::is_same_v<decltype(std::declval<IntPolynomial>().divide(
                                     std::declval<IntPolynomial>())),
                                 IntPolyVariant>);
    static_assert(std::is_same_v<decltype(std::declval<IntPolynomial>().mod(
                                     std::declval<IntPolynomial>())),
                                 IntPolyVariant>);
    static_assert(
        std::is_same_v<decltype(std::declval<IntPolynomial>().integral()),
                       IntPolyVariant>);
    static_assert(
        std::is_same_v<decltype(std::declval<IntPolynomial>().antiDerivative()),
                       IntPolyVariant>);
    static_assert(
        std::is_same_v<decltype(std::declval<IntPolynomial>().integral(0, 1)),
                       std::variant<int, double>>);
    static_assert(
        std::is_same_v<decltype(std::declval<FloatPolynomial>().integral()),
                       FloatPolynomial>);
    static_assert(
        std::is_same_v<decltype(std::declval<FloatPolynomial>().integral(0, 1)),
                       float>);
    static_assert(
        std::is_same_v<decltype(std::declval<IntPolynomial>().cast<double>()),
                       Polynomial<double>>);
    static_assert(
        std::is_same_v<decltype(std::declval<IntPolynomial>().monic()),
                       IntPolyVariant>);
    static_assert(std::is_same_v<decltype(std::declval<IntPolynomial>().gcd(
                                     std::declval<IntPolynomial>())),
                                 IntPolyVariant>);
    static_assert(std::is_same_v<decltype(std::declval<IntPolynomial>().lcm(
                                     std::declval<IntPolynomial>())),
                                 IntPolyVariant>);

    void coefficientOperations() {
        const Polynomial<int> p({3, -2, 0, 5});
        const Polynomial<int> zero({0});

        checkValue(p[0], 3, "operator[] constant");
        checkValue(p[1], -2, "operator[] negative coefficient");
        checkValue(p[2], 0, "operator[] interior zero");
        checkValue(p[3], 5, "operator[] leading coefficient");
        checkValue(p[4], 0, "operator[] beyond degree");
        checkValue(p[std::numeric_limits<std::size_t>::max()], 0,
                   "operator[] maximum index");

        checkPolynomial(p.insertBefore(0, 7), {7, 3, -2, 0, 5},
                        "insertBefore first");
        checkPolynomial(p.insertBefore(2, 7), {3, -2, 7, 0, 5},
                        "insertBefore inside");
        checkPolynomial(p.insertBefore(4, 7), {3, -2, 0, 5, 7},
                        "insertBefore one past last");
        checkPolynomial(p.insertBefore(2, 3, 7), {3, -2, 7, 7, 7, 0, 5},
                        "insertBefore repeated value");
        checkPolynomial(p.insertBefore(0, 2, 0), {0, 0, 3, -2, 0, 5},
                        "insertBefore repeated zero");
        checkPolynomial(p.insertBefore(4, 2, 0), {3, -2, 0, 5},
                        "insertBefore normalization");
        checkPolynomial(p.insertBefore(1, 0, 9), {3, -2, 0, 5},
                        "insertBefore zero copies");

        checkPolynomial(p.insertAfter(0, 7), {3, 7, -2, 0, 5},
                        "insertAfter first");
        checkPolynomial(p.insertAfter(2, 7), {3, -2, 0, 7, 5},
                        "insertAfter inside");
        checkPolynomial(p.insertAfter(3, 7), {3, -2, 0, 5, 7},
                        "insertAfter last");
        checkPolynomial(p.insertAfter(1, 2, 7), {3, -2, 7, 7, 0, 5},
                        "insertAfter repeated value");
        checkPolynomial(p.insertAfter(3, 3, 0), {3, -2, 0, 5},
                        "insertAfter normalization");
        checkPolynomial(p.insertAfter(0, 0, 9), {3, -2, 0, 5},
                        "insertAfter zero copies");
        checkPolynomial(zero.insertAfter(0, 3), {0, 3}, "insert into zero");

        checkThrows<std::out_of_range>([&] { (void)p.insertBefore(5, 1); },
                                       "insertBefore invalid index");
        checkThrows<std::out_of_range>([&] { (void)p.insertBefore(5, 2, 1); },
                                       "insertBefore invalid repeated index");
        checkThrows<std::out_of_range>([&] { (void)p.insertAfter(4, 1); },
                                       "insertAfter invalid index");
        checkThrows<std::out_of_range>([&] { (void)p.insertAfter(4, 2, 1); },
                                       "insertAfter invalid repeated index");
        checkThrows<std::length_error>(
            [&] {
                (void)p.insertBefore(0, std::numeric_limits<std::size_t>::max(),
                                     1);
            },
            "insertBefore coefficient count overflow");
        checkThrows<std::length_error>(
            [&] {
                (void)p.insertAfter(0, std::numeric_limits<std::size_t>::max(),
                                    1);
            },
            "insertAfter coefficient count overflow");

        checkPolynomial(p.shift(0), {3, -2, 0, 5}, "zero shift");
        checkPolynomial(p.shift(1), {0, 3, -2, 0, 5}, "positive shift");
        checkPolynomial(p.shift(3), {0, 0, 0, 3, -2, 0, 5},
                        "multiple positive shift");
        checkPolynomial(p.shift(-1), {-2, 0, 5}, "negative shift");
        checkPolynomial(p.shift(-2), {0, 5}, "multiple negative shift");
        checkPolynomial(p.shift(-3), {5}, "shift to constant");
        checkPolynomial(p.shift(-4), {0}, "shift past degree");
        checkPolynomial(p.shift(std::numeric_limits<int>::min()), {0},
                        "minimum signed shift without overflow");
        checkPolynomial(zero.shift(std::numeric_limits<int>::max()), {0},
                        "zero polynomial with large positive shift");
        checkPolynomial(zero.shift(-3), {0}, "zero polynomial negative shift");
        checkPolynomial(p.shift(4).shift(-4), {3, -2, 0, 5},
                        "positive then negative shift identity");
        checkPolynomial(p, {3, -2, 0, 5},
                        "coefficient operations preserve input");
    }

    void differentiationAndIntegration() {
        const Polynomial<int> p({2, -4, 6, 8});
        checkPolynomial(p.differentiate(), {-4, 12, 24}, "differentiate cubic");
        checkPolynomial(p.differentiate().differentiate(), {12, 48},
                        "differentiate twice");
        checkPolynomial(Polynomial<int>({3, -5}).differentiate(), {-5},
                        "differentiate linear");
        checkPolynomial(Polynomial<int>({7}).differentiate(), {0},
                        "differentiate constant");
        checkPolynomial(Polynomial<int>({0}).differentiate(), {0},
                        "differentiate zero");
        checkPolynomial(Polynomial<double>({1.0, 0.5, -0.25}).differentiate(),
                        {0.5, -0.5}, "differentiate floating polynomial");

        checkPromotedPolynomial<int, int>(p.integral(), {0, 2, -2, 2, 2},
                                          "exact integral default constant");
        checkPromotedPolynomial<int, int>(p.integral(7), {7, 2, -2, 2, 2},
                                          "exact integral explicit constant");
        checkPromotedPolynomial<int, int>(
            p.antiDerivative(-3), {-3, 2, -2, 2, 2}, "antiderivative alias");
        checkPromotedPolynomial<int, int>(p.antiDerivative(), {0, 2, -2, 2, 2},
                                          "antiderivative default constant");
        checkPromotedPolynomial<int, int>(Polynomial<int>({0}).integral(8), {8},
                                          "integral zero with constant");
        checkPromotedPolynomial<int, int>(Polynomial<int>({0}).integral(), {0},
                                          "integral zero");
        checkPromotedPolynomial<int, double>(
            Polynomial<int>({1, 3, -2}).integral(4),
            {4.0, 1.0, 1.5, -2.0 / 3.0},
            "fractional integral promotes entire polynomial");
        checkPromotedPolynomial<int, double>(
            Polynomial<int>({0, -1}).antiDerivative(), {0.0, 0.0, -0.5},
            "negative fractional antiderivative");
        checkPromotedPolynomial<unsigned int, double>(
            Polynomial<unsigned int>({0u, 1u}).integral(), {0.0, 0.0, 0.5},
            "unsigned fractional integral");
        checkPromotedPolynomial<float, float>(
            Polynomial<float>({1.0f, 0.5f}).integral(2.0f), {2.0f, 1.0f, 0.25f},
            "float integral preserves type");
        checkPromotedPolynomial<long double, long double>(
            Polynomial<long double>({2.0L, 3.0L}).integral(),
            {0.0L, 2.0L, 1.5L}, "long double integral preserves type");

        const auto exact = p.integral();
        if (const auto *integral = std::get_if<Polynomial<int>>(&exact)) {
            checkPolynomial(integral->differentiate(), {2, -4, 6, 8},
                            "derivative of exact integral");
        } else {
            check(false,
                  "derivative of exact integral: wrong coefficient type");
        }
        const Polynomial<int> f({1, 3, -2});
        const auto fractional = f.integral();
        if (const auto *integral =
                std::get_if<Polynomial<double>>(&fractional)) {
            checkPolynomial(integral->differentiate(), {1.0, 3.0, -2.0},
                            "derivative of promoted integral");
        } else {
            check(false,
                  "derivative of promoted integral: wrong coefficient type");
        }

        const int lo = std::numeric_limits<int>::lowest();
        const int hi = std::numeric_limits<int>::max();
        checkPromotedPolynomial<int, int>(
            Polynomial<int>({lo, lo}).integral(), {0, lo, lo / 2},
            "integral of lowest signed coefficients");

        // The exponent may exceed the range of the coefficient type.
        const auto exponent =
            static_cast<std::size_t>(std::numeric_limits<signed char>::max()) +
            1;
        std::vector<signed char> narrow(exponent, 0);
        narrow.back() = std::numeric_limits<signed char>::lowest();
        std::vector<signed char> narrowExpected(exponent + 1, 0);
        narrowExpected.back() = -1;
        checkPromotedPolynomial<signed char, signed char>(
            Polynomial<signed char>(narrow).integral(), narrowExpected,
            "integral exponent exceeds signed coefficient range");

        const Polynomial<int> g({2, 4, 6});
        checkPromotedScalar<int, int>(g.integral(0, 2), 28,
                                      "definite integral exact");
        checkPromotedScalar<int, int>(g.integral(2, 0), -28,
                                      "reversed exact bounds");
        checkPromotedScalar<int, int>(g.integral(2, 2), 0,
                                      "equal exact bounds");
        checkPromotedScalar<int, int>(Polynomial<int>({2}).integral(-2, 3), 10,
                                      "constant definite integral across zero");
        checkPromotedScalar<int, double>(Polynomial<int>({0, 1}).integral(0, 1),
                                         0.5, "definite fractional integral");
        checkPromotedScalar<int, double>(Polynomial<int>({0, 1}).integral(0, 2),
                                         2.0,
                                         "promoted integral with whole result");
        checkPromotedScalar<int, double>(Polynomial<int>({hi}).integral(0, 2),
                                         2.0 * hi,
                                         "definite evaluation overflow");
        checkPromotedScalar<int, double>(Polynomial<int>({hi}).integral(-1, 1),
                                         2.0 * hi,
                                         "definite subtraction overflow");
        checkPromotedScalar<unsigned int, double>(
            Polynomial<unsigned int>({2u}).integral(3u, 1u), -4.0,
            "unsigned reversed definite bounds");
        checkPromotedScalar<double, double>(
            Polynomial<double>({0.0, 1.0}).integral(-1.0, 2.0), 1.5,
            "double definite integral");
        checkPromotedScalar<float, float>(
            Polynomial<float>({2.0f}).integral(0.5f, 1.5f), 2.0f,
            "float definite integral");
        checkPolynomial(p, {2, -4, 6, 8}, "calculus preserves input");
    }

    void compoundAssignments() {
        const Polynomial<int> q({1, 1});
        Polynomial<int> p({2, 3, 1});
        check(&(p += q) == &p, "operator+= returns lhs reference");
        checkPolynomial(p, {3, 4, 1}, "operator+=");
        check(&(p -= q) == &p, "operator-= returns lhs reference");
        checkPolynomial(p, {2, 3, 1}, "operator-=");
        check(&(p *= q) == &p, "operator*= returns lhs reference");
        checkPolynomial(p, {2, 5, 4, 1}, "operator*=");
        check(&(p /= q) == &p, "operator/= returns lhs reference");
        checkPolynomial(p, {2, 3, 1}, "operator/=");
        p += Polynomial<int>({4});
        check(&(p %= q) == &p, "operator%= returns lhs reference");
        checkPolynomial(p, {4}, "operator%=");

        Polynomial<int> self({1, 2});
        self += self;
        checkPolynomial(self, {2, 4}, "self +=");
        self *= self;
        checkPolynomial(self, {4, 16, 16}, "self *=");
        self /= self;
        checkPolynomial(self, {1}, "self /=");
        self %= self;
        checkPolynomial(self, {0}, "self %=");
        self = Polynomial<int>({1, 2});
        self -= self;
        checkPolynomial(self, {0}, "self -=");

        Polynomial<int> chain({1});
        (chain += q) *= q;
        checkPolynomial(chain, {2, 3, 1}, "chained compound assignments");

        Polynomial<int> fractional({0, 3});
        const Polynomial<int> twoX({0, 2});
        checkThrows<std::domain_error>([&] { fractional /= twoX; },
                                       "compound division rejects promotion");
        checkPolynomial(fractional, {0, 3}, "failed /= leaves lhs unchanged");
        checkThrows<std::domain_error>([&] { fractional %= twoX; },
                                       "compound remainder rejects promotion");
        checkPolynomial(fractional, {0, 3}, "failed %= leaves lhs unchanged");
        const Polynomial<int> zero({0});
        checkThrows<std::invalid_argument>([&] { fractional /= zero; },
                                           "compound divide by zero");
        checkThrows<std::invalid_argument>([&] { fractional %= zero; },
                                           "compound remainder by zero");
        checkPolynomial(fractional, {0, 3},
                        "zero divisor leaves lhs unchanged");

        Polynomial<double> floating({0.0, 3.0});
        floating /= Polynomial<double>({0.0, 2.0});
        checkPolynomial(floating, {1.5}, "floating compound division");
        floating = Polynomial<double>({1.0, 3.0});
        floating %= Polynomial<double>({0.0, 2.0});
        checkPolynomial(floating, {1.0}, "floating compound remainder");
        checkPolynomial(q, {1, 1}, "compound assignments preserve rhs");
    }

    void powersAndComposition() {
        const Polynomial<int> p({1, -1}), zero({0}), one({1});
        checkPolynomial(p.power(0), {1}, "power zero");
        checkPolynomial(zero.power(0), {1}, "zero to zero");
        checkPolynomial(zero.power(5), {0}, "zero to positive power");
        checkPolynomial(one.power(100), {1}, "one to positive power");
        checkPolynomial(p.power(1), {1, -1}, "power one");
        checkPolynomial(p.power(2), {1, -2, 1}, "power two");
        checkPolynomial(p.power(5), {1, -5, 10, -10, 5, -1}, "power odd");
        checkPolynomial(p.power(6), {1, -6, 15, -20, 15, -6, 1}, "power even");
        checkPolynomial(Polynomial<int>({-2}).power(3), {-8}, "constant power");
        checkPolynomial(Polynomial<int>({0, 2}).power(4), {0, 0, 0, 0, 16},
                        "monomial power");
        checkPolynomial(Polynomial<double>({0.5, 0.5}).power(3),
                        {0.125, 0.375, 0.375, 0.125}, "floating power");
        checkThrows<std::invalid_argument>([&] { (void)p.power(-1); },
                                           "negative polynomial exponent");
        checkThrows<std::invalid_argument>([&] { (void)zero.power(-1); },
                                           "negative zero exponent");

        std::vector<int> repeated{1};
        for (int exponent = 0; exponent <= 10; ++exponent) {
            checkPolynomial(p.power(exponent), repeated,
                            "power independent repeated convolution " +
                                std::to_string(exponent));
            repeated = referenceMultiply(repeated, std::vector<int>{1, -1});
        }

        const Polynomial<int> f({5, 2, 3}), g({1, 1}), x({0, 1});
        checkPolynomial(f.compose(g), {10, 8, 3}, "quadratic compose linear");
        checkPolynomial(g.compose(f), {6, 2, 3},
                        "composition is not commutative");
        checkPolynomial(f.compose(x), {5, 2, 3}, "compose identity");
        checkPolynomial(f.compose(zero), {5}, "compose zero");
        checkPolynomial(zero.compose(f), {0}, "zero outer polynomial");
        checkPolynomial(Polynomial<int>({7}).compose(f), {7}, "constant outer");
        checkPolynomial(f.compose(Polynomial<int>({2})), {21},
                        "constant inner");
        checkPolynomial(
            Polynomial<int>({1, 0, 1}).compose(Polynomial<int>({0, 1, 1})),
            {1, 0, 1, 2, 1}, "quadratic compose quadratic");
        checkPolynomial(Polynomial<double>({0.5, -0.25, 1.0})
                            .compose(Polynomial<double>({0.5, 2.0})),
                        {0.625, 1.5, 4.0}, "floating composition");

        const Polynomial<int> composed = f.compose(g);
        for (int k = -5; k <= 5; ++k) {
            checkValue(composed.evaluate(k), f.evaluate(g.evaluate(k)),
                       "composition evaluation identity " + std::to_string(k));
        }
        checkPolynomial(f, {5, 2, 3}, "composition preserves outer polynomial");
        checkPolynomial(g, {1, 1}, "composition preserves inner polynomial");
        checkPolynomial(p, {1, -1}, "power preserves input");
    }

    void casts() {
        const Polynomial<int> p({-3, 0, 5});
        checkPolynomial(p.cast<int>(), {-3, 0, 5}, "identity cast");
        checkPolynomial(p.cast<double>(), {-3.0, 0.0, 5.0}, "int to double");
        checkPolynomial(p.cast<long long>(), {-3LL, 0LL, 5LL},
                        "int to long long");
        checkPolynomial(Polynomial<double>({1.75, -2.75, 0.25}).cast<int>(),
                        {1, -2},
                        "floating to integral truncation and normalization");
        checkPolynomial(Polynomial<double>({0.25, -0.25}).cast<int>(), {0},
                        "cast normalizes zero");
        checkPolynomial(Polynomial<int>({0, 3, 5}).cast<unsigned int>(),
                        {0u, 3u, 5u}, "nonnegative signed to unsigned");
        checkPolynomial(Polynomial<unsigned int>({1u, 2u}).cast<int>(), {1, 2},
                        "representable unsigned to signed");
        checkPolynomial(Polynomial<long double>({0.5L, 1.25L}).cast<float>(),
                        {0.5f, 1.25f}, "long double to float");
        checkThrows<std::out_of_range>(
            [&] { (void)p.cast<unsigned int>(); },
            "negative signed coefficient to unsigned");
        checkThrows<std::out_of_range>(
            [] {
                (void)Polynomial<int>({std::numeric_limits<int>::max()})
                    .cast<signed char>();
            },
            "signed narrowing out of range");
        checkThrows<std::out_of_range>(
            [] {
                (void)Polynomial<unsigned long long>(
                    {std::numeric_limits<unsigned long long>::max()})
                    .cast<int>();
            },
            "unsigned narrowing out of range");
        checkThrows<std::out_of_range>(
            [] {
                (void)Polynomial<double>({std::numeric_limits<double>::max()})
                    .cast<int>();
            },
            "floating to integral out of range");
        checkThrows<std::out_of_range>(
            [] {
                (void)Polynomial<double>({std::numeric_limits<double>::max()})
                    .cast<float>();
            },
            "floating narrowing overflow");
        checkThrows<std::out_of_range>(
            [] {
                (void)Polynomial<double>(
                    {std::numeric_limits<double>::infinity()})
                    .cast<int>();
            },
            "infinity to integral");
        checkThrows<std::out_of_range>(
            [] {
                (void)Polynomial<double>(
                    {std::numeric_limits<double>::quiet_NaN()})
                    .cast<int>();
            },
            "NaN to integral");
        checkPolynomial(p.cast<double>().cast<int>(), {-3, 0, 5},
                        "cast round trip");
        checkPolynomial(p, {-3, 0, 5}, "cast preserves source");
    }

    void monicGcdLcm() {
        const Polynomial<int> zero({0}), p({2, 3, 1}), q({3, 4, 1});
        checkPromotedPolynomial<int, int>(p.monic(), {2, 3, 1},
                                          "already monic");
        checkPromotedPolynomial<int, int>(Polynomial<int>({-4, -2}).monic(),
                                          {2, 1},
                                          "negative leading coefficient");
        checkPromotedPolynomial<int, int>(Polynomial<int>({7}).monic(), {1},
                                          "monic constant");
        checkPromotedPolynomial<int, double>(Polynomial<int>({1, 2}).monic(),
                                             {0.5, 1.0}, "monic promotion");
        checkPromotedPolynomial<double, double>(
            Polynomial<double>({1.0, 2.0}).monic(), {0.5, 1.0},
            "floating monic");
        checkThrows<std::invalid_argument>([&] { (void)zero.monic(); },
                                           "zero polynomial cannot be monic");

        checkPromotedPolynomial<int, int>(p.gcd(q), {1, 1},
                                          "gcd shared linear factor");
        checkPromotedPolynomial<int, int>(q.gcd(p), {1, 1}, "gcd symmetry");
        checkPromotedPolynomial<int, int>(p.gcd(p), {2, 3, 1}, "gcd self");
        checkPromotedPolynomial<int, int>(zero.gcd(p), {2, 3, 1},
                                          "gcd zero lhs");
        checkPromotedPolynomial<int, int>(p.gcd(zero), {2, 3, 1},
                                          "gcd zero rhs");
        checkPromotedPolynomial<int, int>(zero.gcd(zero), {0}, "gcd both zero");
        checkPromotedPolynomial<int, int>(
            Polynomial<int>({1, 1}).gcd(Polynomial<int>({2, 1})), {1},
            "gcd coprime");
        checkPromotedPolynomial<int, int>(
            Polynomial<int>({6}).gcd(Polynomial<int>({3})), {1},
            "monic gcd of constants");
        checkPromotedPolynomial<int, double>(
            Polynomial<int>({1, 1}).gcd(Polynomial<int>({2, 2})), {1.0, 1.0},
            "gcd stays promoted after fractional division");
        checkPromotedPolynomial<int, double>(
            Polynomial<int>({1, 2}).gcd(zero), {0.5, 1.0},
            "gcd monic normalization promotes");
        checkPromotedPolynomial<double, double>(
            p.cast<double>().gcd(q.cast<double>()), {1.0, 1.0}, "floating gcd");
        checkPromotedPolynomial<int, int>(
            Polynomial<int>({1, 2, 1}).gcd(Polynomial<int>({1, 3, 3, 1})),
            {1, 2, 1}, "gcd repeated factors");

        checkPromotedPolynomial<int, int>(p.lcm(q), {6, 11, 6, 1},
                                          "lcm shared factor");
        checkPromotedPolynomial<int, int>(q.lcm(p), {6, 11, 6, 1},
                                          "lcm symmetry");
        checkPromotedPolynomial<int, int>(p.lcm(p), {2, 3, 1}, "lcm self");
        checkPromotedPolynomial<int, int>(p.lcm(zero), {0}, "lcm zero rhs");
        checkPromotedPolynomial<int, int>(zero.lcm(p), {0}, "lcm zero lhs");
        checkPromotedPolynomial<int, int>(zero.lcm(zero), {0}, "lcm both zero");
        checkPromotedPolynomial<int, int>(
            Polynomial<int>({1, 1}).lcm(Polynomial<int>({2, 1})), {2, 3, 1},
            "lcm coprime factors");
        checkPromotedPolynomial<int, double>(
            Polynomial<int>({1, 2}).lcm(Polynomial<int>({1, 1})),
            {0.5, 1.5, 1.0}, "lcm promotion");
        checkPromotedPolynomial<double, double>(
            p.cast<double>().lcm(q.cast<double>()), {6.0, 11.0, 6.0, 1.0},
            "floating lcm");
        checkPolynomial(p, {2, 3, 1}, "monic/gcd/lcm preserve lhs");
        checkPolynomial(q, {3, 4, 1}, "gcd/lcm preserve rhs");

        // The monic lcm divides exactly by either monic input, and gcd*lcm
        // equals the monic product for these exact small integer polynomials.
        const auto gcdResult = p.gcd(q);
        const auto lcmResult = p.lcm(q);
        const auto *gcd = std::get_if<Polynomial<int>>(&gcdResult);
        const auto *lcm = std::get_if<Polynomial<int>>(&lcmResult);
        if (gcd && lcm) {
            checkPromotedPolynomial<int, int>(lcm->mod(p), {0},
                                              "lhs divides lcm");
            checkPromotedPolynomial<int, int>(lcm->mod(q), {0},
                                              "rhs divides lcm");
            checkPromotedPolynomial<int, int>(p.mod(*gcd), {0},
                                              "gcd divides lhs");
            checkPromotedPolynomial<int, int>(q.mod(*gcd), {0},
                                              "gcd divides rhs");
            checkPolynomial(*gcd * *lcm,
                            referenceMultiply(std::vector<int>{2, 3, 1},
                                              std::vector<int>{3, 4, 1}),
                            "gcd times lcm equals monic product");
        } else {
            check(false, "gcd/lcm identities require exact coefficient types");
        }
    }

    template <typename T>
    void checkRoots(const Polynomial<T> &p, std::vector<double> expected,
                    const std::string &label) {
        try {
            const auto actual = p.roots();
            check(actual.size() == expected.size(), label + ": root count");

            const bool finite =
                std::all_of(actual.begin(), actual.end(),
                            [](double r) { return std::isfinite(r); });
            check(finite, label + ": finite roots");
            check(finite && std::is_sorted(actual.begin(), actual.end()),
                  label + ": ascending root order");

            if (actual.size() != expected.size() || !finite) {
                return;
            }

            std::sort(expected.begin(), expected.end());
            for (std::size_t i = 0; i < expected.size(); ++i) {
                checkValue(actual[i], expected[i],
                           label + ": root " + std::to_string(i));
            }
        } catch (const std::exception &e) {
            check(false, label + ": unexpected exception: " + e.what());
        }
    }

    static_assert(std::is_same_v<
                  decltype(std::declval<const Polynomial<int> &>().roots()),
                  std::vector<double>>);
    static_assert(
        std::is_same_v<
            decltype(std::declval<const Polynomial<long double> &>().roots()),
            std::vector<double>>);

    void elementaryRoots() {
        checkThrows<std::domain_error>(
            [] { (void)Polynomial<int>({0}).roots(); },
            "zero polynomial infinitely many roots");
        checkRoots(Polynomial<int>({5}), {}, "nonzero constant has no roots");
        checkRoots(Polynomial<int>({-6, 3}), {2.0}, "linear positive root");
        checkRoots(Polynomial<int>({6, 3}), {-2.0}, "linear negative root");
        checkRoots(Polynomial<int>({1, 2}), {-0.5}, "linear fractional root");
        checkRoots(Polynomial<int>({0, 2}), {0.0}, "linear zero root");
        checkRoots(Polynomial<unsigned int>({1u, 2u}), {-0.5},
                   "unsigned linear coefficient with negative root");
        checkRoots(Polynomial<double>({1.5, 0.5}), {-3.0},
                   "floating linear root");
        checkRoots(Polynomial<int>({6, -5, 1}), {2.0, 3.0},
                   "quadratic two positive roots");
        checkRoots(Polynomial<int>({6, 5, 1}), {-3.0, -2.0},
                   "quadratic two negative roots");
        checkRoots(Polynomial<int>({-4, 0, 1}), {-2.0, 2.0},
                   "quadratic zero linear coefficient");
        checkRoots(Polynomial<int>({0, -3, 1}), {0.0, 3.0},
                   "quadratic zero constant");
        checkRoots(Polynomial<int>({4, -4, 1}), {2.0, 2.0},
                   "quadratic repeated positive root");
        checkRoots(Polynomial<int>({4, 4, 1}), {-2.0, -2.0},
                   "quadratic repeated negative root");
        checkRoots(Polynomial<int>({0, 0, 1}), {0.0, 0.0},
                   "quadratic repeated zero root");
        checkRoots(Polynomial<int>({1, 0, 1}), {}, "quadratic no real roots");
        checkRoots(Polynomial<int>({-6, 5, -1}), {2.0, 3.0},
                   "quadratic negative leading coefficient");
        checkRoots(Polynomial<double>({0.5, -1.5, 1.0}), {0.5, 1.0},
                   "quadratic fractional coefficients");

        checkRoots(Polynomial<double>({2e200, -3e200, 1e200}), {1.0, 2.0},
                   "quadratic coefficient scaling avoids overflow");
        checkRoots(Polynomial<double>({2e-200, -3e-200, 1e-200}), {1.0, 2.0},
                   "quadratic coefficient scaling avoids underflow");

        const double maximum = std::numeric_limits<double>::max();
        const double minimum = std::numeric_limits<double>::min();
        const double infinity = std::numeric_limits<double>::infinity();
        const double nan = std::numeric_limits<double>::quiet_NaN();

        checkThrows<std::overflow_error>(
            [&] { (void)Polynomial<double>({maximum, minimum}).roots(); },
            "linear root exceeds double range");
        checkThrows<std::underflow_error>(
            [&] { (void)Polynomial<double>({minimum, maximum}).roots(); },
            "linear nonzero root underflows double");
        checkThrows<std::domain_error>(
            [&] { (void)Polynomial<double>({infinity, 1.0}).roots(); },
            "linear nonfinite coefficient");
        checkThrows<std::domain_error>(
            [&] { (void)Polynomial<double>({1.0, nan, 1.0}).roots(); },
            "quadratic NaN coefficient");
        checkThrows<std::domain_error>(
            [&] { (void)Polynomial<double>({1.0, 1.0, infinity}).roots(); },
            "quadratic infinite coefficient");

        // A relative check on the small root catches catastrophic cancellation
        // that an absolute tolerance near zero would conceal.
        auto roots = Polynomial<double>({1.0, 1e8, 1.0}).roots();
        check(roots.size() == 2, "stable quadratic root count");
        if (roots.size() == 2) {
            std::sort(roots.begin(), roots.end());
            check(std::isfinite(roots[0]) &&
                      std::abs((roots[0] + 1e8) / 1e8) < 1e-12,
                  "stable quadratic large root");
            check(std::isfinite(roots[1]) &&
                      std::abs((roots[1] + 1e-8) / 1e-8) < 1e-12,
                  "stable quadratic small root");
        }
    }

    // Construct coefficients independently, from known factors, so the tests
    // do not rely on mathlib multiplication or power() for their expected
    // roots.
    template <typename T>
    void checkFactoredRoots(const std::vector<T> &realRoots,
                            const std::vector<std::vector<T>> &nonrealFactors,
                            T leading, const std::string &label) {
        std::vector<T> coefficients{leading};

        for (T root : realRoots) {
            coefficients =
                referenceMultiply(coefficients, std::vector<T>{-root, T{1}});
        }

        for (const auto &factor : nonrealFactors) {
            coefficients = referenceMultiply(coefficients, factor);
        }

        const Polynomial<T> polynomial(coefficients);
        checkRoots(polynomial,
                   std::vector<double>(realRoots.begin(), realRoots.end()),
                   label);
        checkPolynomial(polynomial, coefficients, label + ": input unchanged");
    }

    // For very small roots, the ordinary absolute tolerance would allow zero
    // to pass. Test relative accuracy explicitly instead.
    void checkScaledSingleRoot(const Polynomial<double> &polynomial,
                               double expected, const std::string &label) {
        try {
            const auto actual = polynomial.roots();
            check(actual.size() == 1, label + ": root count");

            if (actual.size() == 1) {
                check(std::isfinite(actual[0]) && actual[0] != 0.0 &&
                          std::abs((actual[0] - expected) / expected) <= 1e-12,
                      label + ": nonzero relative root accuracy");
            }
        } catch (const std::exception &e) {
            check(false, label + ": unexpected exception: " + e.what());
        }
    }

    void higherDegreeRoots() {
        // Cubics and quartics with analytically known roots.
        checkRoots(Polynomial<int>({-6, 11, -6, 1}), {1.0, 2.0, 3.0},
                   "cubic three positive roots");
        checkRoots(Polynomial<int>({6, 11, 6, 1}), {-3.0, -2.0, -1.0},
                   "cubic three negative roots");
        checkRoots(Polynomial<int>({0, -3, 0, 1}),
                   {-std::sqrt(3.0), 0.0, std::sqrt(3.0)},
                   "cubic three roots including exact zero");
        checkRoots(Polynomial<int>({-2, 0, 0, 1}), {std::cbrt(2.0)},
                   "cubic one irrational real root");
        checkRoots(Polynomial<int>({2, 0, 0, 1}), {-std::cbrt(2.0)},
                   "negative irrational cubic root");
        checkRoots(Polynomial<int>({1, 1, 1, 1}), {-1.0},
                   "cubic one real and two nonreal roots");
        checkRoots(Polynomial<int>({4, 0, -5, 0, 1}), {-2.0, -1.0, 1.0, 2.0},
                   "quartic four distinct roots");
        checkRoots(Polynomial<int>({1, 0, 0, 0, 1}), {},
                   "quartic with no real roots");
        checkRoots(Polynomial<int>({-4, 0, 3, 0, 1}), {-1.0, 1.0},
                   "quartic two real and two nonreal roots");
        checkRoots(Polynomial<int>({0, 0, 0, 1}), {0.0, 0.0, 0.0},
                   "cubic triple zero root");
        checkRoots(Polynomial<int>({0, 0, -4, 0, 1}), {-2.0, 0.0, 0.0, 2.0},
                   "quartic two zero roots and two nonzero roots");
        checkRoots(Polynomial<int>({2, -3, 0, 1}), {-2.0, 1.0, 1.0},
                   "cubic even multiplicity root");
        checkRoots(Polynomial<int>({-2, -3, 0, 1}), {-1.0, -1.0, 2.0},
                   "cubic negative repeated root");
        checkRoots(Polynomial<int>({-27, 27, -9, 1}), {3.0, 3.0, 3.0},
                   "cubic triple nonzero root");
        checkRoots(Polynomial<int>({1, -4, 6, -4, 1}), {1.0, 1.0, 1.0, 1.0},
                   "quartic fourfold root");

        // Known independent factorizations, including mixed multiplicities.
        checkFactoredRoots<int>(
            {-3, -1, 2}, {{1, 0, 1}}, -2,
            "negative leading coefficient and nonreal factors");
        checkFactoredRoots<int>({-2, -2, -2, 1, 1, 4}, {}, 1,
                                "degree six mixed multiplicities");
        checkFactoredRoots<int>({-1, -1, 2, 2}, {{1, 0, 1}}, 1,
                                "degree six repeated real and nonreal factors");
        checkFactoredRoots<int>({}, {{1, 0, 1}, {1, 0, 1}, {4, 0, 1}}, 1,
                                "degree six only nonreal roots");
        checkFactoredRoots<int>({0, 0, 0, 0, 0, 0}, {{1, 0, 1}}, 1,
                                "degree eight six exact zero roots");
        checkFactoredRoots<int>({-5, -4, -3, -2, -1, 1, 2, 3, 4, 5}, {}, 1,
                                "degree ten ten distinct real roots");
        checkFactoredRoots<int>({2, 2, 2, 2, 2, 2, 2, 2}, {}, 1,
                                "degree eight eightfold root");
        checkFactoredRoots<double>(
            {-1.5, -0.5, 0.5, 2.25}, {}, 0.5,
            "degree four fractional coefficients and roots");
        checkFactoredRoots<float>({-1.5f, 0.5f, 2.0f}, {{1.0f, 0.0f, 1.0f}},
                                  1.0f, "float higher degree roots");
        checkFactoredRoots<long double>(
            {-2.0L, 0.5L, 0.5L, 2.0L}, {{1.0L, 0.0L, 1.0L}}, 1.0L,
            "long double repeated fractional roots");

        // Integral coefficients need not imply integral roots.
        checkRoots(Polynomial<int>({-3, 5, -3, 1}), {1.0},
                   "cubic one real root and irreducible quadratic");
        checkRoots(Polynomial<unsigned int>({6u, 11u, 6u, 1u}),
                   {-3.0, -2.0, -1.0}, "unsigned higher degree polynomial");

        // Powers of two scale coefficients without introducing rounding error.
        for (int exponent : {-900, 900}) {
            const double scale = std::ldexp(1.0, exponent);
            checkFactoredRoots<double>({1.0, 2.0, 3.0}, {}, scale,
                                       "higher degree coefficient scale " +
                                           std::to_string(exponent));
        }

        const long double largeScale = std::ldexp(
            1.0L, std::numeric_limits<long double>::max_exponent - 5);
        checkFactoredRoots<long double>(
            {1.0L, 2.0L, 3.0L}, {}, largeScale,
            "long double extreme coefficient scaling");

        // Exercise very wide search intervals and roots far below unit scale.
        checkScaledSingleRoot(
            Polynomial<double>({-1e300, 0.0, 0.0, 0.0, 0.0, 1.0}), 1e60,
            "degree five wide positive search interval");
        checkScaledSingleRoot(
            Polynomial<double>({-1e-300, 0.0, 0.0, 0.0, 0.0, 1.0}), 1e-60,
            "degree five tiny positive root");
        checkScaledSingleRoot(
            Polynomial<double>({1e-300, 0.0, 0.0, 0.0, 0.0, 1.0}), -1e-60,
            "degree five tiny negative root");

        const double maximum = std::numeric_limits<double>::max();
        const double minimum = std::numeric_limits<double>::min();
        checkThrows<std::overflow_error>(
            [&] {
                (void)Polynomial<double>({maximum, 0.0, 0.0, minimum}).roots();
            },
            "higher degree root bound exceeds double range");
        checkThrows<std::domain_error>(
            [] {
                (void)Polynomial<double>(
                    {1.0, std::numeric_limits<double>::quiet_NaN(), 0.0, 1.0})
                    .roots();
            },
            "higher degree NaN coefficient");
        checkThrows<std::domain_error>(
            [] {
                (void)Polynomial<double>(
                    {1.0, 0.0, 0.0, std::numeric_limits<double>::infinity()})
                    .roots();
            },
            "higher degree infinite coefficient");

        // Randomized, independently factored polynomials with well-separated
        // roots. Deterministic seed, small exact integer coefficients.
        std::mt19937 rng(0x524F4F54u);
        std::vector<int> candidates{-5, -4, -3, -2, -1, 0, 1, 2, 3, 4, 5};

        for (std::size_t count = 3; count <= 8; ++count) {
            for (int trial = 0; trial < 8; ++trial) {
                std::shuffle(candidates.begin(), candidates.end(), rng);
                const std::vector<int> roots(candidates.begin(),
                                             candidates.begin() + count);

                std::vector<std::vector<int>> nonreal;
                if (trial % 3 == 0) {
                    nonreal.push_back({1, 0, 1});
                }

                checkFactoredRoots<int>(
                    roots, nonreal, trial % 2 == 0 ? 1 : -2,
                    "random factored roots n=" + std::to_string(count) +
                        " trial=" + std::to_string(trial));
            }
        }
    }

    // Deliberately separate numerical-stability stress from the ordinary suite.
    // Karatsuba's subtraction can lose small cross terms with large dynamic
    // range.
    void floatingPointStress() {
        const std::vector<double> a{1e16, 1.0};
        const Polynomial<double> p(a);
        checkPolynomial(p * p, referenceMultiply(a, a),
                        "floating-point cancellation stress");
        checkDivision<double>({1.0}, {49.0}, {1.0 / 49.0}, {0.0},
                              "non-dyadic division rounding stress");
    }

    void sequences() {
        using algebra::arithmeticTerm;
        using algebra::geometricTerm;

        // Return-type verification
        static_assert(std::is_same_v<decltype(arithmeticTerm(1, 2, 3)), int>);

        static_assert(std::is_same_v<decltype(geometricTerm(1, 2, 3)), int>);

        static_assert(
            std::is_same_v<decltype(arithmeticTerm(1, 2u, 3)),
                           mathlib::common_numeric_type_t<int, unsigned int>>);

        static_assert(
            std::is_same_v<decltype(geometricTerm(1, 0.5, 3)), double>);

        // Arithmetic progression
        check(arithmeticTerm(3, 4, 1) == 3, "AP: first term");
        check(arithmeticTerm(3, 4, 5) == 19, "AP: increasing");
        check(arithmeticTerm(10, -3, 5) == -2, "AP: decreasing");
        check(arithmeticTerm(0, 0, 50) == 0, "AP: zero progression");
        check(arithmeticTerm(-10, 3u, 2) == -7, "AP: mixed signedness");
        check(arithmeticTerm(2u, -3, 2) == -1, "AP: negative difference");

        checkValue(arithmeticTerm(1.5, 0.25, 5), 2.5,
                   "AP: fractional difference");

        // Geometric progression
        check(geometricTerm(7, 0, 1) == 7, "GP: first term");
        check(geometricTerm(3, 2, 5) == 48, "GP: positive ratio");
        check(geometricTerm(5, -1, 4) == -5, "GP: alternating sign");
        check(geometricTerm(5, -1, 5) == 5, "GP: even exponent");
        check(geometricTerm(7, 0, 2) == 0, "GP: zero ratio");

        check(geometricTerm(5, 1, std::numeric_limits<int>::max()) == 5,
              "GP: large index");

        check(geometricTerm(0, std::numeric_limits<int>::max(), 10) == 0,
              "GP: zero first term");

        check(geometricTerm(-2, 3u, 4) == -54, "GP: mixed signedness");

        check(geometricTerm(1LL, 9007199254740993LL, 2) == 9007199254740993LL,
              "GP: preserve large integer precision");

        checkValue(geometricTerm(3.0f, 2, 4), 24.0f, "GP: float promotion");

        checkValue(geometricTerm(8.0, 0.5, 4), 1.0, "GP: fractional ratio");

        // Invalid indices
        for (int n : {0, -1, std::numeric_limits<int>::min()}) {
            checkThrows<std::invalid_argument>(
                [&] { (void)arithmeticTerm(1, 2, n); }, "AP: invalid index");

            checkThrows<std::invalid_argument>(
                [&] { (void)geometricTerm(1, 2, n); }, "GP: invalid index");
        }

        // Independent recurrence-based verification
        for (int a = -3; a <= 3; ++a) {
            for (int k = -3; k <= 3; ++k) {
                int expectedAP = a;
                int expectedGP = a;

                for (int n = 1; n <= 8; ++n) {
                    check(arithmeticTerm(a, k, n) == expectedAP,
                          "AP: recurrence verification");

                    check(geometricTerm(a, k, n) == expectedGP,
                          "GP: recurrence verification");

                    expectedAP += k;
                    expectedGP *= k;
                }
            }
        }
    }

    void series() {
        using algebra::arithmeticSum;
        using algebra::arithmeticSumFromTerms;
        using algebra::geometricSum;
        using algebra::infiniteGeometricSum;

        static_assert(std::is_same_v<decltype(arithmeticSum(1, 2, 3)), int>);

        static_assert(std::is_same_v<decltype(arithmeticSumFromTerms(1, 2, 3)),
                                     std::variant<int, double>>);

        static_assert(std::is_same_v<decltype(geometricSum(1, 2, 3)), int>);

        static_assert(
            std::is_same_v<decltype(infiniteGeometricSum(1, 0.5)), double>);

        auto checkExact = [](auto result, auto expected,
                             const std::string &label) {
            using T = decltype(expected);

            check(std::holds_alternative<T>(result) &&
                      std::get<T>(result) == expected,
                  label);
        };

        auto checkPromoted = [](auto result, double expected,
                                const std::string &label) {
            check(std::holds_alternative<double>(result) &&
                      equal(std::get<double>(result), expected),
                  label);
        };

        // Arithmetic sums
        check(arithmeticSum(3, 4, 0) == 0, "AP sum: empty");
        check(arithmeticSum(3, 4, 1) == 3, "AP sum: single term");
        check(arithmeticSum(3, 4, 5) == 55, "AP sum: increasing");
        check(arithmeticSum(10, -3, 5) == 20, "AP sum: decreasing");
        check(arithmeticSum(-10, 3u, 3) == -21, "AP sum: mixed signedness");
        check(arithmeticSum(2u, -3, 3) == -3, "AP sum: negative difference");

        checkValue(arithmeticSum(1.5, 0.5, 4), 9.0,
                   "AP sum: floating-point operands");

        // Endpoint-based sums
        checkExact(arithmeticSumFromTerms(1, 5, 0), 0, "AP endpoints: empty");

        checkExact(arithmeticSumFromTerms(8, 8, 1), 8,
                   "AP endpoints: single term");

        checkExact(arithmeticSumFromTerms(1, 4, 4), 10,
                   "AP endpoints: even term count");

        checkExact(arithmeticSumFromTerms(1, 5, 3), 9,
                   "AP endpoints: integral result");

        checkPromoted(arithmeticSumFromTerms(1, 2, 3), 4.5,
                      "AP endpoints: fractional result");

        checkPromoted(arithmeticSumFromTerms(-2, -1, 3), -4.5,
                      "AP endpoints: negative fractional result");

        const long long maximum = std::numeric_limits<long long>::max();

        checkPromoted(arithmeticSumFromTerms(maximum, -maximum + 1, 3), 1.5,
                      "AP endpoints: large opposite-signed terms");

        checkValue(arithmeticSumFromTerms(1.5, 4.5, 3), 9.0,
                   "AP endpoints: floating-point result");

        // Finite geometric sums
        check(geometricSum(3, 2, 0) == 0, "GP sum: empty");
        check(geometricSum(7, 0, 1) == 7, "GP sum: single term");
        check(geometricSum(7, 0, 8) == 7, "GP sum: zero ratio");
        check(geometricSum(3, 1, 5) == 15, "GP sum: unit ratio");
        check(geometricSum(5, -1, 3) == 5, "GP sum: odd alternating");
        check(geometricSum(5, -1, 4) == 0, "GP sum: even alternating");
        check(geometricSum(3, 2, 5) == 93, "GP sum: positive ratio");
        check(geometricSum(2, -2, 4) == -10, "GP sum: negative ratio");
        check(geometricSum(-2, 3u, 4) == -80, "GP sum: mixed signedness");

        check(geometricSum(0, std::numeric_limits<int>::max(), 10) == 0,
              "GP sum: zero initial term");

        check(geometricSum(1, 1, std::numeric_limits<int>::max()) ==
                  std::numeric_limits<int>::max(),
              "GP sum: large term count");

        check(geometricSum(1LL, 9007199254740993LL, 2) == 9007199254740994LL,
              "GP sum: large integer precision");

        checkValue(geometricSum(8.0, 0.5, 4), 15.0, "GP sum: fractional ratio");

        // Numerical accuracy near r = 1
        double ratio = 1.0 + 1e-10;
        long double reference = 0.0L;
        long double term = 1.0L;

        for (int i = 0; i < 1000; ++i) {
            reference += term;
            term *= static_cast<long double>(ratio);
        }

        check(std::abs(geometricSum(1.0, ratio, 1000) - reference) <=
                  1e-10L * std::abs(reference),
              "GP sum: ratio near unity");

        // Infinite geometric sums
        check(infiniteGeometricSum(5, 0) == 5,
              "Infinite GP: integral zero ratio");

        checkValue(infiniteGeometricSum(4.0, 0.5), 8.0,
                   "Infinite GP: positive ratio");

        checkValue(infiniteGeometricSum(3.0, -0.5), 2.0,
                   "Infinite GP: negative ratio");

        checkValue(infiniteGeometricSum(5.0, 0.0), 5.0,
                   "Infinite GP: floating zero ratio");

        checkValue(infiniteGeometricSum(0.0, 0.5), 0.0,
                   "Infinite GP: zero initial term");

        // Negative term counts
        for (int n : {-1, std::numeric_limits<int>::min()}) {
            checkThrows<std::invalid_argument>(
                [&] { (void)arithmeticSum(1, 2, n); },
                "AP sum: negative count");

            checkThrows<std::invalid_argument>(
                [&] { (void)arithmeticSumFromTerms(1, 2, n); },
                "AP endpoints: negative count");

            checkThrows<std::invalid_argument>(
                [&] { (void)geometricSum(1, 2, n); }, "GP sum: negative count");
        }

        checkThrows<std::invalid_argument>(
            [] { (void)arithmeticSumFromTerms(1, 2, 1); },
            "AP endpoints: inconsistent single term");

        // Divergent and non-finite ratios
        for (double r :
             {-2.0, -1.0, 1.0, 2.0, std::numeric_limits<double>::infinity(),
              std::numeric_limits<double>::quiet_NaN()}) {
            checkThrows<std::domain_error>(
                [&] { (void)infiniteGeometricSum(1.0, r); },
                "Infinite GP: invalid ratio");
        }

        checkThrows<std::domain_error>([] { (void)infiniteGeometricSum(1, 2); },
                                       "Infinite GP: invalid integral ratio");

        // Independent recurrence-based verification
        for (int a = -3; a <= 3; ++a) {
            for (int k = -3; k <= 3; ++k) {
                int apTerm = a;
                int gpTerm = a;
                int apSum = 0;
                int gpSum = 0;

                for (int n = 0; n <= 8; ++n) {
                    check(arithmeticSum(a, k, n) == apSum,
                          "AP sum: direct summation");

                    check(geometricSum(a, k, n) == gpSum,
                          "GP sum: direct summation");

                    if (n > 0) {
                        checkExact(arithmeticSumFromTerms(a, apTerm - k, n),
                                   apSum, "AP endpoints: direct summation");
                    }

                    apSum += apTerm;
                    gpSum += gpTerm;
                    apTerm += k;
                    gpTerm *= k;
                }
            }
        }
    }

} // namespace

int main(int argc, char **argv) {
    if (argc > 2 || (argc == 2 && std::string(argv[1]) != "--stress-fp")) {
        std::cerr << "Usage: " << argv[0] << " [--stress-fp]\n";
        return 2;
    }

    constructorsAndQueries();
    additionAndSubtraction();
    evaluation();
    knownMultiplications();
    randomizedIntegerTests();
    otherCoefficientTypes();
    knownDivisions();
    divisionExceptions();
    randomizedDivisions<int>(false);
    randomizedDivisions<double>(true);
    promotedDivisions();
    coefficientOperations();
    differentiationAndIntegration();
    compoundAssignments();
    powersAndComposition();
    casts();
    monicGcdLcm();
    elementaryRoots();
    higherDegreeRoots();
    sequences();
    series();

    if (argc == 2) {
        floatingPointStress();
    }

    std::cout << "Algebra: " << checks << " checks, " << failures
              << " failures.\n";
    if (failures > 30) {
        std::cerr << failures - 30 << " additional failures not printed.\n";
    }
    return failures == 0 ? 0 : 1;
}
