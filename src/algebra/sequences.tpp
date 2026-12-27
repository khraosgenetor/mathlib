#include <stdexcept>

namespace algebra {
    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2>
    arithmeticTerm(V1 firstTerm, V2 commonDifference, int n) {
        if (n <= 0) {
            throw std::invalid_argument(
                "Non-Positive index not possible for AP!");
        } else if (n == 1) {
            return firstTerm;
        }
        using ReturnType = mathlib::common_numeric_type_t<V1, V2>;

        ReturnType term = static_cast<ReturnType>(firstTerm) +
                          static_cast<ReturnType>(commonDifference) * (n - 1);

        return term;
    }
}