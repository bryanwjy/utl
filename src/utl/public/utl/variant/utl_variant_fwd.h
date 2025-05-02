// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/utl_config.h"

UTL_NAMESPACE_BEGIN

#if UTL_CXX14
template <typename T>
UTL_INLINE_CXX17 constexpr size_t variant_size_v = 0;
template <typename T>
UTL_INLINE_CXX17 constexpr size_t variant_size_v<T const> = variant_size_v<T>;
template <typename T>
UTL_INLINE_CXX17 constexpr size_t variant_size_v<T volatile> = variant_size_v<T>;
template <typename T>
UTL_INLINE_CXX17 constexpr size_t variant_size_v<T const volatile> = variant_size_v<T>;

template <typename... Ts>
UTL_INLINE_CXX17 constexpr size_t variant_size_v<variant<Ts...>> = sizeof...(Ts);
#  define UTL_TRAIT_variant_size(...) __UTL variant_size_v<__VA_ARGS__>
#else
#  define UTL_TRAIT_variant_size(...) __UTL variant_size<__VA_ARGS__>::value
#endif

UTL_INLINE_CXX17 constexpr size_t variant_npos = static_cast<size_t>(-1);

template <typename...>
class __UTL_PUBLIC_TEMPLATE variant;

template <size_t I, typename V>
struct variant_alternative;
template <typename V>
struct variant_size;

template <size_t I, typename V>
using variant_alternative_t = typename template_element_t<I, V>::type;

UTL_NAMESPACE_END
