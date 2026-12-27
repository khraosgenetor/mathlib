#pragma once

#include "mathlib/core/core.hpp"

namespace algebra {
    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2>
    arithmeticTerm(V1 firstTerm, V2 commonDifference, int n);

    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2> geometricTerm(V1 firstTerm,
                                                         V2 commonRatio, int n);
}

#include "src/algebra/sequences.tpp"