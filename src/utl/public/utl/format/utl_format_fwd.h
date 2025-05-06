// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/type_traits/utl_type_identity.h"

UTL_NAMESPACE_BEGIN

template <typename>
class __UTL_PUBLIC_TEMPLATE back_insert_iterator;

template <typename Char, typename... Args>
struct __UTL_PUBLIC_TEMPLATE basic_format_string;

template <typename... Args>
using format_string = basic_format_string<char, type_identity_t<Args>...>;

template <typename... Args>
using wformat_string = basic_format_string<wchar_t, type_identity_t<Args>...>;

template <typename Context>
class __UTL_PUBLIC_TEMPLATE basic_format_parse_context;

template <typename Context>
class __UTL_PUBLIC_TEMPLATE basic_format_arg;

template <typename Context>
class __UTL_PUBLIC_TEMPLATE basic_format_args;

namespace details {
namespace format {
template <typename Char>
class output_buffer;

template <typename Char>
class retarget_buffer;

template <typename Char>
class sink_iterator;
} // namespace format
} // namespace details

template <typename OutputIt, typename Char>
class __UTL_PUBLIC_TEMPLATE basic_format_context;

using format_context =
    basic_format_context<back_insert_iterator<details::format::output_buffer<char>, char>>;
using wformat_context =
    basic_format_context<back_insert_iterator<details::format::output_buffer<wchar_t>, wchar_t>>;

template <typename T, typename Char>
class __UTL_PUBLIC_TEMPLATE formatter;

UTL_NAMESPACE_END
