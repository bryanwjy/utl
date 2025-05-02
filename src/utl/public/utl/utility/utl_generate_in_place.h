// Copyright 2023-2024 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/concepts/utl_same_as.h"
#include "utl/type_traits/utl_is_same.h"

UTL_NAMESPACE_BEGIN

struct __UTL_ABI_PUBLIC generate_in_place_t {
    __UTL_HIDE_FROM_ABI explicit constexpr generate_in_place_t() noexcept = default;
};

#if UTL_CXX14
UTL_INLINE_CXX17 constexpr generate_in_place_t generate_in_place{};
#endif

namespace details {
namespace generate_in_place {

#if UTL_CXX20
template <typename U>
concept tag_type = same_as<U, generate_in_place_t>;

#  define __UTL_TRAIT_generate_in_place_tag(...) \
      __UTL details::generate_in_place::tag_type<__VA_ARGS__>

#elif UTL_CXX14
template <typename U>
UTL_INLINE_CXX17 constexpr bool tag_type = UTL_TRAIT_is_same(U, generate_in_place_t);
#  define __UTL_TRAIT_generate_in_place_tag(...) \
      __UTL details::generate_in_place::tag_type<__VA_ARGS__>

#else

template <typename U>
using tag_type = UTL_TRAIT_is_same(U, generate_in_place_t) > ;
#  define __UTL_TRAIT_generate_in_place_tag(...) \
      __UTL details::generate_in_place::tag_type<__VA_ARGS__>::value

#endif
} // namespace generate_in_place
} // namespace details

UTL_NAMESPACE_END
