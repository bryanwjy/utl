// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/format/utl_format_fwd.h"

#include "utl/format/utl_format_arg.h"

UTL_NAMESPACE_BEGIN

namespace details {
namespace format {

enum class type_set_t : size_t {
    none = 0
};

__UTL_ABI_PRIVATE UTL_INLINE_CXX17 constexpr size_t max_count = 32;
__UTL_ABI_PRIVATE UTL_INLINE_CXX17 constexpr size_t max_bits = 5;
static_assert(static_cast<unsigned char>(arg_value_type::COUNT) <= max_count);
__UTL_ABI_PRIVATE UTL_INLINE_CXX17 constexpr size_t type_set_mask = 0x1F;
__UTL_ABI_PRIVATE
    UTL_INLINE_CXX17 constexpr size_t packed_storage_bits = sizeof(type_set_t) * CHAR_BIT;
__UTL_ABI_PRIVATE UTL_INLINE_CXX17 constexpr size_t unpacked_arg_storage_threshold =
    packed_storage_bits / max_bits;

template <typename Context, typename A0, typename... Args>
__UTL_HIDE_FROM_ABI UTL_CONSTEVAL type_set_t make_type_set(unsigned shift = 0) noexcept {
    return (to_type_tag<Context, A0>() << shift) | make_type_set<Context, Args...>(shift + 1);
}

template <typename Context, size_t N>
struct packed_storage {
    arg_union<Context> data[N];
    type_set_t type_set;

    template <typename... Args>
    __UTL_HIDE_FROM_ABI explicit inline constexpr packed_storage(Args&... args) noexcept
        : data{args...}
        , type_set{make_type_set<Context, Args...>()} {}
};

template <typename Context>
struct packed_storage<Context, 0> {
    type_set_t type_set = type_set_t::none;
};

template <typename Context, size_t N>
struct unpacked_storage {
    basic_format_arg<Context> data[N];

    template <typename... Args>
    __UTL_HIDE_FROM_ABI explicit inline constexpr unpacked_storage(Args&... args) noexcept
        : data{args...} {}
};

template <typename Context, size_t N>
using storage_base = __UTL conditional_t<(N <= unpacked_arg_storage_threshold),
    packed_storage<Context, N>, unpacked_storage<Context, N>>;

template <typename Context, size_t N>
struct storage_type : storage_base<Context, N> {
private:
    using base_type = storage_base<Context, N>;

public:
    template <typename... Args UTL_CONSTRAINT_CXX11(sizeof...(Args) == N)>
    UTL_CONSTRAINT_CXX20(sizeof...(Args) == N)
    __UTL_HIDE_FROM_ABI explicit constexpr storage_type(Args&... args) noexcept
        : base_type{args...} {}
};
} // namespace format
} // namespace details

template <typename Context = format_context, typename Args>
UTL_ATTRIBUTES(_HIDE_FROM_ABI, NODISCARD) details::format::storage_type<Context, Args...> make_format_args(
    Args&... args) noexcept {
    return details::format::storage_type<Context, sizeof...(Args)>{args...};
}

template <typename Context = wformat_context, typename Args>
UTL_ATTRIBUTES(_HIDE_FROM_ABI, NODISCARD) details::format::storage_type<Context, Args...> make_wformat_args(
    Args&... args) noexcept {
    return details::format::storage_type<Context, sizeof...(Args)>{args...};
}

template <typename Context>
class basic_format_args {
public:
    template <size_t N>
    __UTL_HIDE_FROM_ABI inline constexpr basic_format_args(
        details::format::unpacked_storage<Context, N> const& unpacked UTL_LIFETIMEBOUND) noexcept
        : args_{unpacked.data}
        , size_{N} {}
    template <size_t N>
    __UTL_HIDE_FROM_ABI inline constexpr basic_format_args(
        details::format::packed_storage<Context, N> const& packed UTL_LIFETIMEBOUND) noexcept
        : union_{packed.data}
        , type_set_{packed.type_set}
        , size_{N} {}

    __UTL_HIDE_FROM_ABI inline constexpr size_t size() const noexcept { return size_; }

    __UTL_HIDE_FROM_ABI inline constexpr basic_format_arg<Context> get(size_t idx) const noexcept {
        if (idx >= size_) {
            return basic_format_arg<Context>{};
        }

        if (size_ > details::format::unpacked_arg_storage_threshold) {
            return args_[idx];
        }

        return basic_format_arg<Context>{union_[idx], type(idx)};
    }

private:
    __UTL_HIDE_FROM_ABI inline constexpr type_tag_t type(size_t idx) const noexcept {
        return (static_cast<size_t>(type_set_mask) << idx) & static_cast<size_t>(type_set_);
    }

    union {
        struct {
            details::format::arg_union<Context>* union_;
            type_set_t type_set_;
        };
        basic_format_arg<Context>* args_;
    };
    size_t size_;
};

UTL_NAMESPACE_END
