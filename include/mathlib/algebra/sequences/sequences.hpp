#pragma once

namespace algebra {
    template <typename V1, typename V2>
    mathlib::common_numeric_type_t<V1, V2>
    arithmeticTerm(V1 firstTerm, V2 commonDifference, int n);
}

#include "src/algebra/sequences.tpp"