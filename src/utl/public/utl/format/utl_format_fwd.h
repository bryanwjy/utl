// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/type_traits/utl_type_identity.h"

UTL_NAMESPACE_BEGIN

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

UTL_NAMESPACE_END
