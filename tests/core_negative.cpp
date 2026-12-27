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

#elif defined(TEST_VARIADIC_UNSUPPORTED_RANGE)

using InvalidType =
    mathlib::common_numeric_type_t<int, long long, unsigned long long>;

#elif defined(TEST_VARIADIC_BOOL)

using InvalidType =
    mathlib::common_numeric_type_t<int, unsigned int, bool, double>;

#elif defined(TEST_VARIADIC_NON_NUMERIC)

struct CustomType {};

using InvalidType =
    mathlib::common_numeric_type_t<int, double, CustomType>;

#elif defined(TEST_SINGLE_BOOL)

using InvalidType =
    mathlib::common_numeric_type_t<bool>;

#elif defined(TEST_SINGLE_NON_NUMERIC)

struct CustomType {};

using InvalidType =
    mathlib::common_numeric_type_t<CustomType>;

#endif

int main() {
    return 0;
}