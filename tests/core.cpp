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

    std::cout << "\n--- core summary ---\n";
    std::cout << "All compile-time core tests passed.\n";

    return 0;
}