#include "mathlib/core/types/types.hpp"

#include <stdexcept>

namespace arithmetic {
    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2> min(V1 a, V2 b) {
        using ReturnType = mathlib::common_numeric_type_t<V1, V2>;

        ReturnType x = static_cast<ReturnType>(a);
        ReturnType y = static_cast<ReturnType>(b);

        return x < y ? x : y;
    }

    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2> max(V1 a, V2 b) {
        using ReturnType = mathlib::common_numeric_type_t<V1, V2>;

        ReturnType x = static_cast<ReturnType>(a);
        ReturnType y = static_cast<ReturnType>(b);

        return x > y ? x : y;
    }

    template <typename V1, typename V2, typename V3, typename... Vs>
    mathlib::common_numeric_type_t<V1, V2, V3, Vs...> max(V1 a, V2 b, V3 c,
                                                          Vs... rest) {
        using ReturnType = mathlib::common_numeric_type_t<V1, V2, V3, Vs...>;

        ReturnType result = static_cast<ReturnType>(a);

        result = max(result, static_cast<ReturnType>(b));
        result = max(result, static_cast<ReturnType>(c));

        ((result = max(result, static_cast<ReturnType>(rest))), ...);

        return result;
    }

    template <typename V1, typename V2, typename V3, typename... Vs>
    mathlib::common_numeric_type_t<V1, V2, V3, Vs...> min(V1 a, V2 b, V3 c,
                                                          Vs... rest) {
        using ReturnType = mathlib::common_numeric_type_t<V1, V2, V3, Vs...>;

        ReturnType result = static_cast<ReturnType>(a);

        result = min(result, static_cast<ReturnType>(b));
        result = min(result, static_cast<ReturnType>(c));

        ((result = min(result, static_cast<ReturnType>(rest))), ...);

        return result;
    }

    template <typename V1, typename V2, typename V3>
    mathlib::common_numeric_type_t<V1, V2, V3> clamp(V1 x, V2 l, V3 u) {
        using ReturnType = mathlib::common_numeric_type_t<V1, V2, V3>;

        ReturnType z = static_cast<ReturnType>(x);
        ReturnType ll = static_cast<ReturnType>(l);
        ReturnType ul = static_cast<ReturnType>(u);

        if (ll > ul) {
            throw std::invalid_argument(
                "Lower bound cannot exceed upper bound");
        }

        return min(max(z, ll), ul);
    }
}