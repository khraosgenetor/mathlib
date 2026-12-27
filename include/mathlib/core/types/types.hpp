#pragma once

#include <limits>
#include <type_traits>

namespace mathlib {
    template <typename V>
    inline constexpr bool is_numeric_v =
        std::is_arithmetic_v<V> && !std::is_same_v<std::remove_cv_t<V>, bool>;

    template <typename... Vs>
    inline constexpr bool is_mixed_signedness_v =
        (std::is_integral_v<Vs> && ...) && (std::is_signed_v<Vs> || ...) &&
        (std::is_unsigned_v<Vs> || ...);

    namespace detail {
        template <typename V>
        inline constexpr bool is_boolean_v =
            std::is_same_v<std::remove_cv_t<std::remove_reference_t<V>>, bool>;

        template <int Digits>
        struct signed_type {
            using type = std::conditional_t<
                (Digits <= std::numeric_limits<int>::digits), int,
                std::conditional_t<
                    (Digits <= std::numeric_limits<long>::digits), long,
                    std::conditional_t<(Digits <=
                                        std::numeric_limits<long long>::digits),
                                       long long, void>>>;
        };

        template <bool Mixed, typename... Vs>
        struct numeric_promotion {
            using type = std::common_type_t<Vs...>;
        };

        template <typename... Vs>
        struct numeric_promotion<true, Vs...> {
            static constexpr int required_digits = []() constexpr {
                int maximum = 0;

                ((maximum = maximum < std::numeric_limits<Vs>::digits
                                ? std::numeric_limits<Vs>::digits
                                : maximum),
                 ...);

                return maximum;
            }();

            using type = typename signed_type<required_digits>::type;

            static_assert(
                !std::is_void_v<type>,
                "No signed integer type can represent all input types");
        };
    }

    template <typename V1, typename... Vs>
    struct common_numeric_type {
        static_assert(is_numeric_v<V1> && (is_numeric_v<Vs> && ...),
                      "Expected numeric types excluding bool");

        using type =
            typename detail::numeric_promotion<is_mixed_signedness_v<V1, Vs...>,
                                               V1, Vs...>::type;
    };

    template <typename V1, typename... Vs>
    using common_numeric_type_t = typename common_numeric_type<V1, Vs...>::type;
}
