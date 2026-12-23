#pragma once

#include <type_traits>

namespace arithmetic {
    template <typename V>
    std::conditional_t<std::is_integral_v<V>, double, V> exp(V a);
}

#include "src/arithmetic/exponential.tpp"