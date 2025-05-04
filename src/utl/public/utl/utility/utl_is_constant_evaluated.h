// Copyright 2023-2024 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/utility/utl_constant_p.h"

#ifdef UTL_BUILTIN_is_constant_evaluated

UTL_NAMESPACE_BEGIN
__UTL_HIDE_FROM_ABI constexpr bool is_constant_evaluated() noexcept {
    return UTL_BUILTIN_is_constant_evaluated();
}
UTL_NAMESPACE_END
#  define UTL_SUPPORTS_is_constant_evaluated 1

#elif UTL_COMPILER_MSVC
UTL_NAMESPACE_BEGIN
using details::is_constant_evaluated;
UTL_NAMESPACE_END
#  define UTL_SUPPORTS_is_constant_evaluated 1

static_assert(__UTL is_constant_evaluated(), "Implementation Error");
#else

#  define UTL_SUPPORTS_is_constant_evaluated 0
/* Unsupported */
#endif
