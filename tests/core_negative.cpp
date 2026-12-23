#include "mathlib/core/core.hpp"

#if defined(TEST_UNSUPPORTED_RANGE)

using InvalidType =
    mathlib::common_numeric_type_t<long long, unsigned long long>;

#elif defined(TEST_BOOL)

using InvalidType =
    mathlib::common_numeric_type_t<bool, int>;

#elif defined(TEST_NON_NUMERIC)

struct CustomType {};

using InvalidType =
    mathlib::common_numeric_type_t<CustomType, int>;

#endif

int main() {
    return 0;
}