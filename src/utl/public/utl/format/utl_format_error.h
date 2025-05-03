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

[[noreturn]] void throw_error(string_view str) {
#if UTL_WITH_EXCEPTIONS
    throw format_error{"Formatting error occured, Message=[%.*s]", (int)str.size(), str.data()};
#else
    UTL_ASSERT(!"Formatting error occured");
#endif
}
} // namespace details::format

UTL_NAMESPACE_END
