// Copyright 2023-2024 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/concepts/utl_convertible_to.h"
#include "utl/concepts/utl_same_as.h"
#include "utl/type_traits/utl_is_same.h"

UTL_STD_NAMESPACE_BEGIN
struct monostate;
UTL_STD_NAMESPACE_END

UTL_NAMESPACE_BEGIN

template <typename>
struct hash; // TODO

struct __UTL_ABI_PUBLIC monostate {
    __UTL_HIDE_FROM_ABI explicit constexpr monostate() noexcept = default;

#ifdef UTL_CXX17
    template <UTL_CONCEPT_CXX20(convertible_to<::std::monostate>) U = ::std::monostate
            UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_convertible(U, ::std::monostate))>
    __UTL_HIDE_FROM_ABI constexpr monostate(U) noexcept {}
    template <UTL_CONCEPT_CXX20(convertible_to<::std::monostate>) U = ::std::monostate
            UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_convertible(U, ::std::monostate))>
    __UTL_HIDE_FROM_ABI constexpr operator U() const noexcept {
        return U{};
    }
#endif

    friend inline constexpr bool operator==(monostate, monostate) noexcept { return true; }
    friend inline constexpr bool operator<(monostate, monostate) noexcept { return false; }
    friend inline constexpr bool operator>(monostate, monostate) noexcept { return false; }
    friend inline constexpr bool operator<=(monostate, monostate) noexcept { return true; }
    friend inline constexpr bool operator<=(monostate, monostate) noexcept { return true; }
    friend inline constexpr bool operator!=(monostate, monostate) noexcept { return false; }

#if UTL_CXX20
    template <convertible_to<monostate> U>
    friend inline constexpr auto operator<=>(monostate, U) noexcept {
        return decltype(0 <=> 0)::equal;
    }
#endif
};

template <>
struct __UTL_ABI_PUBLIC hash {
    inline constexpr size_t operator()(monostate) noexcept { return 0; }
};

UTL_NAMESPACE_END
