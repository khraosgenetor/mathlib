#include "mathlib/mathlib.hpp"

#include <iostream>
#include <cmath>
#include <variant>
#include <stdexcept>
#include <type_traits>

int passed = 0;
int failed = 0;

void check(bool condition, const char* name) {
    if (condition) {
        std::cout << "[PASS] " << name << '\n';
        passed++;
    } else {
        std::cout << "[FAIL] " << name << '\n';
        failed++;
    }
}

bool approx(long double a, long double b,
            long double tolerance = 1e-12L) {
    return std::fabs(a - b) <=
           tolerance * (1 + std::fabs(b));
}

template <typename Exception, typename Func>
void check_exception(Func f, const char* name) {
    try {
        f();
        check(false, name);
    } catch (const Exception&) {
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
    check(std::holds_alternative<int>(d1) &&
          std::get<int>(d1) == 5, "div: exact integer");

    auto d2 = arithmetic::div(5, 2);
    check(std::holds_alternative<double>(d2) &&
          approx(std::get<double>(d2), 2.5), "div: fractional");

    check(approx(arithmetic::div(5.0, 2), 2.5), "div: floating");
    check(approx(arithmetic::div(-5.0, 2), -2.5), "div: negative");

    check_exception<std::invalid_argument>(
        [] { arithmetic::div(1, 0); }, "div: zero divisor");

    // mod
    check(arithmetic::mod(7, 3) == 1, "mod: integers");
    check(arithmetic::mod(-7, 3) == -1, "mod: negative");
    check(arithmetic::mod(6, 3) == 0, "mod: exact");
    check(approx(arithmetic::mod(7.5, 2), 1.5), "mod: floating");

    check_exception<std::invalid_argument>(
        [] { arithmetic::mod(1, 0); }, "mod: zero divisor");

    // reciprocal
    auto r1 = arithmetic::reciprocal(2);
    check(std::holds_alternative<double>(r1) &&
          approx(std::get<double>(r1), 0.5), "reciprocal: integer");

    check(approx(arithmetic::reciprocal(4.0), 0.25),
          "reciprocal: floating");

    check_exception<std::invalid_argument>(
        [] { arithmetic::reciprocal(0); }, "reciprocal: zero");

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

    check(approx(arithmetic::sigma(1, 4, g), 25),
          "sigma: capturing lambda");

    check(std::is_same_v<
              decltype(arithmetic::sigma(1, 5, f)), int>,
          "sigma: integer return type");

    check(std::is_same_v<
              decltype(arithmetic::sigma(1, 5, g)), double>,
          "sigma: floating return type");

    std::cout << "\n--- integer ---\n";

    // factorial
    check(arithmetic::factorial(0) == 1, "factorial: zero");
    check(arithmetic::factorial(1) == 1, "factorial: one");
    check(arithmetic::factorial(5) == 120, "factorial: five");

    check(arithmetic::factorial(20) == 2432902008176640000ULL,
          "factorial: twenty");

    check_exception<std::invalid_argument>(
        [] { arithmetic::factorial(-1); }, "factorial: negative");

    check_exception<std::overflow_error>(
        [] { arithmetic::factorial(21); }, "factorial: overflow");

    // factorial_d
    check(arithmetic::factorial_d(0) == 1, "factorial_d: zero");
    check(arithmetic::factorial_d(5) == 120, "factorial_d: five");

    check(approx(arithmetic::factorial_d(21), 51090942171709440000.0L),
          "factorial_d: twenty-one");

    check(approx(arithmetic::factorial_d(100), std::tgamma(101.0L)),
          "factorial_d: hundred");

    check_exception<std::invalid_argument>(
        [] { arithmetic::factorial_d(-1); }, "factorial_d: negative");

    std::cout << "\n--- powers ---\n";

    // power
    check(arithmetic::power(2, 3) == 8, "power: positive exponent");
    check(arithmetic::power(2, 0) == 1, "power: zero exponent");
    check(approx(arithmetic::power(2, -3), 0.125),
          "power: negative exponent");

    check(arithmetic::power(-2, 3) == -8, "power: negative base odd");
    check(arithmetic::power(-2, 4) == 16, "power: negative base even");
    check(approx(arithmetic::power(2.5, 3), 15.625),
          "power: floating base");

    check(arithmetic::power(0, 5) == 0, "power: zero base");
    check(arithmetic::power(0, 0) == 1, "power: zero to zero");

    check_exception<std::domain_error>(
        [] { arithmetic::power(0, -1); }, "power: invalid domain");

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

    std::cout << "\n--- summary ---\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total:  " << passed + failed << '\n';

    return failed == 0 ? 0 : 1;
}