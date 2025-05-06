// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/array/utl_arraY_fwd.h"

#include "utl/type_traits/utl_constants.h"

UTL_NAMESPACE_BEGIN
namespace details {
template <typename T>
__UTL_HIDE_FROM_ABI void array_size(T) noexcept = delete;

template <typename T, size_t N>
__UTL_HIDE_FROM_ABI size_constant<N> array_size(T (&)[N]) noexcept;

template <typename T, size_t N>
__UTL_HIDE_FROM_ABI size_constant<N> array_size(::std::array<T, N> const&) noexcept;
} // namespace details

#define UTL_ARRAY_SIZE(...) decltype(__UTL details::array_size(__VA_ARGS__))::value
UTL_NAMESPACE_END
