#include <limits>
#include <stdexcept>
#include <type_traits>

#include <include/mathlib/arithmetic/basic/basic.hpp>
#include <include/mathlib/arithmetic/comparison/comparison.hpp>
#include <include/mathlib/arithmetic/roots/roots.hpp>

namespace arithmetic {
    inline unsigned long long factorial(int a) {
        if (a < 0) {
            throw std::invalid_argument("Negative factorial");
        }

        unsigned long long res = 1;

        for (int i = a; i > 0; i--) {
            if (res > std::numeric_limits<unsigned long long>::max() / i) {
                throw std::overflow_error("Factorial overflow");
            }

            res *= i;
        }

        return res;
    }

    inline long double factorial_d(int a) {
        if (a < 0) {
            throw std::invalid_argument("Negative factorial");
        }

        long double res = 1;

        for (int i = a; i > 0; i--) {
            if (res > std::numeric_limits<long double>::max() / i) {
                throw std::overflow_error("Factorial overflow");
            }

            res *= i;
        }

        return res;
    }

    template <typename V1, typename V2>
    std::make_unsigned_t<std::common_type_t<V1, V2>> gcd(V1 a, V2 b) {
        static_assert(std::is_integral_v<V1> && std::is_integral_v<V2> &&
                          mathlib::is_numeric_v<V1> &&
                          mathlib::is_numeric_v<V2>,
                      "Expected integral types excluding bool");

        using ReturnType = std::make_unsigned_t<std::common_type_t<V1, V2>>;

        ReturnType x = static_cast<ReturnType>(a);
        ReturnType y = static_cast<ReturnType>(b);

        if constexpr (std::is_signed_v<V1>) {
            if (a < 0) {
                x = ReturnType(0) - x;
            }
        }

        if constexpr (std::is_signed_v<V2>) {
            if (b < 0) {
                y = ReturnType(0) - y;
            }
        }

        if (y == 0) {
            return x;
        }

        return gcd(y, static_cast<ReturnType>(x % y));
    }

    template <typename V1, typename V2>
    std::make_unsigned_t<std::common_type_t<V1, V2>> lcm(V1 a, V2 b) {
        static_assert(std::is_integral_v<V1> && std::is_integral_v<V2> &&
                          mathlib::is_numeric_v<V1> &&
                          mathlib::is_numeric_v<V2>,
                      "Expected integral types excluding bool");

        using ReturnType = std::make_unsigned_t<std::common_type_t<V1, V2>>;

        ReturnType x = static_cast<ReturnType>(a);
        ReturnType y = static_cast<ReturnType>(b);

        if constexpr (std::is_signed_v<V1>) {
            if (a < 0) {
                x = ReturnType(0) - x;
            }
        }

        if constexpr (std::is_signed_v<V2>) {
            if (b < 0) {
                y = ReturnType(0) - y;
            }
        }

        if (x == 0 || y == 0) {
            return 0;
        }

        ReturnType reduced = x / gcd(x, y);

        if (reduced > std::numeric_limits<ReturnType>::max() / y) {
            throw std::overflow_error("LCM overflow");
        }

        return reduced * y;
    }

    template <typename V>
    bool isPrime(V a) {
        static_assert(std::is_integral_v<V> && mathlib::is_numeric_v<V>,
                      "Expected an integral type excluding bool");

        if (a < 2) {
            return false;
        }

        if (a == 2) {
            return true;
        }

        if (a % 2 == 0) {
            return false;
        }

        for (V i = 3; i <= a / i; i += 2) {
            if (a % i == 0) {
                return false;
            }
        }

        return true;
    }

    template <typename V>
    bool isEven(V a) {
        static_assert(std::is_integral_v<V> && mathlib::is_numeric_v<V>,
                      "Expected an integral type excluding bool");

        if (a%2 != 0) {
            return false;
        }
        return true;
    }

    template <typename V>
    bool isOdd(V a) {
        static_assert(std::is_integral_v<V> && mathlib::is_numeric_v<V>,
                      "Expected an integral type excluding bool");

        return !isEven(a);
    }
}