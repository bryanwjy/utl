// Copyright 2023-2024 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/functional/utl_invoke.h"
#include "utl/type_traits/utl_is_default_constructible.h"
#include "utl/type_traits/utl_is_explicit_constructible.h"
#include "utl/utility/utl_forward.h"
#include "utl/utility/utl_generate_in_place.h"
#include "utl/utility/utl_in_place.h"
#include "utl/utility/utl_move.h"

#if UTL_CXX20

UTL_NAMESPACE_BEGIN

namespace details {
template <typename T0, class T1>
__UTL_HIDE_FROM_ABI inline constexpr bool fits_in_tail_padding_v = []() {
    struct test_struct {
    UTL_ATTRIBUTE(NO_UNIQUE_ADDRESS) T0 first;
    UTL_ATTRIBUTE(NO_UNIQUE_ADDRESS) T1 second;
    };
    return sizeof(test_struct) == sizeof(T0);
}();
}

template <bool NoUniqueAdress, typename T>
struct conditionally_overlappable {
    __UTL_HIDE_FROM_ABI inline constexpr conditionally_overlappable() = delete;
    __UTL_HIDE_FROM_ABI explicit(is_explicit_constructible_v<
        T>) inline constexpr conditionally_overlappable() noexcept(is_nothrow_default_constructible_v<T>)
    requires is_default_constructible_v<T>
    = default;

    template <typename... Args>
    __UTL_HIDE_FROM_ABI inline constexpr explicit conditionally_overlappable(
        in_place_t, Args&&... args)
        : data{__UTL forward<Args>(args)...} {}

    template <typename F, typename... Args>
    __UTL_HIDE_FROM_ABI inline constexpr explicit conditionally_overlappable(
        generate_in_plact_t, F&& f, Args&&... args)
        : data{__UTL invoke(__UTL forward<F>(f), __UTL forward<Args>(args)...)} {}

    UTL_ATTRIBUTE(NO_UNIQUE_ADDRESS) T data;
};

template <typename T>
struct conditionally_overlappable<false, T> {
    __UTL_HIDE_FROM_ABI inline constexpr conditionally_overlappable() = delete;
    __UTL_HIDE_FROM_ABI explicit(is_explicit_constructible_v<
        T>) inline constexpr conditionally_overlappable() noexcept(is_nothrow_default_constructible_v<T>)
    requires is_default_constructible_v<T>
    = default;

    template <typename... Args>
    __UTL_HIDE_FROM_ABI inline constexpr explicit conditionally_overlappable(
        in_place_t, Args&&... args)
        : data{__UTL forward<Args>(args)...} {}

    template <typename F, typename... Args>
    __UTL_HIDE_FROM_ABI inline constexpr explicit conditionally_overlappable(
        generate_in_plact_t, F&& f, Args&&... args)
        : data{__UTL invoke(__UTL forward<F>(f), __UTL forward<Args>(args)...)} {}

    T data;
};

UTL_NAMESPACE_END

#else

UTL_NAMESPACE_BEGIN
namespace details {
template <bool NoUniqueAdress, typename T>
struct conditionally_overlappable {
    static_assert(__UTL always_false<T>(), "Unsupported class");
};
} // namespace details
UTL_NAMESPACE_END

#endif
