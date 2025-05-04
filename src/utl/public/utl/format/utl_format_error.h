// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/exception/utl_program_exception.h"
#include "utl/string/utl_basic_string_view.h"

UTL_NAMESPACE_BEGIN

namespace exceptions {
struct format_error_tag;
}

using format_error = exceptions::alias<exceptions::format_error_tag, runtime_error>;

namespace details::format {

[[noreturn]] inline UTL_CONSTEXPR_CXX26 void throw_error(__UTL string_view str) {
#if UTL_WITH_EXCEPTIONS
#  if UTL_CXX26
    if consteval {
        throw format_error{"Formatting error occured"};
    } else {
        throw format_error{"Formatting error occured, Message={}", (int)str.size(), str.data()};
    }
#  else
    throw format_error{"Formatting error occured, Message={}", (int)str.size(), str.data()};
#  endif
#else
#  if UTL_CXX26
    if consteval {
        throw format_error{"Formatting error occured"};
    } else {
        UTL_ASSERT(!"Formatting error occured");
    }
#  else
    UTL_ASSERT(!"Formatting error occured");
#  endif
#endif
}
} // namespace details::format

UTL_NAMESPACE_END
