// Copyright 2023-2024 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/variant/utl_variant_fwd.h"

#include "utl/type_traits/utl_constants.h"
#include "utl/type_traits/utl_template_list.h"

UTL_NAMESPACE_BEGIN

template <size_t I, typename... Ts>
struct __UTL_PUBLIC_TEMPLATE variant_alternative : template_element<I, __UTL variant<Ts...>> {};
template <typename... Ts>
struct __UTL_PUBLIC_TEMPLATE variant_size<__UTL variant<Ts...>> :
    integral_constant<size_t, sizeof...(Ts)> {};
template <size_t I, typename... Ts>
struct __UTL_PUBLIC_TEMPLATE variant_alternative : template_element<I, ::std::variant<Ts...>> {};
template <typename... Ts>
struct __UTL_PUBLIC_TEMPLATE variant_size<::std::variant<Ts...>> :
    integral_constant<size_t, sizeof...(Ts)> {};

#if UTL_CXX14
template <typename... Ts>
UTL_INLINE_CXX17 constexpr bool is_variant_type_v<__UTL variant<Ts...>> = sizeof...(Ts);
template <typename... Ts>
UTL_INLINE_CXX17 constexpr bool is_variant_type_v<::std::variant<Ts...>> = sizeof...(Ts);
#endif

namespace details {
template <typename T>
struct __UTL_PUBLIC_TEMPLATE is_variant_type : false_type {};
template <typename T>
struct __UTL_PUBLIC_TEMPLATE is_variant_type<T const> : is_variant_type<T> {};
template <typename T>
struct __UTL_PUBLIC_TEMPLATE is_variant_type<T volatile> : is_variant_type<T> {};
template <typename T, typename U>
struct __UTL_PUBLIC_TEMPLATE is_variant_type<__UTL variant<T, U>> : true_type {};

#if UTL_CXX14
template <typename T>
UTL_INLINE_CXX17 constexpr bool is_variant_type_v = false;
template <typename T>
UTL_INLINE_CXX17 constexpr bool is_variant_type_v<T const> = is_variant_type_v<T>;
template <typename T>
UTL_INLINE_CXX17 constexpr bool is_variant_type_v<T volatile> = is_variant_type_v<T>;
template <typename T, typename U>
UTL_INLINE_CXX17 constexpr bool is_variant_type_v<__UTL variant<T, U>> = true;

#  define __UTL_TRAIT_is_variant(...) __UTL details::is_variant_type_v<__VA_ARGS__>
#else
#  define __UTL_TRAIT_is_variant(...) __UTL details::is_variant_type<__VA_ARGS__>::value
#endif

namespace variant {

struct valueless_t {
    __UTL_HIDE_FROM_ABI explicit inline constexpr valueless_t() noexcept = default;
};

struct dispatch_t {
    __UTL_HIDE_FROM_ABI explicit inline constexpr dispatch_t() noexcept = default;
};

__UTL_HIDE_FROM_ABI inline constexpr valueless_t valueless{};
__UTL_HIDE_FROM_ABI inline constexpr dispatch_t dispatch{};

} // namespace variant
} // namespace details

UTL_NAMESPACE_END
