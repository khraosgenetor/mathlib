#include "mathlib/core/core.hpp"

#include <iostream>
#include <limits>
#include <type_traits>

int main() {
    using namespace mathlib;

    // -------------------- is_numeric_v --------------------

    static_assert(is_numeric_v<int>);
    static_assert(is_numeric_v<unsigned int>);
    static_assert(is_numeric_v<short>);
    static_assert(is_numeric_v<unsigned short>);
    static_assert(is_numeric_v<long>);
    static_assert(is_numeric_v<unsigned long>);
    static_assert(is_numeric_v<long long>);
    static_assert(is_numeric_v<unsigned long long>);
    static_assert(is_numeric_v<float>);
    static_assert(is_numeric_v<double>);
    static_assert(is_numeric_v<long double>);
    static_assert(is_numeric_v<const int>);
    static_assert(is_numeric_v<volatile double>);

    static_assert(!is_numeric_v<bool>);
    static_assert(!is_numeric_v<const bool>);
    static_assert(!is_numeric_v<void>);
    static_assert(!is_numeric_v<int*>);
    static_assert(!is_numeric_v<int&>);
    static_assert(!is_numeric_v<double*>);

    struct CustomType {};

    static_assert(!is_numeric_v<CustomType>);

    // -------------------- is_mixed_signedness_v --------------------

    static_assert(is_mixed_signedness_v<int, unsigned int>);
    static_assert(is_mixed_signedness_v<unsigned int, int>);
    static_assert(is_mixed_signedness_v<short, unsigned short>);
    static_assert(is_mixed_signedness_v<long, unsigned long>);
    static_assert(is_mixed_signedness_v<long long, unsigned long long>);
    static_assert(is_mixed_signedness_v<int, unsigned long long>);
    static_assert(is_mixed_signedness_v<unsigned short, long long>);
    static_assert(is_mixed_signedness_v<signed char, unsigned char>);
    static_assert(is_mixed_signedness_v<const int, unsigned int>);

    static_assert(!is_mixed_signedness_v<int, int>);
    static_assert(!is_mixed_signedness_v<unsigned int, unsigned int>);
    static_assert(!is_mixed_signedness_v<int, long long>);
    static_assert(!is_mixed_signedness_v<unsigned int, unsigned long>);
    static_assert(!is_mixed_signedness_v<float, unsigned int>);
    static_assert(!is_mixed_signedness_v<double, int>);
    static_assert(!is_mixed_signedness_v<float, double>);
    static_assert(!is_mixed_signedness_v<int*, unsigned int>);

    // -------------------- variadic mixed signedness --------------------

    static_assert(!is_mixed_signedness_v<>);
    static_assert(!is_mixed_signedness_v<int>);
    static_assert(!is_mixed_signedness_v<unsigned int>);
    static_assert(is_mixed_signedness_v<int, unsigned int, long long>);
    static_assert(is_mixed_signedness_v<unsigned int, int, unsigned short>);
    static_assert(is_mixed_signedness_v<int, long long, unsigned int>);
    static_assert(is_mixed_signedness_v<short, unsigned short, unsigned char, int>);
    static_assert(!is_mixed_signedness_v<int, short, long long>);
    static_assert(!is_mixed_signedness_v<unsigned int, unsigned short,
                                        unsigned long long>);
    static_assert(!is_mixed_signedness_v<int, unsigned int, double>);
    static_assert(!is_mixed_signedness_v<double, int, unsigned long long>);
    static_assert(!is_mixed_signedness_v<int, unsigned int, CustomType>);

    // -------------------- identical types --------------------

    static_assert(std::is_same_v<
        common_numeric_type_t<int, int>, int>);

    static_assert(std::is_same_v<
        common_numeric_type_t<unsigned int, unsigned int>,
        unsigned int>);

    static_assert(std::is_same_v<
        common_numeric_type_t<long, long>, long>);

    static_assert(std::is_same_v<
        common_numeric_type_t<long long, long long>, long long>);

    static_assert(std::is_same_v<
        common_numeric_type_t<float, float>, float>);

    static_assert(std::is_same_v<
        common_numeric_type_t<double, double>, double>);

    static_assert(std::is_same_v<
        common_numeric_type_t<long double, long double>,
        long double>);

    // -------------------- same signedness --------------------

    static_assert(std::is_same_v<
        common_numeric_type_t<int, long>, long>);

    static_assert(std::is_same_v<
        common_numeric_type_t<int, long long>, long long>);

    static_assert(std::is_same_v<
        common_numeric_type_t<unsigned int, unsigned long>,
        unsigned long>);

    static_assert(std::is_same_v<
        common_numeric_type_t<unsigned int, unsigned long long>,
        unsigned long long>);

    // -------------------- floating-point promotion --------------------

    static_assert(std::is_same_v<
        common_numeric_type_t<float, double>, double>);

    static_assert(std::is_same_v<
        common_numeric_type_t<double, float>, double>);

    static_assert(std::is_same_v<
        common_numeric_type_t<double, long double>, long double>);

    static_assert(std::is_same_v<
        common_numeric_type_t<long double, float>, long double>);

    static_assert(std::is_same_v<
        common_numeric_type_t<int, float>, float>);

    static_assert(std::is_same_v<
        common_numeric_type_t<int, double>, double>);

    static_assert(std::is_same_v<
        common_numeric_type_t<unsigned int, double>, double>);

    static_assert(std::is_same_v<
        common_numeric_type_t<long long, long double>, long double>);

    static_assert(std::is_same_v<
        common_numeric_type_t<unsigned long long, float>, float>);

    // -------------------- mixed signedness promotion --------------------

    using R1 = common_numeric_type_t<int, unsigned int>;
    using R2 = common_numeric_type_t<unsigned int, int>;
    using R3 = common_numeric_type_t<short, unsigned short>;
    using R4 = common_numeric_type_t<long long, unsigned int>;
    using R5 = common_numeric_type_t<signed char, unsigned char>;

    static_assert(std::is_integral_v<R1>);
    static_assert(std::is_signed_v<R1>);

    static_assert(std::numeric_limits<R1>::digits >=
                  std::numeric_limits<int>::digits);

    static_assert(std::numeric_limits<R1>::digits >=
                  std::numeric_limits<unsigned int>::digits);

    static_assert(std::is_same_v<R1, R2>);

    static_assert(std::is_signed_v<R3>);

    static_assert(std::numeric_limits<R3>::digits >=
                  std::numeric_limits<short>::digits);

    static_assert(std::numeric_limits<R3>::digits >=
                  std::numeric_limits<unsigned short>::digits);

    static_assert(std::is_signed_v<R4>);

    static_assert(std::numeric_limits<R4>::digits >=
                  std::numeric_limits<long long>::digits);

    static_assert(std::numeric_limits<R4>::digits >=
                  std::numeric_limits<unsigned int>::digits);

    static_assert(std::is_signed_v<R5>);

    static_assert(std::numeric_limits<R5>::digits >=
                  std::numeric_limits<unsigned char>::digits);

    // -------------------- value preservation --------------------

    static_assert(static_cast<R1>(-5) == -5);

    static_assert(static_cast<R1>(
                      std::numeric_limits<int>::min()) ==
                  std::numeric_limits<int>::min());

    static_assert(static_cast<R1>(
                      std::numeric_limits<unsigned int>::max()) ==
                  std::numeric_limits<unsigned int>::max());

    static_assert(static_cast<R1>(-5) < static_cast<R1>(3u));

    static_assert(static_cast<R3>(-10) < static_cast<R3>(10u));

    static_assert(static_cast<R4>(
                      std::numeric_limits<long long>::min()) ==
                  std::numeric_limits<long long>::min());

    static_assert(static_cast<R5>(-100) < static_cast<R5>(200));

    // -------------------- cv-qualified types --------------------

    static_assert(std::is_same_v<
        common_numeric_type_t<const int, int>, int>);

    static_assert(std::is_same_v<
        common_numeric_type_t<volatile double, float>, double>);

    static_assert(std::is_same_v<
        common_numeric_type_t<const int, unsigned int>, R1>);

    // -------------------- single-type promotion --------------------

    static_assert(std::is_same_v<common_numeric_type_t<int>, int>);
    static_assert(std::is_same_v<common_numeric_type_t<unsigned short>,
                                 unsigned short>);
    static_assert(std::is_same_v<common_numeric_type_t<const double>, double>);

    // -------------------- variadic same signedness --------------------

    static_assert(std::is_same_v<common_numeric_type_t<int, int, int>, int>);
    static_assert(std::is_same_v<common_numeric_type_t<short, int, long>, long>);
    static_assert(std::is_same_v<
        common_numeric_type_t<int, long, long long, short>, long long>);
    static_assert(std::is_same_v<
        common_numeric_type_t<unsigned int, unsigned long, unsigned long long>,
        unsigned long long>);
    static_assert(std::is_same_v<
        common_numeric_type_t<unsigned short, unsigned short, unsigned short>,
        unsigned short>);

    // -------------------- variadic floating-point promotion --------------------

    static_assert(std::is_same_v<common_numeric_type_t<float, float, float>,
                                 float>);
    static_assert(std::is_same_v<common_numeric_type_t<int, float, double>,
                                 double>);
    static_assert(std::is_same_v<
        common_numeric_type_t<int, float, double, long double>, long double>);
    static_assert(std::is_same_v<
        common_numeric_type_t<unsigned int, int, float>, float>);
    static_assert(std::is_same_v<
        common_numeric_type_t<const int, volatile double, unsigned int>,
        double>);

    // A floating-point operand must prevent an unsupported intermediate
    // signed/unsigned integer promotion, independent of its position.

    static_assert(std::is_same_v<
        common_numeric_type_t<long long, unsigned long long, double>, double>);
    static_assert(std::is_same_v<
        common_numeric_type_t<long long, double, unsigned long long>, double>);
    static_assert(std::is_same_v<
        common_numeric_type_t<unsigned long long, long long, double>, double>);
    static_assert(std::is_same_v<
        common_numeric_type_t<unsigned long long, double, long long>, double>);
    static_assert(std::is_same_v<
        common_numeric_type_t<double, long long, unsigned long long>, double>);
    static_assert(std::is_same_v<
        common_numeric_type_t<double, unsigned long long, long long>, double>);
    static_assert(std::is_same_v<
        common_numeric_type_t<long long, unsigned long long, float, long double>,
        long double>);

    // -------------------- variadic mixed signedness promotion --------------------

    using V1 = common_numeric_type_t<int, unsigned int, short>;
    using V2 = common_numeric_type_t<unsigned int, short, int>;
    using V3 = common_numeric_type_t<short, int, unsigned int>;
    using V4 = common_numeric_type_t<unsigned short, unsigned char, long long,
                                     unsigned int>;
    using V5 = common_numeric_type_t<signed char, unsigned char, short>;
    using V6 = common_numeric_type_t<const int, volatile unsigned int, short>;

    static_assert(std::is_integral_v<V1>);
    static_assert(std::is_signed_v<V1>);
    static_assert(std::numeric_limits<V1>::digits >=
                  std::numeric_limits<unsigned int>::digits);
    static_assert(std::numeric_limits<V1>::digits >=
                  std::numeric_limits<int>::digits);
    static_assert(std::is_same_v<V1, R1>);
    static_assert(std::is_same_v<V1, V2>);
    static_assert(std::is_same_v<V1, V3>);
    static_assert(std::is_same_v<V1, V6>);

    static_assert(std::is_integral_v<V4>);
    static_assert(std::is_signed_v<V4>);
    static_assert(std::numeric_limits<V4>::digits >=
                  std::numeric_limits<long long>::digits);
    static_assert(std::numeric_limits<V4>::digits >=
                  std::numeric_limits<unsigned int>::digits);
    static_assert(std::is_same_v<V4, R4>);

    static_assert(std::is_same_v<V5, int>);
    static_assert(std::numeric_limits<V5>::digits >=
                  std::numeric_limits<unsigned char>::digits);

    // -------------------- variadic value preservation --------------------

    static_assert(static_cast<V1>(std::numeric_limits<int>::min()) ==
                  std::numeric_limits<int>::min());
    static_assert(static_cast<V1>(std::numeric_limits<unsigned int>::max()) ==
                  std::numeric_limits<unsigned int>::max());
    static_assert(static_cast<V1>(-5) < static_cast<V1>(7u));
    static_assert(static_cast<V4>(std::numeric_limits<long long>::min()) ==
                  std::numeric_limits<long long>::min());
    static_assert(static_cast<V4>(std::numeric_limits<unsigned int>::max()) ==
                  std::numeric_limits<unsigned int>::max());

    std::cout << "\n--- core summary ---\n";
    std::cout << "All compile-time core tests passed.\n";

    return 0;
}