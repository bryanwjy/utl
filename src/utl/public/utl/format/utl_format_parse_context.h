// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/format/utl_format_fwd.h"

#include "utl/format/utl_format_arg.h"
#include "utl/format/utl_format_error.h"
#include "utl/string/utl_basic_string_view.h"
#include "utl/type_traits/utl_constants.h"
#include "utl/utility/utl_is_constant_evaluated.h"
#include "utl/utility/utl_move.h"

UTL_NAMESPACE_BEGIN

namespace details {
namespace format {
UTL_ATTRIBUTE(_HIDE_FROM_ABI, ALWAYS_INLINE)
constexpr bool exit_constant_evaluation(int value = 1 << 31) noexcept {
    // triggers undefined behaviour
    value -= 1;
    return value != 0 || __UTL always_true<decltype(value)>();
}
} // namespace format
} // namespace details

template <typename Char>
class basic_format_parse_context {
    using type_tag_t = details::format::type_tag_t;

    template <UTL_CONCEPT_CXX20(__UTL same_as<int>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(int, T))>
    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEVAL type_tag_t to_type_tag(int) noexcept {
        return type_tag_t::sint;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<unsigned int>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(unsigned int, T))>
    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEVAL type_tag_t to_type_tag(int) noexcept {
        return type_tag_t::uint;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<long long>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(long long, T))>
    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEVAL type_tag_t to_type_tag(int) noexcept {
        return type_tag_t::sll;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<unsigned long long>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(unsigned long long, T))>
    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEVAL type_tag_t to_type_tag(int) noexcept {
        return type_tag_t::ull;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<float>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(float, T))>
    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEVAL type_tag_t to_type_tag(int) noexcept {
        return type_tag_t::sp_float;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<double>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(double, T))>
    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEVAL type_tag_t to_type_tag(int) noexcept {
        return type_tag_t::dp_float;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<long double>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(long double, T))>
    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEVAL type_tag_t to_type_tag(int) noexcept {
        return type_tag_t::ldp_float;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<Char const*>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(Char const*, T))>
    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEVAL type_tag_t to_type_tag(int) noexcept {
        return type_tag_t::cstr;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<basic_string_view<Char>>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(basic_string_view<Char>, T))>
    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEVAL type_tag_t to_type_tag(int) noexcept {
        return type_tag_t::str;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<void const*>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(void const*, T))>
    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEVAL type_tag_t to_type_tag(int) noexcept {
        return type_tag_t::ptr;
    }

    template <typename T>
    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEVAL type_tag_t to_type_tag(...) noexcept {
        return type_tag_t::custom;
    }

#if UTL_SUPPORTS_INT128
    template <UTL_CONCEPT_CXX20(
        __UTL same_as<__int128_t>) T UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_same(__int128_t, T))>
    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEVAL type_tag_t to_type_tag(int) noexcept {
        return type_tag_t::s128;
    }

    template <UTL_CONCEPT_CXX20(
        __UTL same_as<__uint128_t>) T UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_same(__uint128_t, T))>
    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEVAL type_tag_t to_type_tag(int) noexcept {
        return type_tag_t::u128;
    }

#endif

public:
    using char_type = Char;
    using const_iterator = typename __UTL basic_string_view<Char>::const_iterator;
    using iterator = const_iterator;

    __UTL_HIDE_FROM_ABI explicit inline constexpr basic_format_parse_context(
        basic_string_view<Char> fmt, size_t args = 0) noexcept
        : begin_{fmt.begin()}
        , end_{fmt.end()}
        , index_{unknown}
        , next_idx_{0}
        , size_{args} {}
    basic_format_parse_context(basic_format_parse_context const&) = delete;
    basic_format_parse_context& operator=(basic_format_parse_context const&) = delete;

    __UTL_HIDE_FROM_ABI inline constexpr iterator begin() const noexcept { return begin_; }
    __UTL_HIDE_FROM_ABI inline constexpr iterator end() const noexcept { return end_; }
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void advance_to(const_iterator it) { begin_ = it; }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 size_t next_arg_id() {
        if (index_ == manual) {
            details::format::throw_error(
                "Using automatic argument numbering in manual argument numbering mode");
        }
        if (index_ == unknown) {
            index_ = automatic;
        }

#if UTL_SUPPORTS_is_constant_evaluated
        if (__UTL is_constant_evaluated() && next_idx_ >= size_) {
            details::format::throw_error("Index out of range");
        }
#else
        if (idx >= size_ && !exit_constant_evaluation()) {
            UTL_BUILTIN_unreachable();
        }
#endif

        return next_idx_++;
    }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void check_arg_id(size_t idx) {
        if (index_ == automatic) {
            details::format::throw_error(
                "Using manual argument numbering in automatic argument numbering mode");
        }
        if (index_ == unknown) {
            index_ = manual;
        }

#if UTL_SUPPORTS_is_constant_evaluated
        if (__UTL is_constant_evaluated() && idx >= size_) {
            details::format::throw_error("Index out of range");
        }
#else
        if (idx >= size_ && !exit_constant_evaluation()) {
            UTL_BUILTIN_unreachable();
        }
#endif
    }

#if UTL_CXX17
    template <typename T0, typename... Ts>
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void check_dynamic_spec(size_t idx) {
        if ((check_dynamic_spec_impl<T0>() && ... && check_dynamic_spec_impl<Ts>())) {
            check_arg_id(idx);
        }
    }
#else  // if UTL_CXX17
    template <typename T0>
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void check_dynamic_spec(size_t idx) {
        if (check_dynamic_spec_impl<T0>()) {
            check_arg_id(idx);
        }
    }

    template <typename T0, typename... Ts>
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void check_dynamic_spec(size_t idx) {
        if (check_dynamic_spec_impl<T0>()) {
            check_dynamic_spec<Ts...>(idx);
        }
    }
#endif // if UTL_CXX17

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void check_dynamic_spec_integral(size_t idx) {
        check_dynamic_spec<int, unsigned int, long long int, unsigned long long int>();
    }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void check_dynamic_spec_string(size_t idx) {
        check_dynamic_spec<char_type const*, __UTL basic_string_view<char_type>>();
    }

private:
    template <typename T0>
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 bool check_dynamic_spec_impl() {
#if UTL_SUPPORTS_is_constant_evaluated
        if (__UTL is_constant_evaluated() &&
            to_type_tag<T0>(0) == details::format::type_tag_t::custom) {
            details::format::throw_error("Invalid type");
        }
#else  // UTL_SUPPORTS_is_constant_evaluated
        if (to_type_tag<T0>(0) == details::format::type_tag_t::custom ||
            !exit_constant_evaluation()) {
            return false;
        }
#endif // UTL_SUPPORTS_is_constant_evaluated
        return true;
    }

    iterator begin_;
    iterator end_;
    enum index_t {
        unknown,
        manual,
        automatic
    } index_;
    size_t next_idx_;
    size_t size_;
};

UTL_NAMESPACE_END
