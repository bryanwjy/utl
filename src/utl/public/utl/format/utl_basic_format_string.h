// Copyright 2023-2024 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/format/utl_format_fwd.h"

#include "utl/concepts/utl_convertible_to.h"
#include "utl/string/utl_basic_string_view.h"

UTL_NAMESPACE_BEGIN

namespace details {
namespace format {

template <typename Char>
class runtime_string {};
} // namespace format
} // namespace details

template <typename Char, typename... Args>
struct __UTL_PUBLIC_TEMPLATE basic_format_string {
private:
public:
    template <U UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_convertible(U const&, basic_string_view<Char>))>
    UTL_CONCEPT_CXX20(convertible_to<U const&, basic_string_view<Char>>)
    UTL_CONSTEVAL basic_format_string(U const&);

    basic_format_string(details::format::runtime_string<Char> str) noexcept : view_{str.get()} {}

    UTL_ATTRIBUTES(_HIDE_FROM_ABI, NODISCARD) constexpr basic_string_view<Char> get() const noexcept UTL_LIFETIMEBOUND {
        return view_;
    }

private:
    basic_string_view<Char> view_;
};

UTL_NAMESPACE_END
