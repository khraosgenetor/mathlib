#pragma once

#include <type_traits>
#include <variant>

namespace arithmetic {
    template <typename V1, typename V2>
    std::common_type_t<V1, V2> add(V1 a, V2 b);

    template <typename V1, typename V2>
    std::common_type_t<V1, V2> subtract(V1 a, V2 b);

    template <typename V>
    V abs(V a);

    template <typename V1, typename V2>
    std::common_type_t<V1, V2> diff(V1 a, V2 b);

    template <typename V1, typename V2>
    std::common_type_t<V1, V2> mul(V1 a, V2 b);

    template <typename V1, typename V2>
    std::common_type_t<V1, V2> mod(V1 a, V2 b);

    template <typename V1, typename V2>
    std::conditional_t<std::is_integral_v<std::common_type_t<V1, V2>>,
                       std::variant<std::common_type_t<V1, V2>, double>,
                       std::common_type_t<V1, V2>>
    div(V1 a, V2 b);

    template <typename V>
    auto reciprocal(V a);

    template <typename V>
    int sgn(V a);

    template <typename V>
    V negate(V a);

    template <typename Func>
    auto sigma(int ll, int ul, Func f);
}

#include "src/arithmetic/basic.tpp"