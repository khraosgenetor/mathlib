#include <stdexcept>
#include <limits>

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
}