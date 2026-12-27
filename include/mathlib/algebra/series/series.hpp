#pragma once

#include "mathlib/core/core.hpp"

#include <type_traits>
#include <variant>

namespace algebra {
    template <typename T>
    using PromotedSeriesScalar =
        std::conditional_t<std::is_integral_v<T>, std::variant<T, double>, T>;

    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2>
    arithmeticSum(V1 firstTerm, V2 commonDifference, int n);

    template <typename V1, typename V2>
    PromotedSeriesScalar<mathlib::common_numeric_type_t<V1, V2>>
    arithmeticSumFromTerms(V1 firstTerm, V2 lastTerm, int n);

    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2> geometricSum(V1 firstTerm,
                                                        V2 commonRatio, int n);

    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2> infiniteGeometricSum(V1 firstTerm,
                                                                V2 commonRatio);
}

#include "src/algebra/series.tpp"