// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/type_traits/utl_constants.h"

UTL_NAMESPACE_BEGIN
// TODO

#if UTL_CXX20
template <typename>
concept formattable_with = true;

#  define UTL_TRAIT_is_formattable_with(...) __UTL formattable_with<__VA_ARGS__>

#elif UTL_CXX14

template <typename>
__UTL_ABI_PRIVATE UTL_INLINE_CXX17 constexpr bool is_formattable_with_v = true;

#  define UTL_TRAIT_is_formattable_with(...) __UTL is_formattable_with_v<__VA_ARGS__>
#else

template <typename>
struct is_formattable_with : bool_constant<true> {};

#  define UTL_TRAIT_is_formattable_with(...) __UTL is_formattable_with<__VA_ARGS__>::value
#endif

UTL_NAMESPACE_END
