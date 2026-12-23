#include <stdexcept>

namespace arithmetic {
    inline double power(double a, int b) {
        if (b >= 0) {
            if (a == 0) {
                if (b != 0) {
                    return 0;
                } else {
                    return 1;
                }
            } else if (b == 0) {
                return 1;
            } else {
                double out = 1;
                for (int i = 1; i <= b; i++) {
                    out *= a;
                }
                return out;
            }
        } else {
            if (a == 0) {
                throw std::domain_error("Zero cannot be raised to a negative exponent");
            } else {
                double out = 1;
                for (int i = -1; i >= b; i--) {
                    out /= a;
                }
                return out;
            }
        }
    }
}