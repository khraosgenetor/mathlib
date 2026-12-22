#include <type_traits>

namespace arithmetic {

    template <typename V1, typename V2>
    std::common_type_t<V1, V2> add(V1 a, V2 b) {
        return a + b;
    }

    template <typename V1, typename V2>
    std::common_type_t<V1, V2> subtract(V1 a, V2 b) {
        return a - b;
    }

    template <typename V1, typename V2>
    std::common_type_t<V1, V2> mul(V1 a, V2 b) {
        return a * b;
    }

    template <typename V1, typename V2>
    std::common_type_t<V1, V2> div(V1 a, V2 b) {
        return a / b;
    }

}