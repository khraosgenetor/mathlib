#include "mathlib/mathlib.hpp"

#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <variant>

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

    check_exception<std::domain_error>([] { arithmetic::power(0, -1); },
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

    check_exception<std::domain_error>(
        [] { arithmetic::ln(std::numeric_limits<double>::infinity()); },
        "ln: positive infinity");

    check_exception<std::domain_error>(
        [] { arithmetic::ln(-std::numeric_limits<double>::infinity()); },
        "ln: negative infinity");

    check_exception<std::domain_error>(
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
    check_exception<std::domain_error>(
        [] { arithmetic::log(std::numeric_limits<double>::infinity(), 2); },
        "log: invalid std::numeric_limits<double>::infinity(), 2");
    check_exception<std::domain_error>(
        [] { arithmetic::log(2, std::numeric_limits<double>::infinity()); },
        "log: invalid 2, std::numeric_limits<double>::infinity()");
    check_exception<std::domain_error>(
        [] { arithmetic::log(std::numeric_limits<double>::quiet_NaN(), 2); },
        "log: invalid std::numeric_limits<double>::quiet_NaN(), 2");
    check_exception<std::domain_error>(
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
    check_exception<std::domain_error>(
        [] { arithmetic::log2(std::numeric_limits<double>::infinity()); },
        "log2: invalid std::numeric_limits<double>::infinity()");
    check_exception<std::domain_error>(
        [] { arithmetic::log2(-std::numeric_limits<double>::infinity()); },
        "log2: invalid -std::numeric_limits<double>::infinity()");
    check_exception<std::domain_error>(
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
    check_exception<std::domain_error>(
        [] { arithmetic::log10(std::numeric_limits<double>::infinity()); },
        "log10: invalid std::numeric_limits<double>::infinity()");
    check_exception<std::domain_error>(
        [] { arithmetic::log10(-std::numeric_limits<double>::infinity()); },
        "log10: invalid -std::numeric_limits<double>::infinity()");
    check_exception<std::domain_error>(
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

    std::cout << "\n--- summary ---\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total:  " << passed + failed << '\n';

    return failed == 0 ? 0 : 1;
}