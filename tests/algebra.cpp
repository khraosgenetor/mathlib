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
#include <vector>

#include "mathlib/algebra/polynomials/polynomials.hpp"

namespace {

using algebra::Polynomial;

std::size_t checks = 0;
std::size_t failures = 0;

void check(bool condition, const std::string& label) {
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
void checkValue(T actual, T expected, const std::string& label) {
    const bool ok = equal(actual, expected);
    check(ok, label);
    if (!ok && failures <= 30) {
        std::cerr << "      expected " << expected
                  << ", got " << actual << '\n';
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
void checkPolynomial(const Polynomial<T>& p, std::vector<T> expected,
                     const std::string& label) {
    expected = normalized(expected);
    const bool zero = expected.size() == 1 && expected[0] == T{0};

    check(p.isZero() == zero, label + ": isZero()");
    const auto degree = p.degree();
    check(degree == (zero ? std::nullopt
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
std::vector<T> referenceAdd(const std::vector<T>& a,
                            const std::vector<T>& b, bool subtract = false) {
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

// Independent schoolbook convolution: never calls the implementation under test.
template <typename T>
std::vector<T> referenceMultiply(const std::vector<T>& a,
                                 const std::vector<T>& b) {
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
T referenceEvaluate(const std::vector<T>& a, T x) {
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
    checkValue(p.getCoefficient(std::numeric_limits<std::size_t>::max()),
               0, "maximum index");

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
    checkValue(Polynomial<double>({1.25, -0.5, 2.0}).evaluate(0.5),
               1.5, "fractional evaluation");
    checkValue(Polynomial<double>({0.5, 2.0}).evaluate(0.25),
               1.0, "linear floating evaluation");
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
    checkPolynomial(p.multiply(Polynomial<int>({-2})),
                    {-4, 6, 0, -8}, "constant rhs");
    checkPolynomial(Polynomial<int>({-2}).multiply(p),
                    {-4, 6, 0, -8}, "constant lhs");
    checkPolynomial(p * zero, {0}, "zero rhs");
    checkPolynomial(zero * p, {0}, "zero lhs");
    checkPolynomial(zero * zero, {0}, "zero times zero");
    checkPolynomial(p * Polynomial<int>({1}), {2, -3, 0, 4},
                    "multiplicative identity");
    checkPolynomial(Polynomial<int>({-3}) * Polynomial<int>({-2}), {6},
                    "constant product");
    checkPolynomial(p * p, referenceMultiply<int>({2, -3, 0, 4},
                                                  {2, -3, 0, 4}),
                    "self multiplication");
    checkPolynomial(p, {2, -3, 0, 4}, "multiplication preserves input");
}

void randomizedIntegerTests() {
    std::mt19937 rng(0x4D415448u);
    std::uniform_int_distribution<int> coefficient(-5, 5);
    const std::vector<std::size_t> sizes{
        0, 1, 2, 3, 4, 5, 7, 8, 9, 15, 16, 17,
        31, 32, 33, 63, 64, 65, 127, 128, 129
    };

    // Cross every selected size with every other size. Includes odd, even,
    // power-of-two, highly unbalanced and empty inputs.
    for (const auto n : sizes) {
        for (const auto m : sizes) {
            for (int trial = 0; trial < 3; ++trial) {
                std::vector<int> a(n), b(m);
                for (auto& x : a) { x = coefficient(rng); }
                for (auto& x : b) { x = coefficient(rng); }

                // Deliberately exercise normalization and zero halves.
                if (trial == 1 && !a.empty()) { a.back() = 0; }
                if (trial == 2 && b.size() > 2) {
                    std::fill(b.begin(), b.begin() + b.size() / 2, 0);
                }

                const Polynomial<int> p(a), q(b);
                const std::string tag = "int n=" + std::to_string(n) +
                    " m=" + std::to_string(m) + " trial=" + std::to_string(trial);
                const auto expectedProduct = referenceMultiply(a, b);

                checkPolynomial(p.multiply(q), expectedProduct, tag + " multiply");
                checkPolynomial(p * q, expectedProduct, tag + " operator*");
                checkPolynomial(p + q, referenceAdd(a, b), tag + " operator+");
                checkPolynomial(p - q, referenceAdd(a, b, true), tag + " operator-");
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
            for (auto& x : a) { x = coefficient(rng) / 8.0; }
            for (auto& x : b) { x = coefficient(rng) / 8.0; }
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
void checkThrows(Function function, const std::string& label) {
    try {
        function();
        check(false, label + ": expected exception");
    } catch (const Exception&) {
        check(true, label);
    } catch (const std::exception& e) {
        check(false, label + ": wrong exception: " + e.what());
    } catch (...) {
        check(false, label + ": unexpected non-standard exception");
    }
}

template <typename T>
void checkDivision(const std::vector<T>& dividend,
                   const std::vector<T>& divisor,
                   const std::vector<T>& expectedQuotient,
                   const std::vector<T>& expectedRemainder,
                   const std::string& label) {
    const Polynomial<T> p(dividend), d(divisor);
    try {
        const auto [q, r] = p.divmod(d);

        checkPolynomial(q, expectedQuotient, label + " quotient");
        checkPolynomial(r, expectedRemainder, label + " remainder");
        checkPolynomial(p.divide(d), expectedQuotient, label + " divide()");
        checkPolynomial(p.mod(d), expectedRemainder, label + " mod()");
        checkPolynomial(p / d, expectedQuotient, label + " operator/");
        checkPolynomial(p % d, expectedRemainder, label + " operator%");

        const auto rd = r.degree();
        const auto dd = d.degree();
        check(r.isZero() || (rd && dd && *rd < *dd),
              label + " remainder degree bound");
        checkPolynomial(d * q + r, dividend, label + " P = DQ + R");

        checkPolynomial(p, dividend, label + " dividend unchanged");
        checkPolynomial(d, divisor, label + " divisor unchanged");
    } catch (const std::exception& e) {
        check(false, label + ": unexpected exception: " + e.what());
    }
}

void knownDivisions() {
    checkDivision<int>({2, 3, 1}, {1, 1}, {2, 1}, {0},
                       "exact division");
    checkDivision<int>({7, 7, 2}, {1, 2}, {3, 1}, {4},
                       "nonzero remainder");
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
    checkDivision<int>({0, 0, 0}, {1, 2}, {0}, {0}, "normalized zero dividend");
    checkDivision<int>({}, {1, 2}, {0}, {0}, "empty dividend");
    checkDivision<int>({2, 3, 1, 0, 0}, {1, 1, 0}, {2, 1}, {0},
                       "trailing zeros in both operands");
    checkDivision<int>({0, 0, 0, 5}, {0, 1}, {0, 0, 5}, {0},
                       "monomial divisor with zero constant term");
    checkDivision<int>({1, 2, 1, 1}, {1, 1}, {2, 0, 1}, {-1},
                       "degree drops after interior cancellation");
    checkDivision<int>({1, 2, 1}, {1, 2, 1}, {1}, {0}, "self division");
    checkDivision<long long>({100000000000LL, 200000000000LL},
                             {100000LL}, {1000000LL, 2000000LL}, {0LL},
                             "long long division");
    checkDivision<unsigned int>({2u, 5u, 2u}, {1u, 2u},
                                {2u, 1u}, {0u}, "unsigned exact division");
    checkDivision<float>({1.25f, 3.0f, 1.0f}, {1.0f, 2.0f},
                         {1.25f, 0.5f}, {0.0f}, "float dyadic division");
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
    checkThrows<std::invalid_argument>([&] {
        (void)p.divmod(Polynomial<int>(std::vector<int>{}));
    }, "empty divisor");

    // Current contract: fractional integer quotient coefficients are
    // rejected rather than silently truncated or looped over indefinitely.
    const Polynomial<int> threeX({0, 3});
    const Polynomial<int> twoX({0, 2});
    checkThrows<std::domain_error>([&] { (void)threeX.divmod(twoX); },
                                  "non-exact integer divmod");
    checkThrows<std::domain_error>([&] { (void)threeX.divide(twoX); },
                                  "non-exact integer divide");
    checkThrows<std::domain_error>([&] { (void)threeX.mod(twoX); },
                                  "non-exact integer mod");
    checkThrows<std::domain_error>([&] { (void)(threeX / twoX); },
                                  "non-exact integer operator/");
    checkThrows<std::domain_error>([&] { (void)(threeX % twoX); },
                                  "non-exact integer operator%");
    checkThrows<std::domain_error>([] {
        (void)Polynomial<int>({1}).divmod(Polynomial<int>({2}));
    }, "integer quotient factor truncates to zero");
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
                for (auto& c : q) { c = randomCoefficient(); }
                for (auto& c : d) { c = randomCoefficient(); }
                for (auto& c : r) { c = randomCoefficient(); }

                // Nonzero leading divisor coefficients, including negative
                // and non-monic cases. Powers of two preserve dyadic exactness.
                d.back() = trial % 2 == 0 ? T{2} : T{-4};
                if (trial == 1) { q.back() = T{0}; }
                if (trial == 2) { std::fill(r.begin(), r.end(), T{0}); }
                if (trial == 3) { q.front() = T{0}; }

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

// Deliberately separate numerical-stability stress from the ordinary suite.
// Karatsuba's subtraction can lose small cross terms with large dynamic range.
void floatingPointStress() {
    const std::vector<double> a{1e16, 1.0};
    const Polynomial<double> p(a);
    checkPolynomial(p * p, referenceMultiply(a, a),
                    "floating-point cancellation stress");
    checkDivision<double>({1.0}, {49.0}, {1.0 / 49.0}, {0.0},
                          "non-dyadic division rounding stress");
}

} // namespace

int main(int argc, char** argv) {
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

    if (argc == 2) {
        floatingPointStress();
    }

    std::cout << "Algebra: " << checks << " checks, "
              << failures << " failures.\n";
    if (failures > 30) {
        std::cerr << failures - 30 << " additional failures not printed.\n";
    }
    return failures == 0 ? 0 : 1;
}
