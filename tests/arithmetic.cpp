#include "mathlib/mathlib.hpp"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <variant>
#include <algorithm>
#include <numeric>

int passed = 0;
int failed = 0;

void check(bool condition, const char *name) {
    if (condition) {
        std::cout << "[PASS] " << name << '\n';
        passed++;
    } else {
        std::cout << "[FAIL] " << name << '\n';
        failed++;
    }
}

bool approx(long double a, long double b, long double tolerance = 1e-12L) {
    return std::fabs(a - b) <= tolerance * (1 + std::fabs(b));
}

// Unlike approx(), this does not use a unit-sized absolute tolerance.
// A premature zero must fail when the reference result is nonzero.
bool approx_relative(long double a, long double b,
                     long double tolerance = 1e-12L) {
    if (a == b) {
        return true;
    }
    if (!std::isfinite(a) || !std::isfinite(b) || b == 0) {
        return false;
    }
    return std::fabs((a - b) / b) <= tolerance;
}

template <typename Exception, typename Func>
void check_exception(Func f, const char *name) {
    try {
        f();
        check(false, name);
    } catch (const Exception &) {
        check(true, name);
    } catch (...) {
        check(false, name);
    }
}

int main() {
    std::cout << "\n--- basic ---\n";

    // add
    check(arithmetic::add(2, 3) == 5, "add: integers");
    check(arithmetic::add(-2, 3) == 1, "add: negative");
    check(approx(arithmetic::add(2, 3.5), 5.5), "add: mixed");

    // subtract
    check(arithmetic::subtract(5, 3) == 2, "subtract: positive");
    check(arithmetic::subtract(3, 5) == -2, "subtract: negative");

    // diff
    check(arithmetic::diff(5, 3) == 2, "diff: descending");
    check(arithmetic::diff(3, 5) == 2, "diff: ascending");
    check(arithmetic::diff(5, 5) == 0, "diff: equal");

    // mul
    check(arithmetic::mul(3, 4) == 12, "mul: integers");
    check(arithmetic::mul(-3, 4) == -12, "mul: negative");
    check(arithmetic::mul(3, 0) == 0, "mul: zero");
    check(approx(arithmetic::mul(2, 2.5), 5), "mul: mixed");

    // div
    auto d1 = arithmetic::div(10, 2);
    check(std::holds_alternative<int>(d1) && std::get<int>(d1) == 5,
          "div: exact integer");

    auto d2 = arithmetic::div(5, 2);
    check(std::holds_alternative<double>(d2) &&
              approx(std::get<double>(d2), 2.5),
          "div: fractional");

    check(approx(arithmetic::div(5.0, 2), 2.5), "div: floating");
    check(approx(arithmetic::div(-5.0, 2), -2.5), "div: negative");

    check_exception<std::invalid_argument>([] { arithmetic::div(1, 0); },
                                           "div: zero divisor");

    // mod
    check(arithmetic::mod(7, 3) == 1, "mod: integers");
    check(arithmetic::mod(-7, 3) == -1, "mod: negative");
    check(arithmetic::mod(6, 3) == 0, "mod: exact");
    check(approx(arithmetic::mod(7.5, 2), 1.5), "mod: floating");

    check_exception<std::invalid_argument>([] { arithmetic::mod(1, 0); },
                                           "mod: zero divisor");

    // reciprocal
    auto r1 = arithmetic::reciprocal(2);
    check(std::holds_alternative<double>(r1) &&
              approx(std::get<double>(r1), 0.5),
          "reciprocal: integer");

    check(approx(arithmetic::reciprocal(4.0), 0.25), "reciprocal: floating");

    check_exception<std::invalid_argument>([] { arithmetic::reciprocal(0); },
                                           "reciprocal: zero");

    // abs
    check(arithmetic::abs(-5) == 5, "abs: negative");
    check(arithmetic::abs(5) == 5, "abs: positive");
    check(arithmetic::abs(0) == 0, "abs: zero");
    check(approx(arithmetic::abs(-2.5), 2.5), "abs: floating");

    // sgn
    check(arithmetic::sgn(-5) == -1, "sgn: negative");
    check(arithmetic::sgn(5) == 1, "sgn: positive");
    check(arithmetic::sgn(0) == 0, "sgn: zero");

    // negate
    check(arithmetic::negate(5) == -5, "negate: positive");
    check(arithmetic::negate(-5) == 5, "negate: negative");
    check(arithmetic::negate(0) == 0, "negate: zero");

    // sigma
    auto f = [](int i) { return i; };

    check(arithmetic::sigma(1, 5, f) == 15, "sigma: normal");
    check(arithmetic::sigma(-5, 5, f) == 0, "sigma: negative limits");
    check(arithmetic::sigma(5, 1, f) == 0, "sigma: empty");
    check(arithmetic::sigma(3, 3, f) == 3, "sigma: single term");

    double x = 2.5;
    auto g = [x](int i) { return x * i; };

    check(approx(arithmetic::sigma(1, 4, g), 25), "sigma: capturing lambda");

    check(std::is_same_v<decltype(arithmetic::sigma(1, 5, f)), int>,
          "sigma: integer return type");

    check(std::is_same_v<decltype(arithmetic::sigma(1, 5, g)), double>,
          "sigma: floating return type");

    // pi: numerical accuracy
    check(arithmetic::pi(1, 5, [](int i) { return i; }) == 120,
          "pi: product of integers");

    check(arithmetic::pi(1, 3, [](int i) { return i * i; }) == 36,
          "pi: product of squares");

    check(arithmetic::pi(-3, -1, [](int i) { return i; }) == -6,
          "pi: negative indices");

    check(arithmetic::pi(-2, 2, [](int i) { return i; }) == 0,
          "pi: interval containing zero");

    check(arithmetic::pi(1, 5, [](int) { return 2; }) == 32,
          "pi: constant function");

    check(arithmetic::pi(1, 5, [](int) { return 0; }) == 0,
          "pi: zero function");

    // pi: special cases
    check(arithmetic::pi(5, 1, [](int i) { return i; }) == 1,
          "pi: empty product");

    check(arithmetic::pi(3, 3, [](int i) { return i; }) == 3,
          "pi: single element");

    check(arithmetic::pi(0, 0, [](int i) { return i; }) == 0,
          "pi: single zero element");

    check(arithmetic::pi(-3, -3, [](int i) { return i; }) == -3,
          "pi: single negative element");

    // pi: floating-point accuracy
    check(approx(arithmetic::pi(1, 3, [](int i) { return 0.5 * i; }), 0.75),
          "pi: double accuracy");

    check(approx(arithmetic::pi(1, 3, [](int i) { return 0.5f * i; }), 0.75L,
                 1e-5L),
          "pi: float accuracy");

    check(approx(arithmetic::pi(1, 3, [](int i) { return 0.5L * i; }), 0.75L),
          "pi: long double accuracy");

    // pi: callable support
    check(arithmetic::pi(1, 3, [k = 2](int i) { return k * i; }) == 48,
          "pi: capturing lambda");

    check(arithmetic::pi(
              1, 3, +[](int i) { return i; }) == 6,
          "pi: function pointer");

    // pi: template return types
    auto pi_int = [](int i) -> int { return i; };
    auto pi_ll = [](int i) -> long long { return i; };
    auto pi_float = [](int i) -> float { return i; };
    auto pi_double = [](int i) -> double { return i; };
    auto pi_ld = [](int i) -> long double { return i; };

    check(std::is_same_v<decltype(arithmetic::pi(1, 3, pi_int)), int>,
          "pi: int return type");

    check(std::is_same_v<decltype(arithmetic::pi(1, 3, pi_ll)), long long>,
          "pi: long long return type");

    check(std::is_same_v<decltype(arithmetic::pi(1, 3, pi_float)), float>,
          "pi: float return type");

    check(std::is_same_v<decltype(arithmetic::pi(1, 3, pi_double)), double>,
          "pi: double return type");

    check(std::is_same_v<decltype(arithmetic::pi(1, 3, pi_ld)), long double>,
          "pi: long double return type");

    // pi: exception propagation
    check_exception<std::runtime_error>(
        [] {
            arithmetic::pi(1, 5, [](int i) {
                if (i == 3) {
                    throw std::runtime_error("Callable failure");
                }
                return i;
            });
        },
        "pi: callable exception propagation");

    // pi: evaluation count
    int pi_calls = 0;

    arithmetic::pi(1, 5, [&pi_calls](int i) {
        ++pi_calls;
        return i;
    });

    check(pi_calls == 5, "pi: callable evaluation count");

    pi_calls = 0;

    arithmetic::pi(5, 1, [&pi_calls](int i) {
        ++pi_calls;
        return i;
    });

    check(pi_calls == 0, "pi: empty product evaluation count");

    // pi: mathematical identities
    check(arithmetic::pi(1, 5, [](int i) -> unsigned long long { return i; }) ==
              arithmetic::factorial(5),
          "pi: factorial consistency");

    check(approx(arithmetic::pi(1, 5, [](int) { return 2.0; }),
                 arithmetic::power(2, 5)),
          "pi: power consistency");

    check(arithmetic::pi(1, 5, [](int i) { return i; }) ==
              arithmetic::pi(1, 3, [](int i) { return i; }) *
                  arithmetic::pi(4, 5, [](int i) { return i; }),
          "pi: interval decomposition");

    std::cout << "\n--- integer ---\n";

    // factorial
    check(arithmetic::factorial(0) == 1, "factorial: zero");
    check(arithmetic::factorial(1) == 1, "factorial: one");
    check(arithmetic::factorial(5) == 120, "factorial: five");

    check(arithmetic::factorial(20) == 2432902008176640000ULL,
          "factorial: twenty");

    check_exception<std::invalid_argument>([] { arithmetic::factorial(-1); },
                                           "factorial: negative");

    check_exception<std::overflow_error>([] { arithmetic::factorial(21); },
                                         "factorial: overflow");

    // factorial_d
    check(arithmetic::factorial_d(0) == 1, "factorial_d: zero");
    check(arithmetic::factorial_d(5) == 120, "factorial_d: five");

    check(approx(arithmetic::factorial_d(21), 51090942171709440000.0L),
          "factorial_d: twenty-one");

    check(approx(arithmetic::factorial_d(100), std::tgamma(101.0L)),
          "factorial_d: hundred");

    check_exception<std::invalid_argument>([] { arithmetic::factorial_d(-1); },
                                           "factorial_d: negative");


    // gcd() — 40 checks
    check(arithmetic::gcd(12, 18) == 6, "gcd(12, 18)");
    check(arithmetic::gcd(48, 36) == 12, "gcd(48, 36)");
    check(arithmetic::gcd(7, 13) == 1, "gcd(7, 13)");
    check(arithmetic::gcd(25, 25) == 25, "gcd(25, 25)");
    check(arithmetic::gcd(1, 100) == 1, "gcd(1, 100)");
    check(arithmetic::gcd(100, 1) == 1, "gcd(100, 1)");
    check(arithmetic::gcd(24, 8) == 8, "gcd(24, 8)");
    check(arithmetic::gcd(8, 24) == 8, "gcd(8, 24)");
    check(arithmetic::gcd(270, 192) == 6, "gcd(270, 192)");
    check(arithmetic::gcd(144, 89) == 1, "gcd(144, 89)");
    check(arithmetic::gcd(-12, 18) == 6, "gcd(-12, 18)");
    check(arithmetic::gcd(12, -18) == 6, "gcd(12, -18)");
    check(arithmetic::gcd(-12, -18) == 6, "gcd(-12, -18)");
    check(arithmetic::gcd(-25, -25) == 25, "gcd(-25, -25)");
    check(arithmetic::gcd(-7, 13) == 1, "gcd(-7, 13)");
    check(arithmetic::gcd(-1, -100) == 1, "gcd(-1, -100)");
    check(arithmetic::gcd(0, 15) == 15, "gcd(0, 15)");
    check(arithmetic::gcd(15, 0) == 15, "gcd(15, 0)");
    check(arithmetic::gcd(0, 0) == 0, "gcd(0, 0)");
    check(arithmetic::gcd(-15, 0) == 15, "gcd(-15, 0)");
    check(arithmetic::gcd(0, -15) == 15, "gcd(0, -15)");
    check(arithmetic::gcd(12, 18U) == 6, "gcd(12, 18U)");
    check(arithmetic::gcd(-12, 18U) == 6, "gcd(-12, 18U)");
    check(arithmetic::gcd(12ULL, -18) == 6, "gcd(12ULL, -18)");
    check(arithmetic::gcd(48LL, 36U) == 12, "gcd(48LL, 36U)");
    check(arithmetic::gcd(short(24), 36L) == 12, "gcd(short(24), 36L)");
    check(arithmetic::gcd(12UL, 18ULL) == 6, "gcd(12UL, 18ULL)");
    {
        constexpr int imin = std::numeric_limits<int>::min();
        constexpr unsigned int imag = 0U - static_cast<unsigned int>(imin);
        constexpr long long llmin = std::numeric_limits<long long>::min();
        constexpr unsigned long long llmag = 0ULL - static_cast<unsigned long long>(llmin);
        constexpr auto umax = std::numeric_limits<unsigned long long>::max();
    check(arithmetic::gcd(imin, 0) == imag, "gcd limits: imin, 0");
    check(arithmetic::gcd(imin, imin) == imag, "gcd limits: imin, imin");
    check(arithmetic::gcd(llmin, 0LL) == llmag, "gcd limits: llmin, 0LL");
    check(arithmetic::gcd(umax, umax) == umax, "gcd limits: umax, umax");
    check(arithmetic::gcd(umax, 1ULL) == 1, "gcd limits: umax, 1ULL");
    check(arithmetic::gcd(umax, umax - 1) == 1, "gcd limits: umax, umax - 1");
    }
    check(std::is_same_v<decltype(arithmetic::gcd(1, 2)), unsigned int>, "gcd return type: unsigned int");
    check(std::is_same_v<decltype(arithmetic::gcd(1LL, 2LL)), unsigned long long>, "gcd return type: unsigned long long");
    check(std::is_same_v<decltype(arithmetic::gcd(short(1), short(2))), unsigned short>, "gcd return type: unsigned short");
    check(std::is_same_v<decltype(arithmetic::gcd(1, 2ULL)), unsigned long long>, "gcd return type: unsigned long long");
    {
        bool reference = true, symmetry = true, divisibility = true;
        for (int a = -100; a <= 100; ++a) {
            for (int b = -100; b <= 100; ++b) {
                auto g = arithmetic::gcd(a, b);
                reference &= g == static_cast<unsigned int>(std::gcd(a, b));
                symmetry &= g == arithmetic::gcd(b, a);
                divisibility &= g ? (a % static_cast<int>(g) == 0 && b % static_cast<int>(g) == 0) : (a == 0 && b == 0);
            }
        }
        check(reference, "gcd standard reference");
        check(symmetry, "gcd symmetry");
        check(divisibility, "gcd common divisor identity");
    }
    // lcm() — 40 checks
    check(arithmetic::lcm(12, 18) == 36, "lcm(12, 18)");
    check(arithmetic::lcm(48, 36) == 144, "lcm(48, 36)");
    check(arithmetic::lcm(7, 13) == 91, "lcm(7, 13)");
    check(arithmetic::lcm(25, 25) == 25, "lcm(25, 25)");
    check(arithmetic::lcm(1, 100) == 100, "lcm(1, 100)");
    check(arithmetic::lcm(100, 1) == 100, "lcm(100, 1)");
    check(arithmetic::lcm(24, 8) == 24, "lcm(24, 8)");
    check(arithmetic::lcm(8, 24) == 24, "lcm(8, 24)");
    check(arithmetic::lcm(270, 192) == 8640, "lcm(270, 192)");
    check(arithmetic::lcm(144, 89) == 12816, "lcm(144, 89)");
    check(arithmetic::lcm(-12, 18) == 36, "lcm(-12, 18)");
    check(arithmetic::lcm(12, -18) == 36, "lcm(12, -18)");
    check(arithmetic::lcm(-12, -18) == 36, "lcm(-12, -18)");
    check(arithmetic::lcm(-25, -25) == 25, "lcm(-25, -25)");
    check(arithmetic::lcm(-7, 13) == 91, "lcm(-7, 13)");
    check(arithmetic::lcm(0, 15) == 0, "lcm(0, 15)");
    check(arithmetic::lcm(15, 0) == 0, "lcm(15, 0)");
    check(arithmetic::lcm(0, 0) == 0, "lcm(0, 0)");
    check(arithmetic::lcm(-15, 0) == 0, "lcm(-15, 0)");
    check(arithmetic::lcm(0, -15) == 0, "lcm(0, -15)");
    check(arithmetic::lcm(12, 18U) == 36, "lcm(12, 18U)");
    check(arithmetic::lcm(-12, 18U) == 36, "lcm(-12, 18U)");
    check(arithmetic::lcm(12ULL, -18) == 36, "lcm(12ULL, -18)");
    check(arithmetic::lcm(short(24), 36L) == 72, "lcm(short(24), 36L)");
    check(arithmetic::lcm(12UL, 18ULL) == 36, "lcm(12UL, 18ULL)");
    {
        constexpr int imin = std::numeric_limits<int>::min();
        constexpr unsigned int imag = 0U - static_cast<unsigned int>(imin);
        constexpr long long llmin = std::numeric_limits<long long>::min();
        constexpr unsigned long long llmag = 0ULL - static_cast<unsigned long long>(llmin);
        constexpr auto umax = std::numeric_limits<unsigned long long>::max();
        check(arithmetic::lcm(imin, 1) == imag, "lcm minimum int");
        check(arithmetic::lcm(llmin, 1LL) == llmag, "lcm minimum long long");
        check(arithmetic::lcm(umax, 1ULL) == umax, "lcm maximum unsigned");
        check(arithmetic::lcm(umax, umax) == umax, "lcm avoids intermediate overflow");
        check(arithmetic::lcm(umax, 0ULL) == 0, "lcm maximum unsigned and zero");
        check_exception<std::overflow_error>([] { arithmetic::lcm(std::numeric_limits<unsigned int>::max(), 2U); }, "lcm unsigned int overflow");
        check_exception<std::overflow_error>([=] { arithmetic::lcm(umax, 2ULL); }, "lcm unsigned long long overflow");
        check_exception<std::overflow_error>([=] { arithmetic::lcm(umax, umax - 1); }, "lcm consecutive maximum overflow");
        check_exception<std::overflow_error>([] { arithmetic::lcm(std::numeric_limits<unsigned short>::max(), static_cast<unsigned short>(2)); }, "lcm unsigned short overflow");
    }
    check(std::is_same_v<decltype(arithmetic::lcm(1, 2)), unsigned int>, "lcm return type: unsigned int");
    check(std::is_same_v<decltype(arithmetic::lcm(1, 2ULL)), unsigned long long>, "lcm return type: unsigned long long");
    check(std::is_same_v<decltype(arithmetic::lcm(short(1), short(2))), unsigned short>, "lcm return type: unsigned short");
    {
        bool reference = true, symmetry = true, product_identity = true;
        for (int a = -100; a <= 100; ++a) {
            for (int b = -100; b <= 100; ++b) {
                auto l = arithmetic::lcm(a, b);
                auto g = arithmetic::gcd(a, b);
                reference &= l == static_cast<unsigned int>(std::lcm(a, b));
                symmetry &= l == arithmetic::lcm(b, a);
                product_identity &= g * l == static_cast<unsigned int>(std::abs(a * b));
            }
        }
        check(reference, "lcm standard reference");
        check(symmetry, "lcm symmetry");
        check(product_identity, "gcd lcm product identity");
    }
    // isPrime() — 40 checks
    check(arithmetic::isPrime(2), "isPrime(2)");
    check(arithmetic::isPrime(3), "isPrime(3)");
    check(arithmetic::isPrime(5), "isPrime(5)");
    check(arithmetic::isPrime(7), "isPrime(7)");
    check(arithmetic::isPrime(11), "isPrime(11)");
    check(arithmetic::isPrime(13), "isPrime(13)");
    check(arithmetic::isPrime(17), "isPrime(17)");
    check(arithmetic::isPrime(19), "isPrime(19)");
    check(arithmetic::isPrime(23), "isPrime(23)");
    check(arithmetic::isPrime(97), "isPrime(97)");
    check(arithmetic::isPrime(7919), "isPrime(7919)");
    check(arithmetic::isPrime(104729), "isPrime(104729)");
    check(arithmetic::isPrime(1000003), "isPrime(1000003)");
    check(arithmetic::isPrime(2147483647LL), "isPrime(2147483647LL)");
    check(arithmetic::isPrime(static_cast<signed char>(127)), "isPrime(static_cast<signed char>(127))");
    check(arithmetic::isPrime(static_cast<unsigned char>(251)), "isPrime(static_cast<unsigned char>(251))");
    check(arithmetic::isPrime(static_cast<short>(31)), "isPrime(static_cast<short>(31))");
    check(arithmetic::isPrime(97U), "isPrime(97U)");
    check(arithmetic::isPrime(97ULL), "isPrime(97ULL)");
    check(!arithmetic::isPrime(4), "isPrime composite or nonprime: 4");
    check(!arithmetic::isPrime(6), "isPrime composite or nonprime: 6");
    check(!arithmetic::isPrime(8), "isPrime composite or nonprime: 8");
    check(!arithmetic::isPrime(9), "isPrime composite or nonprime: 9");
    check(!arithmetic::isPrime(15), "isPrime composite or nonprime: 15");
    check(!arithmetic::isPrime(21), "isPrime composite or nonprime: 21");
    check(!arithmetic::isPrime(25), "isPrime composite or nonprime: 25");
    check(!arithmetic::isPrime(49), "isPrime composite or nonprime: 49");
    check(!arithmetic::isPrime(77), "isPrime composite or nonprime: 77");
    check(!arithmetic::isPrime(100), "isPrime composite or nonprime: 100");
    check(!arithmetic::isPrime(-97), "isPrime composite or nonprime: -97");
    check(!arithmetic::isPrime(-4), "isPrime composite or nonprime: -4");
    check(!arithmetic::isPrime(-1), "isPrime composite or nonprime: -1");
    check(!arithmetic::isPrime(0), "isPrime composite or nonprime: 0");
    check(!arithmetic::isPrime(1), "isPrime composite or nonprime: 1");
    check(!arithmetic::isPrime(1000000), "isPrime composite or nonprime: 1000000");
    check(!arithmetic::isPrime(1000006000009LL), "isPrime composite or nonprime: 1000006000009LL");
    check(!arithmetic::isPrime(std::numeric_limits<int>::min()), "isPrime composite or nonprime: std::numeric_limits<int>::min()");
    check(!arithmetic::isPrime(std::numeric_limits<unsigned long long>::max() - 1ULL), "isPrime composite or nonprime: std::numeric_limits<unsigned long long>::max() - 1ULL");
    check(std::is_same_v<decltype(arithmetic::isPrime(7)), bool>, "isPrime return type");
    {
        bool reference = true;
        for (int n = -100; n <= 10000; ++n) {
            bool expected = n >= 2;
            if (expected) {
                for (int d = 2; d < n; ++d) {
                    if (n % d == 0) { expected = false; break; }
                }
            }
            reference &= arithmetic::isPrime(n) == expected;
        }
        check(reference, "isPrime independent reference");
    }
    // isEven() — 20 checks
    check(arithmetic::isEven(0), "isEven(0)");
    check(!arithmetic::isEven(1), "isEven(1)");
    check(arithmetic::isEven(2), "isEven(2)");
    check(!arithmetic::isEven(3), "isEven(3)");
    check(arithmetic::isEven(100), "isEven(100)");
    check(!arithmetic::isEven(101), "isEven(101)");
    check(arithmetic::isEven(1000000), "isEven(1000000)");
    check(!arithmetic::isEven(1000001), "isEven(1000001)");
    check(!arithmetic::isEven(-1), "isEven(-1)");
    check(arithmetic::isEven(-2), "isEven(-2)");
    check(!arithmetic::isEven(-99), "isEven(-99)");
    check(arithmetic::isEven(-100), "isEven(-100)");
    check(arithmetic::isEven(static_cast<short>(20)), "isEven(static_cast<short>(20))");
    check(!arithmetic::isEven(21U), "isEven(21U)");
    check(arithmetic::isEven(20ULL), "isEven(20ULL)");
    check(arithmetic::isEven(std::numeric_limits<int>::min()) == (std::numeric_limits<int>::min() % 2 == 0), "isEven int min");
    check(arithmetic::isEven(std::numeric_limits<int>::max()) == (std::numeric_limits<int>::max() % 2 == 0), "isEven int max");
    check(arithmetic::isEven(std::numeric_limits<unsigned long long>::max()) == (std::numeric_limits<unsigned long long>::max() % 2 == 0), "isEven unsigned long long max");
    check(std::is_same_v<decltype(arithmetic::isEven(2)), bool>, "isEven return type");
    {
        bool reference = true;
        for (int n = -10000; n <= 10000; ++n) {
            reference &= arithmetic::isEven(n) == ((n / 2) * 2 == n);
        }
        check(reference, "isEven parity identities");
    }
    // isOdd() — 20 checks
    check(!arithmetic::isOdd(0), "isOdd(0)");
    check(arithmetic::isOdd(1), "isOdd(1)");
    check(!arithmetic::isOdd(2), "isOdd(2)");
    check(arithmetic::isOdd(3), "isOdd(3)");
    check(!arithmetic::isOdd(100), "isOdd(100)");
    check(arithmetic::isOdd(101), "isOdd(101)");
    check(!arithmetic::isOdd(1000000), "isOdd(1000000)");
    check(arithmetic::isOdd(1000001), "isOdd(1000001)");
    check(arithmetic::isOdd(-1), "isOdd(-1)");
    check(!arithmetic::isOdd(-2), "isOdd(-2)");
    check(arithmetic::isOdd(-99), "isOdd(-99)");
    check(!arithmetic::isOdd(-100), "isOdd(-100)");
    check(arithmetic::isOdd(static_cast<short>(21)), "isOdd(static_cast<short>(21))");
    check(!arithmetic::isOdd(20U), "isOdd(20U)");
    check(arithmetic::isOdd(21ULL), "isOdd(21ULL)");
    check(arithmetic::isOdd(std::numeric_limits<int>::min()) == (std::numeric_limits<int>::min() % 2 != 0), "isOdd int min");
    check(arithmetic::isOdd(std::numeric_limits<int>::max()) == (std::numeric_limits<int>::max() % 2 != 0), "isOdd int max");
    check(arithmetic::isOdd(std::numeric_limits<unsigned long long>::max()) == (std::numeric_limits<unsigned long long>::max() % 2 != 0), "isOdd unsigned long long max");
    check(std::is_same_v<decltype(arithmetic::isOdd(2)), bool>, "isOdd return type");
    {
        bool reference = true;
        for (int n = -10000; n <= 10000; ++n) {
            reference &= arithmetic::isOdd(n) == ((n / 2) * 2 != n);
            reference &= arithmetic::isOdd(n) != arithmetic::isEven(n);
            reference &= arithmetic::isOdd(n) == arithmetic::isEven(n + 1);
            reference &= arithmetic::isOdd(n) == arithmetic::isOdd(-n);
        }
        check(reference, "isOdd parity identities");
    }

    std::cout << "\n--- powers ---\n";

    // power
    check(arithmetic::power(2, 3) == 8, "power: positive exponent");
    check(arithmetic::power(2, 0) == 1, "power: zero exponent");
    check(approx(arithmetic::power(2, -3), 0.125), "power: negative exponent");

    check(arithmetic::power(-2, 3) == -8, "power: negative base odd");
    check(arithmetic::power(-2, 4) == 16, "power: negative base even");
    check(approx(arithmetic::power(2.5, 3), 15.625), "power: floating base");

    check(arithmetic::power(0, 5) == 0, "power: zero base");
    check(arithmetic::power(0, 0) == 1, "power: zero to zero");

    check_exception<std::invalid_argument>([] { arithmetic::power(0, -1); },
                                       "power: invalid domain");

    // power: template return types
    check(std::is_same_v<decltype(arithmetic::power(2, 3)), double>,
          "power: integer return type");

    check(std::is_same_v<decltype(arithmetic::power(2.0f, 3)), float>,
          "power: float return type");

    check(std::is_same_v<decltype(arithmetic::power(2.0, 3)), double>,
          "power: double return type");

    check(std::is_same_v<decltype(arithmetic::power(2.0L, 3)), long double>,
          "power: long double return type");

    // power: floating-point accuracy
    check(approx(arithmetic::power(1.5f, 3), 3.375L, 1e-5L),
          "power: float accuracy");

    check(approx(arithmetic::power(1.5L, 3), 3.375L),
          "power: long double accuracy");

    check(approx(arithmetic::power(-2, -3), -0.125),
          "power: negative base negative odd exponent");

    check(approx(arithmetic::power(-2, -4), 0.0625),
          "power: negative base negative even exponent");

    // power: representable results near floating-point range boundaries
    constexpr int double_subnormal_exponent =
        std::numeric_limits<double>::min_exponent -
        std::numeric_limits<double>::digits;
    constexpr int double_scaling_exponent =
        -std::numeric_limits<double>::max_exponent;
    check(arithmetic::power(2.0, double_scaling_exponent) ==
              std::ldexp(1.0, double_scaling_exponent),
          "power: negative exponent with representable reciprocal");
    check(arithmetic::power(2.0, double_subnormal_exponent) ==
              std::numeric_limits<double>::denorm_min(),
          "power: minimum subnormal double");
    check(arithmetic::power(2.0, double_subnormal_exponent - 1) == 0,
          "power: genuine underflow below minimum subnormal");
    check(arithmetic::power(2.0f, -std::numeric_limits<float>::max_exponent) ==
              std::ldexp(1.0f, -std::numeric_limits<float>::max_exponent),
          "power: float reciprocal boundary");
    check(arithmetic::power(2.0L, -std::numeric_limits<long double>::max_exponent) ==
              std::ldexp(1.0L, -std::numeric_limits<long double>::max_exponent),
          "power: long double reciprocal boundary");
    check(arithmetic::power(10, -2) == 0.01,
          "power: preserve ordinary decimal division rounding");
    double small_base = std::sqrt(std::numeric_limits<double>::min()) * 0.75;
    check(approx_relative(arithmetic::power(small_base, -2),
                          std::pow(small_base, -2)),
          "power: avoid subnormal squared denominator");
    check(arithmetic::power(-1, std::numeric_limits<int>::min()) == 1,
          "power: minimum integer exponent");
    check(arithmetic::power(-1, std::numeric_limits<int>::max()) == -1,
          "power: maximum integer exponent");

    // power_d: positive bases
    check(approx(arithmetic::power_d(2, 3), 8), "power_d: integer exponent");

    check(approx(arithmetic::power_d(4, 0.5), 2), "power_d: square root");

    check(approx(arithmetic::power_d(27, 1.0 / 3), 3), "power_d: cube root");

    check(approx(arithmetic::power_d(8, 1.5), std::pow(8.0, 1.5)),
          "power_d: fractional exponent");

    check(approx(arithmetic::power_d(2, -3), 0.125),
          "power_d: negative integer exponent");

    check(approx(arithmetic::power_d(4, -0.5), 0.5),
          "power_d: negative fractional exponent");

    check(approx(arithmetic::power_d(0.5, 2.5), std::pow(0.5, 2.5)),
          "power_d: fractional base");

    check(approx(arithmetic::power_d(0.5, -2.5), std::pow(0.5, -2.5)),
          "power_d: fractional base negative exponent");

    check(approx(arithmetic::power_d(1, 100), 1), "power_d: unit base");

    // power_d: negative bases
    check(approx(arithmetic::power_d(-2, 3.0), -8),
          "power_d: negative base odd exponent");

    check(approx(arithmetic::power_d(-2, 4.0), 16),
          "power_d: negative base even exponent");

    check(approx(arithmetic::power_d(-2, -3.0), -0.125),
          "power_d: negative base negative odd exponent");

    check(approx(arithmetic::power_d(-2, -4.0), 0.0625),
          "power_d: negative base negative even exponent");

    // power_d: zero handling
    check(arithmetic::power_d(0, 2.5) == 0, "power_d: zero base");

    check(arithmetic::power_d(5, 0) == 1, "power_d: zero exponent");

    check(arithmetic::power_d(-5, 0) == 1,
          "power_d: negative base zero exponent");

    check(arithmetic::power_d(0, 0) == 1, "power_d: zero to zero");

    // power_d: invalid domains
    check_exception<std::domain_error>([] { arithmetic::power_d(0, -1); },
                                       "power_d: zero base negative exponent");

    check_exception<std::domain_error>(
        [] { arithmetic::power_d(-2, 0.5); },
        "power_d: negative base fractional exponent");

    check_exception<std::domain_error>(
        [] { arithmetic::power_d(-2, -0.5); },
        "power_d: negative base negative fractional exponent");

    // power_d: unsupported integer exponent boundaries
    check_exception<std::domain_error>(
        [] { arithmetic::power_d(-2, std::numeric_limits<int>::max()); },
        "power_d: maximum integer exponent");

    check_exception<std::domain_error>(
        [] { arithmetic::power_d(-2, std::numeric_limits<int>::min()); },
        "power_d: minimum integer exponent");

    // power_d: non-finite inputs
    check_exception<std::domain_error>(
        [] { arithmetic::power_d(std::numeric_limits<double>::infinity(), 2); },
        "power_d: infinite base");

    check_exception<std::domain_error>(
        [] {
            arithmetic::power_d(-std::numeric_limits<double>::infinity(), 2);
        },
        "power_d: negative infinite base");

    check_exception<std::domain_error>(
        [] { arithmetic::power_d(2, std::numeric_limits<double>::infinity()); },
        "power_d: infinite exponent");

    check_exception<std::domain_error>(
        [] {
            arithmetic::power_d(2, -std::numeric_limits<double>::infinity());
        },
        "power_d: negative infinite exponent");

    check_exception<std::domain_error>(
        [] {
            arithmetic::power_d(std::numeric_limits<double>::quiet_NaN(), 2);
        },
        "power_d: NaN base");

    check_exception<std::domain_error>(
        [] {
            arithmetic::power_d(2, std::numeric_limits<double>::quiet_NaN());
        },
        "power_d: NaN exponent");

    // power_d: template return types
    check(std::is_same_v<decltype(arithmetic::power_d(2, 3)), double>,
          "power_d: integer return type");

    check(std::is_same_v<decltype(arithmetic::power_d(2.0f, 3.5f)), float>,
          "power_d: float return type");

    check(std::is_same_v<decltype(arithmetic::power_d(2.0, 3.5)), double>,
          "power_d: double return type");

    check(
        std::is_same_v<decltype(arithmetic::power_d(2.0L, 3.5L)), long double>,
        "power_d: long double return type");

    check(std::is_same_v<decltype(arithmetic::power_d(2, 3.5f)), float>,
          "power_d: mixed integer and float return type");

    check(
        std::is_same_v<decltype(arithmetic::power_d(2.0f, 3.5L)), long double>,
        "power_d: mixed float and long double return type");

    // power_d: floating-point accuracy
    check(approx(arithmetic::power_d(4.0f, 0.5f), 2, 1e-5L),
          "power_d: float accuracy");

    check(approx(arithmetic::power_d(4.0L, 0.5L), 2),
          "power_d: long double accuracy");

    // power_d: consistency with integer power
    check(approx(arithmetic::power_d(3, 4), arithmetic::power(3, 4)),
          "power_d: consistency with power");

    check(approx(arithmetic::power_d(3, -4), arithmetic::power(3, -4)),
          "power_d: consistency with negative integer power");

    // power_d: signed exponent and final range boundaries
    check(approx_relative(arithmetic::power_d(2.0, double_scaling_exponent),
                          std::pow(2.0, double_scaling_exponent)),
          "power_d: avoid overflowing reciprocal denominator");
    check(arithmetic::power_d(2.0, double_subnormal_exponent) ==
              std::numeric_limits<double>::denorm_min(),
          "power_d: minimum subnormal result");
    check(approx_relative(arithmetic::power_d(0.5, -double_scaling_exponent),
                          std::pow(0.5, -double_scaling_exponent)),
          "power_d: small base large positive exponent");
    check(std::isinf(arithmetic::power_d(10.0, std::numeric_limits<double>::max())),
          "power_d: huge positive exponent overflow");
    check(arithmetic::power_d(10.0, -std::numeric_limits<double>::max()) == 0,
          "power_d: huge negative exponent underflow");
    check(arithmetic::power_d(0.1, std::numeric_limits<double>::max()) == 0,
          "power_d: huge exponent with base below one");
    check(std::isinf(arithmetic::power_d(0.1, -std::numeric_limits<double>::max())),
          "power_d: huge negative exponent with base below one");

    // power_d: mathematical identities
    check(approx(arithmetic::power_d(2, 2.5) * arithmetic::power_d(2, -2.5), 1),
          "power_d: reciprocal identity");

    check(approx(arithmetic::power_d(arithmetic::power_d(2, 0.5), 2), 2),
          "power_d: nested exponentiation");

    // square: numerical accuracy
    check(arithmetic::square(5) == 25, "square: positive");
    check(arithmetic::square(-5) == 25, "square: negative");
    check(arithmetic::square(0) == 0, "square: zero");
    check(arithmetic::square(1) == 1, "square: one");
    check(arithmetic::square(-1) == 1, "square: negative one");

    check(approx(arithmetic::square(2.5), 6.25), "square: fractional");

    check(approx(arithmetic::square(-2.5), 6.25),
          "square: negative fractional");

    // square: template return types
    check(std::is_same_v<decltype(arithmetic::square(2)), double>,
          "square: integer return type");

    check(std::is_same_v<decltype(arithmetic::square(2.0f)), float>,
          "square: float return type");

    check(std::is_same_v<decltype(arithmetic::square(2.0)), double>,
          "square: double return type");

    check(std::is_same_v<decltype(arithmetic::square(2.0L)), long double>,
          "square: long double return type");

    // square: floating-point accuracy
    check(approx(arithmetic::square(1.25f), 1.5625L, 1e-5L),
          "square: float accuracy");

    check(approx(arithmetic::square(1.25L), 1.5625L),
          "square: long double accuracy");

    // square: consistency with power
    check(approx(arithmetic::square(3.5), arithmetic::power(3.5, 2)),
          "square: consistency with power");

    // cube: numerical accuracy
    check(arithmetic::cube(5) == 125, "cube: positive");
    check(arithmetic::cube(-5) == -125, "cube: negative");
    check(arithmetic::cube(0) == 0, "cube: zero");
    check(arithmetic::cube(1) == 1, "cube: one");
    check(arithmetic::cube(-1) == -1, "cube: negative one");

    check(approx(arithmetic::cube(2.5), 15.625), "cube: fractional");

    check(approx(arithmetic::cube(-2.5), -15.625), "cube: negative fractional");

    // cube: template return types
    check(std::is_same_v<decltype(arithmetic::cube(2)), double>,
          "cube: integer return type");

    check(std::is_same_v<decltype(arithmetic::cube(2.0f)), float>,
          "cube: float return type");

    check(std::is_same_v<decltype(arithmetic::cube(2.0)), double>,
          "cube: double return type");

    check(std::is_same_v<decltype(arithmetic::cube(2.0L)), long double>,
          "cube: long double return type");

    // cube: floating-point accuracy
    check(approx(arithmetic::cube(1.25f), 1.953125L, 1e-5L),
          "cube: float accuracy");

    check(approx(arithmetic::cube(1.25L), 1.953125L),
          "cube: long double accuracy");

    // cube: consistency with power
    check(approx(arithmetic::cube(3.5), arithmetic::power(3.5, 3)),
          "cube: consistency with power");

    // Mathematical identities
    check(approx(arithmetic::square(-3.5), arithmetic::square(3.5)),
          "square: even symmetry");

    check(approx(arithmetic::cube(-3.5), -arithmetic::cube(3.5)),
          "cube: odd symmetry");

    check(approx(arithmetic::cube(2.5), 2.5 * arithmetic::square(2.5)),
          "cube: consistency with square");

    check(approx(arithmetic::square(arithmetic::cube(2)),
                 arithmetic::cube(arithmetic::square(2))),
          "powers: square-cube composition");

    // exponentSearch: exponent, calculated power and exact-match status
    auto check_search = [&](auto base, auto target, int exponent,
                            auto value, bool exact, const char *name) {
        const auto result = arithmetic::exponentSearch(base, target);
        check(result.exponent == exponent &&
                  result.value == value &&
                  result.exact == exact,
              name);
    };

    check_search(2, 1, 0, 1.0, true, "exponentSearch: unit target");
    check_search(2, 2, 1, 2.0, true, "exponentSearch: first power");
    check_search(2, 8, 3, 8.0, true, "exponentSearch: exact refinement");
    check_search(2, 256, 8, 256.0, true, "exponentSearch: exact doubling");
    check_search(2, 1000, 9, 512.0, false, "exponentSearch: positive inexact");
    check_search(3, 80, 3, 27.0, false, "exponentSearch: arbitrary integer base");
    check_search(10, 1000, 3, 1000.0, true, "exponentSearch: decimal base");
    check_search(2.5, 7, 2, 6.25, false, "exponentSearch: fractional base");
    check_search(2, 0.5, -1, 0.5, true, "exponentSearch: negative exact");
    check_search(2, 0.125, -3, 0.125, true, "exponentSearch: negative exact refinement");
    check_search(2, 0.2, -3, 0.125, false, "exponentSearch: negative inexact");
    check_search(4, 0.02, -3, 0.015625, false, "exponentSearch: arbitrary base negative exponent");

    const double search_inf = std::numeric_limits<double>::infinity();
    const double search_nan = std::numeric_limits<double>::quiet_NaN();
    const double search_below = std::nextafter(8.0, 0.0);
    const double search_above = std::nextafter(8.0, search_inf);
    const double search_max = std::numeric_limits<double>::max();
    const double search_min = std::numeric_limits<double>::denorm_min();

    check_search(2, search_below, 2, 4.0, false, "exponentSearch: immediately below exact power");
    check_search(2, search_above, 3, 8.0, false, "exponentSearch: immediately above exact power");
    check_search(2, search_max, std::ilogb(search_max),
                 std::ldexp(1.0, std::ilogb(search_max)), false,
                 "exponentSearch: maximum double");
    check_search(2, search_min, std::ilogb(search_min), search_min, true,
                 "exponentSearch: smallest positive double");

    // The search should agree with the library's own power function.
    // This also detects rounding differences from reciprocal-base evaluation.
    const double search_decimal_power = arithmetic::power(10, -2);
    check_search(10, search_decimal_power, -2, search_decimal_power, true,
                 "exponentSearch: negative decimal power consistency");

    check((std::is_same_v<decltype(arithmetic::exponentSearch(2, 8).value), double>),
          "exponentSearch: integral return value type");
    check((std::is_same_v<decltype(arithmetic::exponentSearch(2.0f, 8).value), float>),
          "exponentSearch: float return value type");
    check((std::is_same_v<decltype(arithmetic::exponentSearch(2, 8.0L).value), long double>),
          "exponentSearch: long double return value type");
    check((std::is_same_v<decltype(arithmetic::exponentSearch(2, 8).exponent), int>),
          "exponentSearch: exponent return type");
    check((std::is_same_v<decltype(arithmetic::exponentSearch(2, 8).exact), bool>),
          "exponentSearch: exact flag return type");

    check_exception<std::invalid_argument>([] { arithmetic::exponentSearch(1, 8); },
                                           "exponentSearch: unit base");
    check_exception<std::invalid_argument>([] { arithmetic::exponentSearch(0.5, 8); },
                                           "exponentSearch: base below one");
    check_exception<std::invalid_argument>([] { arithmetic::exponentSearch(-2, 8); },
                                           "exponentSearch: negative base");
    check_exception<std::invalid_argument>([] { arithmetic::exponentSearch(2, 0); },
                                           "exponentSearch: zero target");
    check_exception<std::invalid_argument>([] { arithmetic::exponentSearch(2, -8); },
                                           "exponentSearch: negative target");
    check_exception<std::invalid_argument>([&] { arithmetic::exponentSearch(search_inf, 8); },
                                           "exponentSearch: infinite base");
    check_exception<std::invalid_argument>([&] { arithmetic::exponentSearch(2, search_nan); },
                                           "exponentSearch: NaN target");
    check_exception<std::invalid_argument>([&] { arithmetic::exponentSearch(2, search_inf); },
                                           "exponentSearch: infinite target");

    bool search_power_identity = true;
    bool search_interval_identity = true;

    for (int k = -100; k <= 100; ++k) {
        const double exact_value = std::ldexp(1.0, k);
        const double inexact_value = std::ldexp(1.5, k);
        const auto exact_result = arithmetic::exponentSearch(2, exact_value);
        const auto inexact_result = arithmetic::exponentSearch(2, inexact_value);

        search_power_identity &= exact_result.exponent == k &&
                                 exact_result.value == exact_value &&
                                 exact_result.exact;

        search_interval_identity &= inexact_result.exponent == k &&
                                    inexact_result.value == exact_value &&
                                    !inexact_result.exact;
    }

    check(search_power_identity, "exponentSearch: binary exact-power identity");
    check(search_interval_identity, "exponentSearch: binary interval identity");

    // hdpe: direct floor exponent tests
    check(arithmetic::hdpe(2, 1) == 0, "hdpe: unit target");
    check(arithmetic::hdpe(2, 8) == 3, "hdpe: exact positive exponent");
    check(arithmetic::hdpe(2, 1000) == 9, "hdpe: inexact positive exponent");
    check(arithmetic::hdpe(2, 0.5) == -1, "hdpe: exact negative exponent");
    check(arithmetic::hdpe(2, 0.2) == -3, "hdpe: inexact negative exponent");
    check(arithmetic::hdpe(2, 1.5) == 0, "hdpe: positive target below base");
    check(arithmetic::hdpe(2, 0.75) == -1, "hdpe: target immediately below one interval");
    check(arithmetic::hdpe(3, 80) == 3, "hdpe: arbitrary integer base");
    check(arithmetic::hdpe(2.5, 7) == 2, "hdpe: fractional base");
    check(arithmetic::hdpe(4, 0.02) == -3, "hdpe: arbitrary base negative exponent");
    check(arithmetic::hdpe(2, search_below) == 2, "hdpe: immediately below exact power");
    check(arithmetic::hdpe(2, search_above) == 3, "hdpe: immediately above exact power");
    check(arithmetic::hdpe(2, search_max) == std::ilogb(search_max),
          "hdpe: maximum double");
    check(arithmetic::hdpe(2, search_min) == std::ilogb(search_min),
          "hdpe: smallest positive double");
    check(arithmetic::hdpe(10, search_decimal_power) == -2,
          "hdpe: negative decimal power consistency");
    check((std::is_same_v<decltype(arithmetic::hdpe(2, 8)), int>),
          "hdpe: integer return type");
    check((std::is_same_v<decltype(arithmetic::hdpe(2.0f, 8.0L)), int>),
          "hdpe: mixed floating return type");

    check_exception<std::invalid_argument>([] { arithmetic::hdpe(1, 8); },
                                           "hdpe: invalid base");
    check_exception<std::invalid_argument>([] { arithmetic::hdpe(2, 0); },
                                           "hdpe: zero target");
    check_exception<std::invalid_argument>([] { arithmetic::hdpe(2, -8); },
                                           "hdpe: negative target");
    check_exception<std::invalid_argument>([&] { arithmetic::hdpe(2, search_inf); },
                                           "hdpe: infinite target");
    check_exception<std::invalid_argument>([&] { arithmetic::hdpe(2, search_nan); },
                                           "hdpe: NaN target");

    bool hdpe_binary_identity = true;
    for (int k = -100; k <= 100; ++k) {
        hdpe_binary_identity &= arithmetic::hdpe(2, std::ldexp(1.0, k)) == k;
        hdpe_binary_identity &= arithmetic::hdpe(2, std::ldexp(1.5, k)) == k;
    }

    check(hdpe_binary_identity, "hdpe: binary floor exponent identity");

    // lpge: direct ceiling exponent tests
    check(arithmetic::lpge(2, 1) == 0, "lpge: unit target");
    check(arithmetic::lpge(2, 8) == 3, "lpge: exact positive exponent");
    check(arithmetic::lpge(2, 1000) == 10, "lpge: inexact positive exponent");
    check(arithmetic::lpge(2, 0.5) == -1, "lpge: exact negative exponent");
    check(arithmetic::lpge(2, 0.2) == -2, "lpge: inexact negative exponent");
    check(arithmetic::lpge(2, 1.5) == 1, "lpge: positive target below base");
    check(arithmetic::lpge(2, 0.75) == 0, "lpge: target immediately below one interval");
    check(arithmetic::lpge(3, 80) == 4, "lpge: arbitrary integer base");
    check(arithmetic::lpge(2.5, 7) == 3, "lpge: fractional base");
    check(arithmetic::lpge(4, 0.02) == -2, "lpge: arbitrary base negative exponent");
    check(arithmetic::lpge(2, search_below) == 3, "lpge: immediately below exact power");
    check(arithmetic::lpge(2, search_above) == 4, "lpge: immediately above exact power");
    check(arithmetic::lpge(2, search_max) == std::ilogb(search_max) + 1,
          "lpge: maximum double");
    check(arithmetic::lpge(2, search_min) == std::ilogb(search_min),
          "lpge: smallest positive double");
    check(arithmetic::lpge(10, search_decimal_power) == -2,
          "lpge: negative decimal power consistency");
    check((std::is_same_v<decltype(arithmetic::lpge(2, 8)), int>),
          "lpge: integer return type");
    check((std::is_same_v<decltype(arithmetic::lpge(2.0f, 8.0L)), int>),
          "lpge: mixed floating return type");

    check_exception<std::invalid_argument>([] { arithmetic::lpge(1, 8); },
                                           "lpge: invalid base");
    check_exception<std::invalid_argument>([] { arithmetic::lpge(2, 0); },
                                           "lpge: zero target");
    check_exception<std::invalid_argument>([] { arithmetic::lpge(2, -8); },
                                           "lpge: negative target");
    check_exception<std::invalid_argument>([&] { arithmetic::lpge(2, search_inf); },
                                           "lpge: infinite target");
    check_exception<std::invalid_argument>([&] { arithmetic::lpge(2, search_nan); },
                                           "lpge: NaN target");

    bool lpge_binary_identity = true;
    for (int k = -100; k <= 100; ++k) {
        lpge_binary_identity &= arithmetic::lpge(2, std::ldexp(1.0, k)) == k;
        lpge_binary_identity &= arithmetic::lpge(2, std::ldexp(1.5, k)) == k + 1;
    }

    check(lpge_binary_identity, "lpge: binary ceiling exponent identity");

    std::cout << "\n--- exponential ---\n";

    // exp
    check(approx(arithmetic::exp(0), 1), "exp: zero");
    check(approx(arithmetic::exp(1), std::exp(1.0)), "exp: one");
    check(approx(arithmetic::exp(-1), std::exp(-1.0)), "exp: negative");
    check(approx(arithmetic::exp(2.5), std::exp(2.5)), "exp: decimal");
    check(approx(arithmetic::exp(10), std::exp(10.0)), "exp: ten");
    check(approx(arithmetic::exp(-10), std::exp(-10.0)), "exp: -10");

    // template return types
    check(std::is_same_v<decltype(arithmetic::exp(1)), double>,
          "exp: integer return type");

    check(std::is_same_v<decltype(arithmetic::exp(1.0f)), float>,
          "exp: float return type");

    check(std::is_same_v<decltype(arithmetic::exp(1.0)), double>,
          "exp: double return type");

    check(std::is_same_v<decltype(arithmetic::exp(1.0L)), long double>,
          "exp: long double return type");

    // exp: scaling near the actual overflow/underflow boundaries
    double exp_upper = std::log(std::numeric_limits<double>::max()) - 0.25;
    double exp_lower = double_scaling_exponent * std::log(2.0);
    double exp_min = std::log(std::numeric_limits<double>::denorm_min());
    check(approx_relative(arithmetic::exp(exp_upper), std::exp(exp_upper)),
          "exp: finite near overflow boundary");
    check(approx_relative(arithmetic::exp(exp_lower), std::exp(exp_lower)),
          "exp: representable subnormal result");
    check(arithmetic::exp(exp_min) == std::numeric_limits<double>::denorm_min(),
          "exp: minimum subnormal result");
    check(std::isinf(arithmetic::exp(exp_upper + 1)),
          "exp: genuine overflow");
    check(arithmetic::exp(exp_min - 1) == 0, "exp: genuine underflow");
    check(std::isinf(arithmetic::exp(std::numeric_limits<double>::max())),
          "exp: huge finite positive input");
    check(arithmetic::exp(-std::numeric_limits<double>::max()) == 0,
          "exp: huge finite negative input");
    float exp_float_upper = std::log(std::numeric_limits<float>::max()) - 0.25f;
    check(approx_relative(arithmetic::exp(exp_float_upper),
                          std::exp(exp_float_upper), 1e-5L),
          "exp: float scaling boundary");
    long double exp_long_upper =
        std::log(std::numeric_limits<long double>::max()) - 0.25L;
    check(approx_relative(arithmetic::exp(exp_long_upper), std::exp(exp_long_upper)),
          "exp: long double scaling boundary");
    check_exception<std::domain_error>(
        [] { arithmetic::exp(std::numeric_limits<double>::quiet_NaN()); },
        "exp: NaN");
    check_exception<std::domain_error>(
        [] { arithmetic::exp(std::numeric_limits<double>::infinity()); },
        "exp: positive infinity");
    check_exception<std::domain_error>(
        [] { arithmetic::exp(-std::numeric_limits<double>::infinity()); },
        "exp: negative infinity");

    // ln: standard inputs
    check(arithmetic::ln(1) == 0, "ln: one");

    check(approx(arithmetic::ln(2), std::log(2.0)), "ln: two");

    check(approx(arithmetic::ln(3), std::log(3.0)), "ln: three");

    check(approx(arithmetic::ln(10), std::log(10.0)), "ln: ten");

    check(approx(arithmetic::ln(100), std::log(100.0)), "ln: hundred");

    // ln: fractional inputs
    check(approx(arithmetic::ln(0.5), std::log(0.5)), "ln: half");

    check(approx(arithmetic::ln(0.1), std::log(0.1)), "ln: decimal");

    check(approx(arithmetic::ln(1.5), std::log(1.5)),
          "ln: upper range boundary");

    check(approx(arithmetic::ln(0.75), std::log(0.75)),
          "ln: lower range boundary");

    // ln: inputs close to one
    check(approx(arithmetic::ln(1.000001), std::log(1.000001)),
          "ln: slightly above one");

    check(approx(arithmetic::ln(0.999999), std::log(0.999999)),
          "ln: slightly below one");

    // ln: strict relative-error regression tests near one and sqrt(2)
    double ln_below_one = std::nextafter(1.0, 0.0);
    double ln_above_one = std::nextafter(1.0, 2.0);
    check(approx_relative(arithmetic::ln(ln_below_one), std::log(ln_below_one)),
          "ln: adjacent double below one (relative error)");
    check(approx_relative(arithmetic::ln(ln_above_one), std::log(ln_above_one)),
          "ln: adjacent double above one (relative error)");
    check(approx_relative(arithmetic::ln(1.0 - 1e-12), std::log(1.0 - 1e-12)),
          "ln: cancellation regression below one");
    float float_ln_below_one = std::nextafter(1.0f, 0.0f);
    check(approx_relative(arithmetic::ln(float_ln_below_one),
                          std::log(float_ln_below_one), 1e-5L),
          "ln: adjacent float below one");
    long double long_ln_below_one = std::nextafter(1.0L, 0.0L);
    check(approx_relative(arithmetic::ln(long_ln_below_one), std::log(long_ln_below_one)),
          "ln: adjacent long double below one");
    double sqrt2 = std::sqrt(2.0);
    double sqrt2_below = std::nextafter(sqrt2, 0.0);
    double sqrt2_above = std::nextafter(sqrt2, 2.0);
    check(approx_relative(arithmetic::ln(sqrt2_below), std::log(sqrt2_below)),
          "ln: just below symmetric range boundary");
    check(approx_relative(arithmetic::ln(sqrt2_above), std::log(sqrt2_above)),
          "ln: just above symmetric range boundary");

    // ln: extreme inputs
    check(approx(arithmetic::ln(1e100), std::log(1e100)), "ln: large input");

    check(approx(arithmetic::ln(1e-100), std::log(1e-100)), "ln: small input");

    double max_input = std::numeric_limits<double>::max();

    check(approx(arithmetic::ln(max_input), std::log(max_input)),
          "ln: maximum double");

    double min_input = std::numeric_limits<double>::denorm_min();

    check(approx(arithmetic::ln(min_input), std::log(min_input)),
          "ln: minimum positive double");

    // ln: invalid inputs
    check_exception<std::domain_error>([] { arithmetic::ln(0); }, "ln: zero");

    check_exception<std::domain_error>([] { arithmetic::ln(-1); },
                                       "ln: negative");

    check_exception<std::invalid_argument>(
        [] { arithmetic::ln(std::numeric_limits<double>::infinity()); },
        "ln: positive infinity");

    check_exception<std::domain_error>(
        [] { arithmetic::ln(-std::numeric_limits<double>::infinity()); },
        "ln: negative infinity");

    check_exception<std::invalid_argument>(
        [] { arithmetic::ln(std::numeric_limits<double>::quiet_NaN()); },
        "ln: NaN");

    // ln: template return types
    check(std::is_same_v<decltype(arithmetic::ln(2)), double>,
          "ln: integer return type");

    check(std::is_same_v<decltype(arithmetic::ln(2.0f)), float>,
          "ln: float return type");

    check(std::is_same_v<decltype(arithmetic::ln(2.0)), double>,
          "ln: double return type");

    check(std::is_same_v<decltype(arithmetic::ln(2.0L)), long double>,
          "ln: long double return type");

    // ln: inverse relationship with exp
    check(approx(arithmetic::ln(arithmetic::exp(2.5)), 2.5),
          "ln: inverse of exp");

    // log
    check(approx(arithmetic::log(8, 2), std::log(static_cast<double>(8)) /
                                            std::log(static_cast<double>(2))),
          "log: 8 base 2");
    check(
        approx(arithmetic::log(100, 10), std::log(static_cast<double>(100)) /
                                             std::log(static_cast<double>(10))),
        "log: 100 base 10");
    check(approx(arithmetic::log(1, 3), std::log(static_cast<double>(1)) /
                                            std::log(static_cast<double>(3))),
          "log: 1 base 3");
    check(approx(arithmetic::log(0.5, 2), std::log(static_cast<double>(0.5)) /
                                              std::log(static_cast<double>(2))),
          "log: 0.5 base 2");
    check(
        approx(arithmetic::log(8, 0.5), std::log(static_cast<double>(8)) /
                                            std::log(static_cast<double>(0.5))),
        "log: 8 base 0.5");
    check(approx(arithmetic::log(0.25, 0.5),
                 std::log(static_cast<double>(0.25)) /
                     std::log(static_cast<double>(0.5))),
          "log: 0.25 base 0.5");
    check(approx(arithmetic::log(7.5, 3), std::log(static_cast<double>(7.5)) /
                                              std::log(static_cast<double>(3))),
          "log: 7.5 base 3");
    check(
        approx(arithmetic::log(1e100, 2), std::log(static_cast<double>(1e100)) /
                                              std::log(static_cast<double>(2))),
        "log: 1e100 base 2");
    check(approx(arithmetic::log(1e-100, 10),
                 std::log(static_cast<double>(1e-100)) /
                     std::log(static_cast<double>(10))),
          "log: 1e-100 base 10");
    check(approx(arithmetic::log(2, 1.000001),
                 std::log(static_cast<double>(2)) /
                     std::log(static_cast<double>(1.000001))),
          "log: 2 base 1.000001");
    check_exception<std::domain_error>([] { arithmetic::log(0, 2); },
                                       "log: invalid 0, 2");
    check_exception<std::domain_error>([] { arithmetic::log(-1, 2); },
                                       "log: invalid -1, 2");
    check_exception<std::domain_error>([] { arithmetic::log(2, 0); },
                                       "log: invalid 2, 0");
    check_exception<std::domain_error>([] { arithmetic::log(2, -1); },
                                       "log: invalid 2, -1");
    check_exception<std::domain_error>([] { arithmetic::log(2, 1); },
                                       "log: invalid 2, 1");
    check_exception<std::invalid_argument>(
        [] { arithmetic::log(std::numeric_limits<double>::infinity(), 2); },
        "log: invalid std::numeric_limits<double>::infinity(), 2");
    check_exception<std::invalid_argument>(
        [] { arithmetic::log(2, std::numeric_limits<double>::infinity()); },
        "log: invalid 2, std::numeric_limits<double>::infinity()");
    check_exception<std::invalid_argument>(
        [] { arithmetic::log(std::numeric_limits<double>::quiet_NaN(), 2); },
        "log: invalid std::numeric_limits<double>::quiet_NaN(), 2");
    check_exception<std::invalid_argument>(
        [] { arithmetic::log(2, std::numeric_limits<double>::quiet_NaN()); },
        "log: invalid 2, std::numeric_limits<double>::quiet_NaN()");
    check(std::is_same_v<decltype(arithmetic::log(8, 2)), double>,
          "log: return type 8, 2");
    check(std::is_same_v<decltype(arithmetic::log(8.0f, 2)), float>,
          "log: return type 8.0f, 2");
    check(std::is_same_v<decltype(arithmetic::log(8, 2.0)), double>,
          "log: return type 8, 2.0");
    check(std::is_same_v<decltype(arithmetic::log(8.0f, 2.0L)), long double>,
          "log: return type 8.0f, 2.0L");
    check(approx(arithmetic::log(8.0f, 2), 3, 1e-5L), "log: float numerical");

    // log2
    check(approx(arithmetic::log2(1), std::log2(1)), "log2: 1");
    check(approx(arithmetic::log2(2), std::log2(2)), "log2: 2");
    check(approx(arithmetic::log2(8), std::log2(8)), "log2: 8");
    check(approx(arithmetic::log2(0.5), std::log2(0.5)), "log2: 0.5");
    check(approx(arithmetic::log2(0.1), std::log2(0.1)), "log2: 0.1");
    check(approx(arithmetic::log2(1e100), std::log2(1e100)), "log2: 1e100");
    check(approx(arithmetic::log2(1e-100), std::log2(1e-100)), "log2: 1e-100");
    check(std::is_same_v<decltype(arithmetic::log2(2)), double>,
          "log2: double return from 2");
    check(std::is_same_v<decltype(arithmetic::log2(2.0f)), float>,
          "log2: float return from 2.0f");
    check(std::is_same_v<decltype(arithmetic::log2(2.0)), double>,
          "log2: double return from 2.0");
    check(std::is_same_v<decltype(arithmetic::log2(2.0L)), long double>,
          "log2: long double return from 2.0L");
    check(approx(arithmetic::log2(1.25f), std::log2(1.25f), 1e-5L),
          "log2: numerical 1.25f");
    check(approx(arithmetic::log2(1.25L), std::log2(1.25L), 1e-12L),
          "log2: numerical 1.25L");
    check_exception<std::domain_error>([] { arithmetic::log2(0); },
                                       "log2: invalid 0");
    check_exception<std::domain_error>([] { arithmetic::log2(-1); },
                                       "log2: invalid -1");
    check_exception<std::invalid_argument>(
        [] { arithmetic::log2(std::numeric_limits<double>::infinity()); },
        "log2: invalid std::numeric_limits<double>::infinity()");
    check_exception<std::domain_error>(
        [] { arithmetic::log2(-std::numeric_limits<double>::infinity()); },
        "log2: invalid -std::numeric_limits<double>::infinity()");
    check_exception<std::invalid_argument>(
        [] { arithmetic::log2(std::numeric_limits<double>::quiet_NaN()); },
        "log2: invalid std::numeric_limits<double>::quiet_NaN()");

    // log10
    check(approx(arithmetic::log10(1), std::log10(1)), "log10: 1");
    check(approx(arithmetic::log10(2), std::log10(2)), "log10: 2");
    check(approx(arithmetic::log10(8), std::log10(8)), "log10: 8");
    check(approx(arithmetic::log10(0.5), std::log10(0.5)), "log10: 0.5");
    check(approx(arithmetic::log10(0.1), std::log10(0.1)), "log10: 0.1");
    check(approx(arithmetic::log10(1e100), std::log10(1e100)), "log10: 1e100");
    check(approx(arithmetic::log10(1e-100), std::log10(1e-100)),
          "log10: 1e-100");
    check(std::is_same_v<decltype(arithmetic::log10(2)), double>,
          "log10: double return from 2");
    check(std::is_same_v<decltype(arithmetic::log10(2.0f)), float>,
          "log10: float return from 2.0f");
    check(std::is_same_v<decltype(arithmetic::log10(2.0)), double>,
          "log10: double return from 2.0");
    check(std::is_same_v<decltype(arithmetic::log10(2.0L)), long double>,
          "log10: long double return from 2.0L");
    check(approx(arithmetic::log10(1.25f), std::log10(1.25f), 1e-5L),
          "log10: numerical 1.25f");
    check(approx(arithmetic::log10(1.25L), std::log10(1.25L), 1e-12L),
          "log10: numerical 1.25L");
    check_exception<std::domain_error>([] { arithmetic::log10(0); },
                                       "log10: invalid 0");
    check_exception<std::domain_error>([] { arithmetic::log10(-1); },
                                       "log10: invalid -1");
    check_exception<std::invalid_argument>(
        [] { arithmetic::log10(std::numeric_limits<double>::infinity()); },
        "log10: invalid std::numeric_limits<double>::infinity()");
    check_exception<std::domain_error>(
        [] { arithmetic::log10(-std::numeric_limits<double>::infinity()); },
        "log10: invalid -std::numeric_limits<double>::infinity()");
    check_exception<std::invalid_argument>(
        [] { arithmetic::log10(std::numeric_limits<double>::quiet_NaN()); },
        "log10: invalid std::numeric_limits<double>::quiet_NaN()");

    // exp2
    check(approx(arithmetic::exp2(0), std::exp2(0)), "exp2: 0");
    check(approx(arithmetic::exp2(1), std::exp2(1)), "exp2: 1");
    check(approx(arithmetic::exp2(3), std::exp2(3)), "exp2: 3");
    check(approx(arithmetic::exp2(-2), std::exp2(-2)), "exp2: -2");
    check(approx(arithmetic::exp2(0.5), std::exp2(0.5)), "exp2: 0.5");
    check(approx(arithmetic::exp2(-0.5), std::exp2(-0.5)), "exp2: -0.5");
    check(approx(arithmetic::exp2(5), std::exp2(5)), "exp2: 5");
    check(std::is_same_v<decltype(arithmetic::exp2(2)), double>,
          "exp2: double return from 2");
    check(std::is_same_v<decltype(arithmetic::exp2(2.0f)), float>,
          "exp2: float return from 2.0f");
    check(std::is_same_v<decltype(arithmetic::exp2(2.0)), double>,
          "exp2: double return from 2.0");
    check(std::is_same_v<decltype(arithmetic::exp2(2.0L)), long double>,
          "exp2: long double return from 2.0L");
    check(approx(arithmetic::exp2(1.25f), std::exp2(1.25f), 1e-5L),
          "exp2: numerical 1.25f");
    check(approx(arithmetic::exp2(1.25L), std::exp2(1.25L), 1e-12L),
          "exp2: numerical 1.25L");

    check(arithmetic::exp2(double_subnormal_exponent) ==
              std::numeric_limits<double>::denorm_min(),
          "exp2: minimum subnormal result");
    check_exception<std::domain_error>(
        [] { arithmetic::exp2(std::numeric_limits<double>::infinity()); },
        "exp2: non-finite input");

    // exp10
    check(approx(arithmetic::exp10(0), std::pow(10.0, 0)), "exp10: 0");
    check(approx(arithmetic::exp10(1), std::pow(10.0, 1)), "exp10: 1");
    check(approx(arithmetic::exp10(3), std::pow(10.0, 3)), "exp10: 3");
    check(approx(arithmetic::exp10(-2), std::pow(10.0, -2)), "exp10: -2");
    check(approx(arithmetic::exp10(0.5), std::pow(10.0, 0.5)), "exp10: 0.5");
    check(approx(arithmetic::exp10(-0.5), std::pow(10.0, -0.5)), "exp10: -0.5");
    check(approx(arithmetic::exp10(5), std::pow(10.0, 5)), "exp10: 5");
    check(std::is_same_v<decltype(arithmetic::exp10(2)), double>,
          "exp10: double return from 2");
    check(std::is_same_v<decltype(arithmetic::exp10(2.0f)), float>,
          "exp10: float return from 2.0f");
    check(std::is_same_v<decltype(arithmetic::exp10(2.0)), double>,
          "exp10: double return from 2.0");
    check(std::is_same_v<decltype(arithmetic::exp10(2.0L)), long double>,
          "exp10: long double return from 2.0L");
    check(approx(arithmetic::exp10(1.25f), std::pow(10.0L, 1.25f), 1e-5L),
          "exp10: numerical 1.25f");
    check(approx(arithmetic::exp10(1.25L), std::pow(10.0L, 1.25L), 1e-12L),
          "exp10: numerical 1.25L");

    check(std::isinf(arithmetic::exp10(std::numeric_limits<double>::max())),
          "exp10: huge finite positive input");
    check(arithmetic::exp10(-std::numeric_limits<double>::max()) == 0,
          "exp10: huge finite negative input");
    check_exception<std::domain_error>(
        [] { arithmetic::exp10(std::numeric_limits<double>::quiet_NaN()); },
        "exp10: non-finite input");

    // Inverse relationships
    check(approx(arithmetic::log2(arithmetic::exp2(2.5)), 2.5),
          "log2: inverse of exp2");
    check(approx(arithmetic::log10(arithmetic::exp10(2.5)), 2.5),
          "log10: inverse of exp10");

    std::cout << "\n--- roots ---\n";

    // nth_root: positive radicands
    check(approx(arithmetic::nth_root(16, 2), 4), "nth_root: square root");

    check(approx(arithmetic::nth_root(27, 3), 3), "nth_root: cube root");

    check(approx(arithmetic::nth_root(81, 4), 3), "nth_root: fourth root");

    check(approx(arithmetic::nth_root(32, 5), 2), "nth_root: fifth root");

    check(approx(arithmetic::nth_root(1024, 10), 2), "nth_root: tenth root");

    check(approx(arithmetic::nth_root(0.25, 2), 0.5),
          "nth_root: fractional radicand");

    check(approx(arithmetic::nth_root(7.5, 3), std::cbrt(7.5)),
          "nth_root: non-perfect root");

    // nth_root: negative radicands
    check(approx(arithmetic::nth_root(-27, 3), -3),
          "nth_root: negative cube root");

    check(approx(arithmetic::nth_root(-32, 5), -2),
          "nth_root: negative fifth root");

    check(approx(arithmetic::nth_root(-0.125, 3), -0.5),
          "nth_root: negative fractional radicand");

    // nth_root: negative indices
    check(approx(arithmetic::nth_root(16, -2), 0.25),
          "nth_root: negative even index");

    check(approx(arithmetic::nth_root(8, -3), 0.5),
          "nth_root: negative odd index");

    check(approx(arithmetic::nth_root(-8, -3), -0.5),
          "nth_root: negative radicand negative odd index");

    check(approx(arithmetic::nth_root(0.25, -2), 2),
          "nth_root: fractional radicand negative index");

    check(approx(arithmetic::nth_root(-32, -5), -0.5),
          "nth_root: negative fifth reciprocal root");

    // nth_root: special cases
    check(arithmetic::nth_root(0, 2) == 0, "nth_root: zero radicand");

    check(arithmetic::nth_root(0, 3) == 0, "nth_root: zero odd root");

    check(approx(arithmetic::nth_root(1, 100), 1), "nth_root: unit radicand");

    check(approx(arithmetic::nth_root(-1, 101), -1),
          "nth_root: negative unit radicand");

    check(approx(arithmetic::nth_root(7.5, 1), 7.5), "nth_root: index one");

    check(approx(arithmetic::nth_root(-7.5, 1), -7.5),
          "nth_root: negative radicand index one");

    check(approx(arithmetic::nth_root(4, -1), 0.25), "nth_root: reciprocal");

    check(approx(arithmetic::nth_root(-4, -1), -0.25),
          "nth_root: negative reciprocal");

    // nth_root: invalid domains
    check_exception<std::domain_error>([] { arithmetic::nth_root(4, 0); },
                                       "nth_root: zero index");

    check_exception<std::domain_error>([] { arithmetic::nth_root(0, 0); },
                                       "nth_root: zero radicand zero index");

    check_exception<std::domain_error>(
        [] { arithmetic::nth_root(-16, 2); },
        "nth_root: negative radicand even index");

    check_exception<std::domain_error>(
        [] { arithmetic::nth_root(-16, -2); },
        "nth_root: negative radicand negative even index");

    check_exception<std::domain_error>(
        [] { arithmetic::nth_root(0, -2); },
        "nth_root: zero radicand negative index");

    // nth_root: non-finite inputs
    check_exception<std::domain_error>(
        [] {
            arithmetic::nth_root(std::numeric_limits<double>::infinity(), 2);
        },
        "nth_root: positive infinity");

    check_exception<std::domain_error>(
        [] {
            arithmetic::nth_root(-std::numeric_limits<double>::infinity(), 3);
        },
        "nth_root: negative infinity");

    check_exception<std::domain_error>(
        [] {
            arithmetic::nth_root(std::numeric_limits<double>::quiet_NaN(), 2);
        },
        "nth_root: NaN");

    // nth_root: template return types
    check(std::is_same_v<decltype(arithmetic::nth_root(16, 2)), double>,
          "nth_root: integer return type");

    check(std::is_same_v<decltype(arithmetic::nth_root(16.0f, 2)), float>,
          "nth_root: float return type");

    check(std::is_same_v<decltype(arithmetic::nth_root(16.0, 2)), double>,
          "nth_root: double return type");

    check(std::is_same_v<decltype(arithmetic::nth_root(16.0L, 2)), long double>,
          "nth_root: long double return type");

    // nth_root: floating-point accuracy
    check(approx(arithmetic::nth_root(32.0f, 5), 2, 1e-5L),
          "nth_root: float accuracy");

    check(approx(arithmetic::nth_root(32.0L, 5), 2),
          "nth_root: long double accuracy");

    // sqrt: numerical accuracy
    check(approx(arithmetic::sqrt(16), 4), "sqrt: perfect square");

    check(approx(arithmetic::sqrt(2), std::sqrt(2.0)), "sqrt: irrational root");

    check(arithmetic::sqrt(0) == 0, "sqrt: zero");

    check(approx(arithmetic::sqrt(1), 1), "sqrt: one");

    check(approx(arithmetic::sqrt(0.25), 0.5), "sqrt: fractional radicand");

    check(approx(arithmetic::sqrt(2.5), std::sqrt(2.5)),
          "sqrt: decimal radicand");

    check(approx(arithmetic::sqrt(10000), 100), "sqrt: large perfect square");

    // sqrt: invalid domains
    check_exception<std::domain_error>([] { arithmetic::sqrt(-1); },
                                       "sqrt: negative radicand");

    check_exception<std::domain_error>([] { arithmetic::sqrt(-0.25); },
                                       "sqrt: negative fractional radicand");

    check_exception<std::domain_error>(
        [] { arithmetic::sqrt(std::numeric_limits<double>::infinity()); },
        "sqrt: positive infinity");

    check_exception<std::domain_error>(
        [] { arithmetic::sqrt(-std::numeric_limits<double>::infinity()); },
        "sqrt: negative infinity");

    check_exception<std::domain_error>(
        [] { arithmetic::sqrt(std::numeric_limits<double>::quiet_NaN()); },
        "sqrt: NaN");

    // sqrt: template return types
    check(std::is_same_v<decltype(arithmetic::sqrt(16)), double>,
          "sqrt: integer return type");

    check(std::is_same_v<decltype(arithmetic::sqrt(16.0f)), float>,
          "sqrt: float return type");

    check(std::is_same_v<decltype(arithmetic::sqrt(16.0)), double>,
          "sqrt: double return type");

    check(std::is_same_v<decltype(arithmetic::sqrt(16.0L)), long double>,
          "sqrt: long double return type");

    // sqrt: floating-point accuracy
    check(approx(arithmetic::sqrt(2.0f), std::sqrt(2.0f), 1e-5L),
          "sqrt: float accuracy");

    check(approx(arithmetic::sqrt(2.0L), std::sqrt(2.0L)),
          "sqrt: long double accuracy");

    // cbrt: numerical accuracy
    check(approx(arithmetic::cbrt(27), 3), "cbrt: perfect cube");

    check(approx(arithmetic::cbrt(-27), -3), "cbrt: negative perfect cube");

    check(approx(arithmetic::cbrt(2), std::cbrt(2.0)), "cbrt: irrational root");

    check(approx(arithmetic::cbrt(-2), std::cbrt(-2.0)),
          "cbrt: negative irrational root");

    check(arithmetic::cbrt(0) == 0, "cbrt: zero");

    check(approx(arithmetic::cbrt(1), 1), "cbrt: one");

    check(approx(arithmetic::cbrt(-1), -1), "cbrt: negative one");

    check(approx(arithmetic::cbrt(0.125), 0.5), "cbrt: fractional radicand");

    check(approx(arithmetic::cbrt(-0.125), -0.5),
          "cbrt: negative fractional radicand");

    check(approx(arithmetic::cbrt(1000000), 100), "cbrt: large perfect cube");

    // cbrt: non-finite inputs
    check_exception<std::domain_error>(
        [] { arithmetic::cbrt(std::numeric_limits<double>::infinity()); },
        "cbrt: positive infinity");

    check_exception<std::domain_error>(
        [] { arithmetic::cbrt(-std::numeric_limits<double>::infinity()); },
        "cbrt: negative infinity");

    check_exception<std::domain_error>(
        [] { arithmetic::cbrt(std::numeric_limits<double>::quiet_NaN()); },
        "cbrt: NaN");

    // cbrt: template return types
    check(std::is_same_v<decltype(arithmetic::cbrt(27)), double>,
          "cbrt: integer return type");

    check(std::is_same_v<decltype(arithmetic::cbrt(27.0f)), float>,
          "cbrt: float return type");

    check(std::is_same_v<decltype(arithmetic::cbrt(27.0)), double>,
          "cbrt: double return type");

    check(std::is_same_v<decltype(arithmetic::cbrt(27.0L)), long double>,
          "cbrt: long double return type");

    // cbrt: floating-point accuracy
    check(approx(arithmetic::cbrt(2.0f), std::cbrt(2.0f), 1e-5L),
          "cbrt: float accuracy");

    check(approx(arithmetic::cbrt(2.0L), std::cbrt(2.0L)),
          "cbrt: long double accuracy");

    // Roots: mathematical identities
    check(approx(arithmetic::square(arithmetic::sqrt(7.5)), 7.5),
          "roots: square of square root");

    check(approx(arithmetic::cube(arithmetic::cbrt(-7.5)), -7.5),
          "roots: cube of cube root");

    check(approx(arithmetic::sqrt(arithmetic::square(-5)), 5),
          "roots: square root of square");

    check(approx(arithmetic::cbrt(arithmetic::cube(-5)), -5),
          "roots: cube root of cube");

    check(approx(arithmetic::power(arithmetic::nth_root(32, 5), 5), 32),
          "roots: inverse of integer power");

    check(approx(arithmetic::nth_root(16, 2) * arithmetic::nth_root(16, -2), 1),
          "roots: reciprocal root identity");

    check(approx(arithmetic::sqrt(7.5), arithmetic::nth_root(7.5, 2)),
          "roots: sqrt consistency");

    check(approx(arithmetic::cbrt(-7.5), arithmetic::nth_root(-7.5, 3)),
          "roots: cbrt consistency");

    // -------------------- trunc --------------------

    check(arithmetic::trunc(3.7) == 3.0, "trunc positive");
    check(arithmetic::trunc(-3.7) == -3.0, "trunc negative");
    check(arithmetic::trunc(3.0) == 3.0, "trunc positive whole");
    check(arithmetic::trunc(-3.0) == -3.0, "trunc negative whole");
    check(arithmetic::trunc(0.0) == 0.0, "trunc zero");
    check(arithmetic::trunc(0.9) == 0.0, "trunc positive fraction");
    check(arithmetic::trunc(-0.9) == 0.0, "trunc negative fraction");

    check(arithmetic::trunc(7) == 7, "trunc positive integer");
    check(arithmetic::trunc(-7) == -7, "trunc negative integer");
    check(arithmetic::trunc(7u) == 7u, "trunc unsigned integer");

    check(arithmetic::trunc(3.75f) == 3.0f, "trunc float");
    check(arithmetic::trunc(-3.75L) == -3.0L, "trunc long double");

    check(arithmetic::trunc(1000000000000.75) == 1000000000000.0,
          "trunc large positive");
    check(arithmetic::trunc(-1000000000000.75) == -1000000000000.0,
          "trunc large negative");

    check(arithmetic::trunc(std::numeric_limits<long long>::min()) ==
              std::numeric_limits<long long>::min(),
          "trunc minimum signed integer");

    check(arithmetic::trunc(std::numeric_limits<unsigned long long>::max()) ==
              std::numeric_limits<unsigned long long>::max(),
          "trunc maximum unsigned integer");

    check(arithmetic::trunc(3.999999) == 3.0, "trunc near upper integer");
    check(arithmetic::trunc(-3.999999) == -3.0, "trunc near lower integer");

    // -------------------- floor --------------------

    check(arithmetic::floor(3.7) == 3.0, "floor positive");
    check(arithmetic::floor(-3.7) == -4.0, "floor negative");
    check(arithmetic::floor(3.0) == 3.0, "floor positive whole");
    check(arithmetic::floor(-3.0) == -3.0, "floor negative whole");
    check(arithmetic::floor(0.0) == 0.0, "floor zero");

    check(arithmetic::floor(0.9) == 0.0, "floor positive fraction");
    check(arithmetic::floor(-0.9) == -1.0, "floor negative fraction");

    check(arithmetic::floor(7) == 7, "floor positive integer");
    check(arithmetic::floor(-7) == -7, "floor negative integer");
    check(arithmetic::floor(7u) == 7u, "floor unsigned integer");

    check(arithmetic::floor(3.75f) == 3.0f, "floor float");
    check(arithmetic::floor(-3.75L) == -4.0L, "floor long double");

    check(arithmetic::floor(1000000000000.75) == 1000000000000.0,
          "floor large positive");
    check(arithmetic::floor(-1000000000000.75) == -1000000000001.0,
          "floor large negative");

    check(arithmetic::floor(-3.000001) == -4.0,
          "floor immediately below integer");

    // -------------------- ceil --------------------

    check(arithmetic::ceil(3.7) == 4.0, "ceil positive");
    check(arithmetic::ceil(-3.7) == -3.0, "ceil negative");
    check(arithmetic::ceil(3.0) == 3.0, "ceil positive whole");
    check(arithmetic::ceil(-3.0) == -3.0, "ceil negative whole");
    check(arithmetic::ceil(0.0) == 0.0, "ceil zero");

    check(arithmetic::ceil(0.9) == 1.0, "ceil positive fraction");
    check(arithmetic::ceil(-0.9) == 0.0, "ceil negative fraction");

    check(arithmetic::ceil(7) == 7, "ceil positive integer");
    check(arithmetic::ceil(-7) == -7, "ceil negative integer");
    check(arithmetic::ceil(7u) == 7u, "ceil unsigned integer");

    check(arithmetic::ceil(3.75f) == 4.0f, "ceil float");
    check(arithmetic::ceil(-3.75L) == -3.0L, "ceil long double");

    check(arithmetic::ceil(1000000000000.75) == 1000000000001.0,
          "ceil large positive");
    check(arithmetic::ceil(-1000000000000.75) == -1000000000000.0,
          "ceil large negative");

    check(arithmetic::ceil(3.000001) == 4.0, "ceil immediately above integer");

    // -------------------- round --------------------

    check(arithmetic::round(3.2) == 3.0, "round positive down");
    check(arithmetic::round(3.7) == 4.0, "round positive up");
    check(arithmetic::round(-3.2) == -3.0, "round negative towards zero");
    check(arithmetic::round(-3.7) == -4.0, "round negative away from zero");

    check(arithmetic::round(3.5) == 4.0, "round positive tie");
    check(arithmetic::round(-3.5) == -4.0, "round negative tie");

    check(arithmetic::round(0.5) == 1.0, "round positive half");
    check(arithmetic::round(-0.5) == -1.0, "round negative half");

    check(arithmetic::round(0.7) == 1.0, "round positive subunit");
    check(arithmetic::round(-0.7) == -1.0, "round negative subunit");

    check(arithmetic::round(0.2) == 0.0, "round small positive");
    check(arithmetic::round(-0.2) == 0.0, "round small negative");

    check(arithmetic::round(0.0) == 0.0, "round zero");
    check(arithmetic::round(3.0) == 3.0, "round positive whole");
    check(arithmetic::round(-3.0) == -3.0, "round negative whole");

    check(arithmetic::round(7) == 7, "round integer");
    check(arithmetic::round(7u) == 7u, "round unsigned integer");

    check(arithmetic::round(3.5f) == 4.0f, "round float tie");
    check(arithmetic::round(-3.5L) == -4.0L, "round long double tie");

    check(arithmetic::round(3.499999) == 3.0, "round below tie");
    check(arithmetic::round(3.500001) == 4.0, "round above tie");

    check(arithmetic::round(-1000000000000.5) == -1000000000001.0,
          "round large negative tie");

    // -------------------- box --------------------

    check(arithmetic::box(3.7) == 3.0, "box positive");
    check(arithmetic::box(-3.7) == -4.0, "box negative");
    check(arithmetic::box(-3.0) == -3.0, "box negative whole");
    check(arithmetic::box(0.0) == 0.0, "box zero");

    check(arithmetic::box(0.5) == 0.0, "box positive fraction");
    check(arithmetic::box(-0.5) == -1.0, "box negative fraction");

    check(arithmetic::box(7) == 7, "box integer");
    check(arithmetic::box(-3.75L) == -4.0L, "box long double");

    // -------------------- frac --------------------

    check(approx(arithmetic::frac(3.75), 0.75), "frac positive");
    check(approx(arithmetic::frac(-3.75), 0.25), "frac negative");

    check(approx(arithmetic::frac(0.25), 0.25), "frac positive subunit");
    check(approx(arithmetic::frac(-0.25), 0.75), "frac negative subunit");

    check(arithmetic::frac(3.0) == 0.0, "frac positive whole");
    check(arithmetic::frac(-3.0) == 0.0, "frac negative whole");
    check(arithmetic::frac(0.0) == 0.0, "frac zero");

    check(arithmetic::frac(7) == 0, "frac positive integer");
    check(arithmetic::frac(-7) == 0, "frac negative integer");
    check(arithmetic::frac(7u) == 0u, "frac unsigned integer");

    check(approx(arithmetic::frac(3.75f), 0.75f), "frac float");
    check(approx(arithmetic::frac(-3.75L), 0.25L), "frac long double");

    // -------------------- rounding return types --------------------

    check((std::is_same_v<decltype(arithmetic::trunc(3.7f)), float>),
          "trunc float return type");

    check((std::is_same_v<decltype(arithmetic::trunc(3)), int>),
          "trunc integer return type");

    check((std::is_same_v<decltype(arithmetic::floor(3.7)), double>),
          "floor double return type");

    check((std::is_same_v<decltype(arithmetic::floor(3.7L)), long double>),
          "floor long double return type");

    check((std::is_same_v<decltype(arithmetic::ceil(3.7f)), float>),
          "ceil float return type");

    check((std::is_same_v<decltype(arithmetic::ceil(3u)), unsigned int>),
          "ceil unsigned return type");

    check((std::is_same_v<decltype(arithmetic::round(3.7)), double>),
          "round double return type");

    check((std::is_same_v<decltype(arithmetic::round(3.7L)), long double>),
          "round long double return type");

    check((std::is_same_v<decltype(arithmetic::box(3.7f)), float>),
          "box float return type");

    check((std::is_same_v<decltype(arithmetic::box(3)), int>),
          "box integer return type");

    check((std::is_same_v<decltype(arithmetic::frac(3.7)), double>),
          "frac double return type");

    check((std::is_same_v<decltype(arithmetic::frac(3)), int>),
          "frac integer return type");

    // -------------------- rounding exceptions --------------------

    const double rounding_nan = std::numeric_limits<double>::quiet_NaN();

    const double rounding_inf = std::numeric_limits<double>::infinity();

    const double rounding_max = std::numeric_limits<double>::max();

    check_exception<std::domain_error>([&] { arithmetic::trunc(rounding_nan); },
                                       "trunc NaN");

    check_exception<std::domain_error>([&] { arithmetic::trunc(rounding_inf); },
                                       "trunc positive infinity");

    check_exception<std::domain_error>(
        [&] { arithmetic::trunc(-rounding_inf); }, "trunc negative infinity");

    check_exception<std::overflow_error>(
        [&] { arithmetic::trunc(rounding_max); }, "trunc positive overflow");

    check_exception<std::overflow_error>(
        [&] { arithmetic::trunc(-rounding_max); }, "trunc negative overflow");

    check_exception<std::domain_error>([&] { arithmetic::floor(rounding_nan); },
                                       "floor NaN");

    check_exception<std::overflow_error>(
        [&] { arithmetic::floor(rounding_max); }, "floor overflow");

    check_exception<std::domain_error>([&] { arithmetic::ceil(rounding_inf); },
                                       "ceil infinity");

    check_exception<std::overflow_error>(
        [&] { arithmetic::ceil(-rounding_max); }, "ceil overflow");

    check_exception<std::domain_error>([&] { arithmetic::round(rounding_nan); },
                                       "round NaN");

    check_exception<std::domain_error>([&] { arithmetic::box(-rounding_inf); },
                                       "box negative infinity");

    check_exception<std::overflow_error>(
        [&] { arithmetic::frac(rounding_max); }, "frac overflow");

    // -------------------- rounding identities --------------------

    bool rounding_reference_match = true;
    bool rounding_bounds_valid = true;
    bool rounding_symmetry_valid = true;
    bool rounding_frac_valid = true;
    bool rounding_reconstruction_valid = true;
    bool rounding_idempotence_valid = true;

    for (int i = -1000; i <= 1000; i++) {
        double x = static_cast<double>(i) / 8.0;

        double t = arithmetic::trunc(x);
        double f = arithmetic::floor(x);
        double c = arithmetic::ceil(x);
        double r = arithmetic::round(x);
        double b = arithmetic::box(x);
        double p = arithmetic::frac(x);

        rounding_reference_match &= t == std::trunc(x) && f == std::floor(x) &&
                                    c == std::ceil(x) && r == std::round(x) &&
                                    b == std::floor(x) &&
                                    approx(p, x - std::floor(x));

        rounding_bounds_valid &= f <= x && x <= c && c - f <= 1.0;

        rounding_symmetry_valid &=
            arithmetic::floor(-x) == -c && arithmetic::ceil(-x) == -f &&
            arithmetic::trunc(-x) == -t && arithmetic::round(-x) == -r;

        rounding_frac_valid &= p >= 0.0 && p < 1.0;

        rounding_reconstruction_valid &= approx(f + p, x);

        rounding_idempotence_valid &=
            arithmetic::trunc(t) == t && arithmetic::floor(f) == f &&
            arithmetic::ceil(c) == c && arithmetic::round(r) == r &&
            arithmetic::box(b) == b && arithmetic::frac(p) == p;
    }

    check(rounding_reference_match, "rounding standard library comparison");

    check(rounding_bounds_valid, "rounding floor and ceil bounds");

    check(rounding_symmetry_valid, "rounding symmetry identities");

    check(rounding_frac_valid, "rounding fractional part range");

    check(rounding_reconstruction_valid, "rounding fractional reconstruction");

    check(rounding_idempotence_valid, "rounding idempotence");

    // -------------------- rounding boundaries --------------------

    const double below_half = std::nextafter(0.5, 0.0);
    const double above_half = std::nextafter(0.5, 1.0);

    const double below_one = std::nextafter(1.0, 0.0);
    const double above_one = std::nextafter(1.0, 2.0);

    const double tiny = std::numeric_limits<double>::min();

    // Halfway boundaries: 6

    check(arithmetic::round(below_half) == 0.0,
          "round immediately below positive half");

    check(arithmetic::round(above_half) == 1.0,
          "round immediately above positive half");

    check(arithmetic::round(-below_half) == 0.0,
          "round immediately above negative half");

    check(arithmetic::round(-above_half) == -1.0,
          "round immediately below negative half");

    check(arithmetic::round(1.5) == 2.0, "round positive odd half");

    check(arithmetic::round(-1.5) == -2.0, "round negative odd half");

    // Integer boundaries: 8

    check(arithmetic::floor(below_one) == 0.0, "floor immediately below one");

    check(arithmetic::floor(above_one) == 1.0, "floor immediately above one");

    check(arithmetic::ceil(below_one) == 1.0, "ceil immediately below one");

    check(arithmetic::ceil(above_one) == 2.0, "ceil immediately above one");

    check(arithmetic::trunc(below_one) == 0.0, "trunc immediately below one");

    check(arithmetic::trunc(above_one) == 1.0, "trunc immediately above one");

    check(arithmetic::floor(-above_one) == -2.0,
          "floor immediately below negative one");

    check(arithmetic::ceil(-below_one) == 0.0,
          "ceil immediately above negative one");

    // Very small floating-point values: 8

    check(arithmetic::trunc(tiny) == 0.0, "trunc tiny positive");

    check(arithmetic::trunc(-tiny) == 0.0, "trunc tiny negative");

    check(arithmetic::floor(tiny) == 0.0, "floor tiny positive");

    check(arithmetic::floor(-tiny) == -1.0, "floor tiny negative");

    check(arithmetic::ceil(tiny) == 1.0, "ceil tiny positive");

    check(arithmetic::ceil(-tiny) == 0.0, "ceil tiny negative");

    check(arithmetic::round(tiny) == 0.0, "round tiny positive");

    check(arithmetic::round(-tiny) == 0.0, "round tiny negative");

    // Integral limits: 6

    const auto rounding_ll_min = std::numeric_limits<long long>::min();

    const auto rounding_ull_max =
        std::numeric_limits<unsigned long long>::max();

    check(arithmetic::floor(rounding_ll_min) == rounding_ll_min,
          "floor minimum signed integer");

    check(arithmetic::ceil(rounding_ull_max) == rounding_ull_max,
          "ceil maximum unsigned integer");

    check(arithmetic::round(rounding_ll_min) == rounding_ll_min,
          "round minimum signed integer");

    check(arithmetic::round(rounding_ull_max) == rounding_ull_max,
          "round maximum unsigned integer");

    check(arithmetic::box(rounding_ll_min) == rounding_ll_min,
          "box minimum signed integer");

    check(arithmetic::frac(rounding_ull_max) == 0ULL,
          "frac maximum unsigned integer");

    // Fractional precision: 2

    check(arithmetic::frac(tiny) == tiny, "frac tiny positive");

    check(arithmetic::frac(-tiny) == 1.0,
          "frac tiny negative documented precision limitation");

    // -------------------- min --------------------

    // Basic comparisons: 10

    check(arithmetic::min(3, 7) == 3, "min ascending integers");

    check(arithmetic::min(7, 3) == 3, "min descending integers");

    check(arithmetic::min(5, 5) == 5, "min equal integers");

    check(arithmetic::min(-3, -7) == -7, "min negative integers");

    check(arithmetic::min(-7, -3) == -7, "min reversed negative integers");

    check(arithmetic::min(-5, 3) == -5, "min opposite signs");

    check(arithmetic::min(3, -5) == -5, "min reversed opposite signs");

    check(arithmetic::min(0, 5) == 0, "min zero and positive");

    check(arithmetic::min(0, -5) == -5, "min zero and negative");

    check(arithmetic::min(0, 0) == 0, "min both zero");

    // Floating-point comparisons: 6

    check(arithmetic::min(3.5, 7.2) == 3.5, "min double");

    check(arithmetic::min(-3.5, -7.2) == -7.2, "min negative double");

    check(arithmetic::min(3.5f, 7.25f) == 3.5f, "min float");

    check(arithmetic::min(3.5L, 7.25L) == 3.5L, "min long double");

    check(arithmetic::min(3, 2.5) == 2.5, "min mixed integer double");

    check(arithmetic::min(2.5f, 3.0L) == 2.5L, "min mixed float long double");

    // Mixed signed and unsigned: 10

    check(arithmetic::min(-5, 3u) == -5, "min signed negative and unsigned");

    check(arithmetic::min(3u, -5) == -5, "min unsigned and signed negative");

    check(arithmetic::min(5, 3u) == 3, "min signed positive and unsigned");

    check(arithmetic::min(3u, 5) == 3, "min unsigned and signed positive");

    check(arithmetic::min(-1, 0u) == -1,
          "min signed negative and unsigned zero");

    check(arithmetic::min(0u, -1) == -1,
          "min unsigned zero and signed negative");

    check(arithmetic::min(0, 5u) == 0, "min signed zero and unsigned");

    check(arithmetic::min(5u, 0) == 0, "min unsigned and signed zero");

    check(arithmetic::min(static_cast<short>(-5),
                          static_cast<unsigned short>(3)) == -5,
          "min mixed short types");

    check(arithmetic::min(-5LL, 3u) == -5, "min long long and unsigned int");

    // Numeric limits: 6

    const auto min_int_low = std::numeric_limits<int>::min();

    const auto min_int_high = std::numeric_limits<int>::max();

    const auto min_uint_high = std::numeric_limits<unsigned int>::max();

    check(arithmetic::min(min_int_low, min_int_high) == min_int_low,
          "min signed integer extremes");

    check(arithmetic::min(min_uint_high, 0u) == 0u,
          "min unsigned integer extremes");

    check(arithmetic::min(min_int_low, min_uint_high) == min_int_low,
          "min mixed integer extremes");

    check(arithmetic::min(min_uint_high, min_int_low) == min_int_low,
          "min reversed mixed integer extremes");

    check(arithmetic::min(min_int_high, min_uint_high) == min_int_high,
          "min signed and unsigned maximum");

    check(arithmetic::min(std::numeric_limits<double>::lowest(),
                          std::numeric_limits<double>::max()) ==
              std::numeric_limits<double>::lowest(),
          "min floating-point extremes");

    // Return types: 6

    check((std::is_same_v<decltype(arithmetic::min(3, 7)), int>),
          "min integer return type");

    check((std::is_same_v<decltype(arithmetic::min(3u, 7u)), unsigned int>),
          "min unsigned return type");

    check((std::is_same_v<decltype(arithmetic::min(3, 7.5)), double>),
          "min mixed double return type");

    check((std::is_same_v<decltype(arithmetic::min(3.0f, 7.0L)), long double>),
          "min long double return type");

    check((std::is_same_v<decltype(arithmetic::min(-3, 7u)),
                          mathlib::common_numeric_type_t<int, unsigned int>>),
          "min promoted return type");

    check((std::is_signed_v<decltype(arithmetic::min(-3, 7u))>),
          "min mixed integer signed return type");

    // Mathematical identities: 2

    bool min_commutativity = true;
    bool min_reference_match = true;

    for (int i = -100; i <= 100; i++) {
        for (int j = -100; j <= 100; j++) {
            min_commutativity &= arithmetic::min(i, j) == arithmetic::min(j, i);

            min_reference_match &= arithmetic::min(i, j) == std::min(i, j);
        }
    }

    check(min_commutativity, "min commutativity");
    check(min_reference_match, "min standard library comparison");

    // Variadic comparisons: 8

    check(arithmetic::min(-9, 3, 5) == -9,
          "min variadic extremum first");

    check(arithmetic::min(3, -9, 5) == -9,
          "min variadic extremum middle");

    check(arithmetic::min(3, 5, -9) == -9,
          "min variadic extremum last");

    check(arithmetic::min(-2, -9, -4) == -9,
          "min variadic negative integers");

    check(arithmetic::min(5, 5, 5, 5) == 5,
          "min variadic equal values");

    check(arithmetic::min(3, 5, 0, 3, 5, -9) == -9,
          "min variadic extremum at end of parameter pack");

    check(arithmetic::min(3, 5, 0, -9, 3, 5) == -9,
          "min variadic extremum inside parameter pack");

    check(arithmetic::min(3.5f, 7.25, -2.5L, 1) == -2.5L,
          "min variadic mixed floating-point types");

    // Variadic mixed signedness and global promotion: 5

    check(arithmetic::min(-5, 7u, 2) == -5,
          "min variadic signed and unsigned integers");

    check(arithmetic::min(7u, 2, -5) == -5,
          "min variadic reversed mixed signedness");

    check(arithmetic::min(-5, 7ULL, 2.5) == -5.0,
          "min variadic global promotion floating operand last");

    check(arithmetic::min(-5, 2.5, 7ULL) == -5.0,
          "min variadic global promotion floating operand middle");

    check(arithmetic::min(2.5, -5, 7ULL) == -5.0,
          "min variadic global promotion floating operand first");

    // Variadic numeric limits: 3

    check(arithmetic::min(min_int_low, min_uint_high, 0) ==
              min_int_low,
          "min variadic mixed integer extremes");

    check(arithmetic::min(min_uint_high, 1u, 0u) == 0u,
          "min variadic unsigned extremes");

    check(arithmetic::min(-std::numeric_limits<double>::infinity(),
                          0.0, std::numeric_limits<double>::infinity()) ==
              -std::numeric_limits<double>::infinity(),
          "min variadic infinity");

    // Variadic return types: 5

    check((std::is_same_v<decltype(arithmetic::min(3, 7, 2)), int>),
          "min variadic integer return type");

    check((std::is_same_v<decltype(arithmetic::min(3u, 7u, 2u, 1u)),
                          unsigned int>),
          "min variadic unsigned return type");

    check((std::is_same_v<decltype(arithmetic::min(3.0f, 7, 2.0L, 4.0)),
                          long double>),
          "min variadic long double return type");

    using min_variadic_type = decltype(arithmetic::min(-3, 7u, 2LL));

    check((std::is_integral_v<min_variadic_type> &&
           std::is_signed_v<min_variadic_type> &&
           std::numeric_limits<min_variadic_type>::digits >=
               std::numeric_limits<unsigned int>::digits &&
           std::numeric_limits<min_variadic_type>::digits >=
               std::numeric_limits<long long>::digits),
          "min variadic signed return type preserves integer ranges");

    check((std::is_same_v<decltype(arithmetic::min(-5, 7ULL, 2.5)), double> &&
           std::is_same_v<decltype(arithmetic::min(-5, 2.5, 7ULL)), double> &&
           std::is_same_v<decltype(arithmetic::min(2.5, -5, 7ULL)), double>),
          "min variadic global return type independent of operand order");

    // Variadic floating-point edge cases: 4

    const auto min_variadic_nan = std::numeric_limits<double>::quiet_NaN();

    check(arithmetic::min(1.0, min_variadic_nan, 2.0) == 2.0,
          "min variadic intermediate NaN follows operand order");

    check(std::isnan(arithmetic::min(1.0, 2.0, min_variadic_nan)),
          "min variadic final NaN");

    check(std::signbit(arithmetic::min(0.0, 0.0, -0.0)),
          "min variadic equal values return last negative zero");

    check(!std::signbit(arithmetic::min(-0.0, -0.0, 0.0)),
          "min variadic equal values return last positive zero");

    // Variadic mathematical identities: 2

    bool min_variadic_reference_match = true;
    bool min_variadic_permutation = true;

    for (int i = -10; i <= 10; i++) {
        for (int j = -10; j <= 10; j++) {
            for (int k = -10; k <= 10; k++) {
                const auto result = arithmetic::min(i, j, k);

                min_variadic_reference_match &=
                    result == std::min({i, j, k});

                min_variadic_permutation &=
                    result == arithmetic::min(i, k, j) &&
                    result == arithmetic::min(j, i, k) &&
                    result == arithmetic::min(j, k, i) &&
                    result == arithmetic::min(k, i, j) &&
                    result == arithmetic::min(k, j, i);
            }
        }
    }

    check(min_variadic_reference_match,
          "min variadic standard library comparison");

    check(min_variadic_permutation, "min variadic permutation invariance");

    // -------------------- max --------------------

    // Basic comparisons: 10

    check(arithmetic::max(3, 7) == 7, "max ascending integers");

    check(arithmetic::max(7, 3) == 7, "max descending integers");

    check(arithmetic::max(5, 5) == 5, "max equal integers");

    check(arithmetic::max(-3, -7) == -3, "max negative integers");

    check(arithmetic::max(-7, -3) == -3, "max reversed negative integers");

    check(arithmetic::max(-5, 3) == 3, "max opposite signs");

    check(arithmetic::max(3, -5) == 3, "max reversed opposite signs");

    check(arithmetic::max(0, 5) == 5, "max zero and positive");

    check(arithmetic::max(0, -5) == 0, "max zero and negative");

    check(arithmetic::max(0, 0) == 0, "max both zero");

    // Floating-point comparisons: 6

    check(arithmetic::max(3.5, 7.2) == 7.2, "max double");

    check(arithmetic::max(-3.5, -7.2) == -3.5, "max negative double");

    check(arithmetic::max(3.5f, 7.25f) == 7.25f, "max float");

    check(arithmetic::max(3.5L, 7.25L) == 7.25L, "max long double");

    check(arithmetic::max(3, 2.5) == 3.0, "max mixed integer double");

    check(arithmetic::max(2.5f, 3.0L) == 3.0L, "max mixed float long double");

    // Mixed signedness: 10

    check(arithmetic::max(-5, 3u) == 3, "max signed negative and unsigned");

    check(arithmetic::max(3u, -5) == 3, "max unsigned and signed negative");

    check(arithmetic::max(5, 3u) == 5, "max signed positive and unsigned");

    check(arithmetic::max(3u, 5) == 5, "max unsigned and signed positive");

    check(arithmetic::max(-1, 0u) == 0,
          "max signed negative and unsigned zero");

    check(arithmetic::max(0u, -1) == 0,
          "max unsigned zero and signed negative");

    check(arithmetic::max(0, 5u) == 5, "max signed zero and unsigned");

    check(arithmetic::max(5u, 0) == 5, "max unsigned and signed zero");

    check(arithmetic::max(static_cast<short>(-5),
                          static_cast<unsigned short>(3)) == 3,
          "max mixed short types");

    check(arithmetic::max(-5LL, 3u) == 3, "max long long and unsigned int");

    // Numeric limits: 6

    const auto max_int_low = std::numeric_limits<int>::min();

    const auto max_int_high = std::numeric_limits<int>::max();

    const auto max_uint_high = std::numeric_limits<unsigned int>::max();

    check(arithmetic::max(max_int_low, max_int_high) == max_int_high,
          "max signed integer extremes");

    check(arithmetic::max(max_uint_high, 0u) == max_uint_high,
          "max unsigned integer extremes");

    check(arithmetic::max(max_int_low, max_uint_high) == max_uint_high,
          "max mixed integer extremes");

    check(arithmetic::max(max_uint_high, max_int_low) == max_uint_high,
          "max reversed mixed integer extremes");

    check(arithmetic::max(max_int_high, max_uint_high) == max_uint_high,
          "max signed and unsigned maximum");

    check(arithmetic::max(std::numeric_limits<double>::lowest(),
                          std::numeric_limits<double>::max()) ==
              std::numeric_limits<double>::max(),
          "max floating-point extremes");

    // Return types: 6

    check((std::is_same_v<decltype(arithmetic::max(3, 7)), int>),
          "max integer return type");

    check((std::is_same_v<decltype(arithmetic::max(3u, 7u)), unsigned int>),
          "max unsigned return type");

    check((std::is_same_v<decltype(arithmetic::max(3, 7.5)), double>),
          "max mixed double return type");

    check((std::is_same_v<decltype(arithmetic::max(3.0f, 7.0L)), long double>),
          "max long double return type");

    check((std::is_same_v<decltype(arithmetic::max(-3, 7u)),
                          mathlib::common_numeric_type_t<int, unsigned int>>),
          "max promoted return type");

    check((std::is_signed_v<decltype(arithmetic::max(-3, 7u))>),
          "max mixed integer signed return type");

    // Mathematical identities: 2

    bool max_commutativity = true;
    bool max_reference_match = true;

    for (int i = -100; i <= 100; i++) {
        for (int j = -100; j <= 100; j++) {
            max_commutativity &= arithmetic::max(i, j) == arithmetic::max(j, i);

            max_reference_match &= arithmetic::max(i, j) == std::max(i, j);
        }
    }

    check(max_commutativity, "max commutativity");
    check(max_reference_match, "max standard library comparison");

    // Variadic comparisons: 8

    check(arithmetic::max(9, -3, -5) == 9,
          "max variadic extremum first");

    check(arithmetic::max(-3, 9, -5) == 9,
          "max variadic extremum middle");

    check(arithmetic::max(-3, -5, 9) == 9,
          "max variadic extremum last");

    check(arithmetic::max(-2, -9, -4) == -2,
          "max variadic negative integers");

    check(arithmetic::max(5, 5, 5, 5) == 5,
          "max variadic equal values");

    check(arithmetic::max(-3, -5, 0, -3, -5, 9) == 9,
          "max variadic extremum at end of parameter pack");

    check(arithmetic::max(-3, -5, 0, 9, -3, -5) == 9,
          "max variadic extremum inside parameter pack");

    check(arithmetic::max(3.5f, 7.25, -2.5L, 1) == 7.25L,
          "max variadic mixed floating-point types");

    // Variadic mixed signedness and global promotion: 5

    check(arithmetic::max(-5, 7u, 2) == 7,
          "max variadic signed and unsigned integers");

    check(arithmetic::max(7u, 2, -5) == 7,
          "max variadic reversed mixed signedness");

    check(arithmetic::max(-5, 7ULL, 2.5) == 7.0,
          "max variadic global promotion floating operand last");

    check(arithmetic::max(-5, 2.5, 7ULL) == 7.0,
          "max variadic global promotion floating operand middle");

    check(arithmetic::max(2.5, -5, 7ULL) == 7.0,
          "max variadic global promotion floating operand first");

    // Variadic numeric limits: 3

    check(arithmetic::max(max_int_low, max_uint_high, 0) ==
              max_uint_high,
          "max variadic mixed integer extremes");

    check(arithmetic::max(max_uint_high, 1u, 0u) == max_uint_high,
          "max variadic unsigned extremes");

    check(arithmetic::max(-std::numeric_limits<double>::infinity(),
                          0.0, std::numeric_limits<double>::infinity()) ==
              std::numeric_limits<double>::infinity(),
          "max variadic infinity");

    // Variadic return types: 5

    check((std::is_same_v<decltype(arithmetic::max(3, 7, 2)), int>),
          "max variadic integer return type");

    check((std::is_same_v<decltype(arithmetic::max(3u, 7u, 2u, 1u)),
                          unsigned int>),
          "max variadic unsigned return type");

    check((std::is_same_v<decltype(arithmetic::max(3.0f, 7, 2.0L, 4.0)),
                          long double>),
          "max variadic long double return type");

    using max_variadic_type = decltype(arithmetic::max(-3, 7u, 2LL));

    check((std::is_integral_v<max_variadic_type> &&
           std::is_signed_v<max_variadic_type> &&
           std::numeric_limits<max_variadic_type>::digits >=
               std::numeric_limits<unsigned int>::digits &&
           std::numeric_limits<max_variadic_type>::digits >=
               std::numeric_limits<long long>::digits),
          "max variadic signed return type preserves integer ranges");

    check((std::is_same_v<decltype(arithmetic::max(-5, 7ULL, 2.5)), double> &&
           std::is_same_v<decltype(arithmetic::max(-5, 2.5, 7ULL)), double> &&
           std::is_same_v<decltype(arithmetic::max(2.5, -5, 7ULL)), double>),
          "max variadic global return type independent of operand order");

    // Variadic floating-point edge cases: 4

    const auto max_variadic_nan = std::numeric_limits<double>::quiet_NaN();

    check(arithmetic::max(1.0, max_variadic_nan, 2.0) == 2.0,
          "max variadic intermediate NaN follows operand order");

    check(std::isnan(arithmetic::max(1.0, 2.0, max_variadic_nan)),
          "max variadic final NaN");

    check(std::signbit(arithmetic::max(0.0, 0.0, -0.0)),
          "max variadic equal values return last negative zero");

    check(!std::signbit(arithmetic::max(-0.0, -0.0, 0.0)),
          "max variadic equal values return last positive zero");

    // Variadic mathematical identities: 2

    bool max_variadic_reference_match = true;
    bool max_variadic_permutation = true;

    for (int i = -10; i <= 10; i++) {
        for (int j = -10; j <= 10; j++) {
            for (int k = -10; k <= 10; k++) {
                const auto result = arithmetic::max(i, j, k);

                max_variadic_reference_match &=
                    result == std::max({i, j, k});

                max_variadic_permutation &=
                    result == arithmetic::max(i, k, j) &&
                    result == arithmetic::max(j, i, k) &&
                    result == arithmetic::max(j, k, i) &&
                    result == arithmetic::max(k, i, j) &&
                    result == arithmetic::max(k, j, i);
            }
        }
    }

    check(max_variadic_reference_match,
          "max variadic standard library comparison");

    check(max_variadic_permutation, "max variadic permutation invariance");

    // -------------------- clamp --------------------

    // Basic clamping: 12

    check(arithmetic::clamp(5, 0, 10) == 5, "clamp within interval");

    check(arithmetic::clamp(-5, 0, 10) == 0, "clamp below lower bound");

    check(arithmetic::clamp(15, 0, 10) == 10, "clamp above upper bound");

    check(arithmetic::clamp(0, 0, 10) == 0, "clamp exactly lower bound");

    check(arithmetic::clamp(10, 0, 10) == 10, "clamp exactly upper bound");

    check(arithmetic::clamp(-5, -10, -1) == -5, "clamp negative interval");

    check(arithmetic::clamp(-15, -10, -1) == -10,
          "clamp below negative interval");

    check(arithmetic::clamp(5, -10, -1) == -1, "clamp above negative interval");

    check(arithmetic::clamp(0, -10, 10) == 0, "clamp interval containing zero");

    check(arithmetic::clamp(5, 3, 3) == 3, "clamp equal bounds above");

    check(arithmetic::clamp(1, 3, 3) == 3, "clamp equal bounds below");

    check(arithmetic::clamp(3, 3, 3) == 3, "clamp all equal");

    // Floating-point comparisons: 8

    check(arithmetic::clamp(2.5, 0.0, 5.0) == 2.5,
          "clamp double within interval");

    check(arithmetic::clamp(-2.5, 0.0, 5.0) == 0.0,
          "clamp double below interval");

    check(arithmetic::clamp(7.5, 0.0, 5.0) == 5.0,
          "clamp double above interval");

    check(arithmetic::clamp(2.5f, 0.0f, 5.0f) == 2.5f, "clamp float");

    check(arithmetic::clamp(2.5L, 0.0L, 5.0L) == 2.5L, "clamp long double");

    check(arithmetic::clamp(2.5, 0, 5) == 2.5,
          "clamp floating value integer bounds");

    check(arithmetic::clamp(7, 0.5, 5.5) == 5.5,
          "clamp integer value floating bounds");

    check(arithmetic::clamp(2.5f, 0, 5.0L) == 2.5L,
          "clamp three different numeric types");

    // Mixed signedness: 10

    check(arithmetic::clamp(-5, 0u, 10u) == 0,
          "clamp negative signed value unsigned bounds");

    check(arithmetic::clamp(5, 0u, 10u) == 5,
          "clamp positive signed value unsigned bounds");

    check(arithmetic::clamp(15, 0u, 10u) == 10,
          "clamp signed value above unsigned bounds");

    check(arithmetic::clamp(5u, -10, 10) == 5,
          "clamp unsigned value signed bounds");

    check(arithmetic::clamp(15u, -10, 10) == 10,
          "clamp unsigned value above signed bounds");

    check(arithmetic::clamp(0u, -10, -1) == -1,
          "clamp unsigned value negative interval");

    check(arithmetic::clamp(-5, -10, 10u) == -5, "clamp unsigned upper bound");

    check(arithmetic::clamp(-5, 0u, 10) == 0, "clamp unsigned lower bound");

    check(arithmetic::clamp(5u, -10, 10u) == 5,
          "clamp mixed signedness bounds");

    check(arithmetic::clamp(static_cast<short>(-5),
                            static_cast<unsigned short>(0),
                            static_cast<short>(10)) == 0,
          "clamp mixed short types");

    // Numeric limits: 6

    const auto clamp_int_min = std::numeric_limits<int>::min();

    const auto clamp_int_max = std::numeric_limits<int>::max();

    const auto clamp_uint_max = std::numeric_limits<unsigned int>::max();

    check(arithmetic::clamp(clamp_int_min, -100, 100) == -100,
          "clamp minimum signed integer");

    check(arithmetic::clamp(clamp_int_max, -100, 100) == 100,
          "clamp maximum signed integer");

    check(arithmetic::clamp(clamp_uint_max, 0u, 100u) == 100u,
          "clamp maximum unsigned integer");

    check(arithmetic::clamp(clamp_int_min, clamp_int_min, clamp_uint_max) ==
              clamp_int_min,
          "clamp mixed lower extreme");

    check(arithmetic::clamp(clamp_uint_max, clamp_int_min, clamp_uint_max) ==
              static_cast<mathlib::common_numeric_type_t<int, unsigned int>>(
                  clamp_uint_max),
          "clamp mixed upper extreme");

    check(arithmetic::clamp(std::numeric_limits<double>::max(), -100.0,
                            100.0) == 100.0,
          "clamp maximum double");

    // Invalid intervals: 4

    check_exception<std::invalid_argument>([] { arithmetic::clamp(5, 10, 0); },
                                           "clamp reversed integer bounds");

    check_exception<std::invalid_argument>(
        [] { arithmetic::clamp(2.5, 5.0, 0.0); },
        "clamp reversed floating bounds");

    check_exception<std::invalid_argument>(
        [] { arithmetic::clamp(-5, -1, -10); },
        "clamp reversed negative bounds");

    check_exception<std::invalid_argument>(
        [] { arithmetic::clamp(5, 10u, -10); },
        "clamp reversed mixed signedness bounds");

    // Return types: 6

    check((std::is_same_v<decltype(arithmetic::clamp(5, 0, 10)), int>),
          "clamp integer return type");

    check((std::is_same_v<decltype(arithmetic::clamp(5u, 0u, 10u)),
                          unsigned int>),
          "clamp unsigned return type");

    check((std::is_same_v<decltype(arithmetic::clamp(5.0f, 0, 10)), float>),
          "clamp float return type");

    check((std::is_same_v<decltype(arithmetic::clamp(5, 0.0, 10)), double>),
          "clamp double return type");

    check((std::is_same_v<decltype(arithmetic::clamp(5.0f, 0.0, 10.0L)),
                          long double>),
          "clamp long double return type");

    check((std::is_same_v<decltype(arithmetic::clamp(-5, 0u, 10u)),
                          mathlib::common_numeric_type_t<int, unsigned int>>),
          "clamp promoted return type");

    // Global three-type promotion: 10

    check(arithmetic::clamp(2.5, -3, 7ULL) == 2.5,
          "clamp global promotion inside interval");

    check(arithmetic::clamp(-4.5, -3, 7ULL) == -3.0,
          "clamp global promotion below interval");

    check(arithmetic::clamp(8.5, -3, 7ULL) == 7.0,
          "clamp global promotion above interval");

    check(arithmetic::clamp(7ULL, -3.5, 5) == 5.0,
          "clamp global promotion floating lower bound");

    check(arithmetic::clamp(-5, 0ULL, 7.5) == 0.0,
          "clamp global promotion floating upper bound");

    check(arithmetic::clamp(8ULL, -3, 7.5L) == 7.5L,
          "clamp global promotion long double upper bound");

    check_exception<std::invalid_argument>(
        [] { arithmetic::clamp(2.5, 7ULL, -3); },
        "clamp global promotion reversed mixed integer bounds");

    check((std::is_same_v<decltype(arithmetic::clamp(2.5, -3, 7ULL)),
                          double>),
          "clamp global promotion double return type");

    check((std::is_same_v<decltype(arithmetic::clamp(-5, 0ULL, 7.5L)),
                          long double>),
          "clamp global promotion long double return type");

    check((std::is_same_v<decltype(arithmetic::clamp(5, 0u, 10LL)),
                          mathlib::common_numeric_type_t<int, unsigned int,
                                                         long long>>),
          "clamp global promotion three integral types");

    // Mathematical identities: 4

    bool clamp_reference_match = true;
    bool clamp_interval_property = true;
    bool clamp_idempotence = true;
    bool clamp_identity = true;

    for (int l = -20; l <= 20; l++) {
        for (int u = l; u <= 20; u++) {
            for (int x = -50; x <= 50; x++) {
                const auto result = arithmetic::clamp(x, l, u);

                clamp_reference_match &= result == std::clamp(x, l, u);

                clamp_interval_property &= result >= l && result <= u;

                clamp_idempotence &= arithmetic::clamp(result, l, u) == result;

                clamp_identity &=
                    result == arithmetic::min(arithmetic::max(x, l), u);
            }
        }
    }

    check(clamp_reference_match, "clamp standard library comparison");

    check(clamp_interval_property, "clamp interval property");

    check(clamp_idempotence, "clamp idempotence");

    check(clamp_identity, "clamp min-max identity");

    

    std::cout << "\n--- summary ---\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total:  " << passed + failed << '\n';

    return failed == 0 ? 0 : 1;
}