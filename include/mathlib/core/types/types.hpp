#pragma once

#include <limits>
#include <type_traits>

namespace mathlib {
    template <typename V>
    inline constexpr bool is_numeric_v =
        std::is_arithmetic_v<V> &&
        !std::is_same_v<std::remove_cv_t<V>, bool>;

    template <typename V1, typename V2>
    inline constexpr bool is_mixed_signedness_v =
        std::is_integral_v<V1> &&
        std::is_integral_v<V2> &&
        (std::is_signed_v<V1> != std::is_signed_v<V2>);

    namespace detail {
        template <typename V>
        inline constexpr bool is_boolean_v =
            std::is_same_v<std::remove_cv_t<std::remove_reference_t<V>>, bool>;

        template <int Digits>
        struct signed_type {
            using type = std::conditional_t<
                (Digits <= std::numeric_limits<int>::digits),
                int,
                std::conditional_t<
                    (Digits <= std::numeric_limits<long>::digits),
                    long,
                    std::conditional_t<
                        (Digits <= std::numeric_limits<long long>::digits),
                        long long,
                        void>>>;
        };

        template <typename V1, typename V2,
                  bool Mixed = is_mixed_signedness_v<V1, V2>>
        struct numeric_promotion {
            using type = std::common_type_t<V1, V2>;
        };

        template <typename V1, typename V2>
        struct numeric_promotion<V1, V2, true> {
            static constexpr int digits1 =
                std::numeric_limits<V1>::digits;

            static constexpr int digits2 =
                std::numeric_limits<V2>::digits;

            static constexpr int required_digits =
                digits1 > digits2 ? digits1 : digits2;

            using type =
                typename signed_type<required_digits>::type;

            static_assert(
                !std::is_void_v<type>,
                "No signed integer type can represent both input types");
        };
    }

    template <typename V1, typename V2>
    struct common_numeric_type {
        static_assert(
            is_numeric_v<V1> && is_numeric_v<V2>,
            "Expected numeric types excluding bool");

        using type =
            typename detail::numeric_promotion<V1, V2>::type;
    };

    template <typename V1, typename V2>
    using common_numeric_type_t =
        typename common_numeric_type<V1, V2>::type;
}