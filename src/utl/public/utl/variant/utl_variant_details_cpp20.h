// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#if !defined(UTL_VARIANT_PRIVATE_HEADER_GUARD)
#  error "Private header accessed"
#endif
#if !UTL_CXX20
#  error "Invalid header accessed"
#endif

#include "utl/variant/utl_variant_fwd.h"

#include "utl/functional/utl_invoke.h"
#include "utl/memory/utl___UTL addressof.h"
#include "utl/memory/utl_construct_at.h"
#include "utl/memory/utl_destroy_at.h"
#include "utl/type_traits/utl_constants.h"
#include "utl/type_traits/utl_declval.h"
#include "utl/type_traits/utl_enable_if.h"
#include "utl/type_traits/utl_invoke.h"
#include "utl/type_traits/utl_is_copy_assignable.h"
#include "utl/type_traits/utl_is_copy_constructible.h"
#include "utl/type_traits/utl_is_destructible.h"
#include "utl/type_traits/utl_is_explicit_constructible.h"
#include "utl/type_traits/utl_is_move_assignable.h"
#include "utl/type_traits/utl_is_move_constructible.h"
#include "utl/type_traits/utl_is_nothrow_assignable.h"
#include "utl/type_traits/utl_is_nothrow_constructible.h"
#include "utl/type_traits/utl_is_nothrow_copy_assignable.h"
#include "utl/type_traits/utl_is_nothrow_copy_constructible.h"
#include "utl/type_traits/utl_is_nothrow_default_constructible.h"
#include "utl/type_traits/utl_is_nothrow_move_assignable.h"
#include "utl/type_traits/utl_is_nothrow_move_constructible.h"
#include "utl/type_traits/utl_is_trivially_constructible.h"
#include "utl/type_traits/utl_is_trivially_copy_assignable.h"
#include "utl/type_traits/utl_is_trivially_copy_constructible.h"
#include "utl/type_traits/utl_is_trivially_destructible.h"
#include "utl/type_traits/utl_is_trivially_move_assignable.h"
#include "utl/type_traits/utl_is_trivially_move_constructible.h"
#include "utl/type_traits/utl_is_void.h"
#include "utl/type_traits/utl_logical_traits.h"
#include "utl/type_traits/utl_remove_cvref.h"
#include "utl/type_traits/utl_template_list.h"
#include "utl/utility/utl_conditional_overlappable.h"
#include "utl/utility/utl_sequence.h"
#include "utl/variant/utl_variant_common.h"

UTL_NAMESPACE_BEGIN

namespace details {
namespace variant {

template <typename...>
union multi_union;

template <typename Head, typename... Tail>
union multi_union<Head, Tail...> {
    using first_type = Head;
    using second_type = __UTL conditional_t<(sizeof...(Tail) > 1), multi_union<Tail...>,
        template_element_t<1, multi_union>>;

    __UTL_HIDE_FROM_ABI static constexpr bool is_last_union = (sizeof...(Tail) == 1);

    __UTL_HIDE_FROM_ABI explicit(
        __UTL is_explicit_constructible_v<Head>) inline constexpr multi_union() noexcept( __UTL
            is_nothrow_default_constructible_v<Head>)
    requires __UTL is_default_constructible_v<Head>
    = default;

    __UTL_HIDE_FROM_ABI inline constexpr multi_union(multi_union const&) = delete;
    __UTL_HIDE_FROM_ABI inline constexpr multi_union(multi_union const&) noexcept(
        __UTL is_nothrow_copy_constructible_v<first_type> &&
        __UTL is_nothrow_copy_constructible_v<second_type>)
    requires __UTL is_copy_constructible_v<first_type> &&
        __UTL is_copy_constructible_v<second_type> &&
        __UTL is_trivially_copy_constructible_v<first_type> &&
        __UTL is_trivially_copy_constructible_v<second_type>
    = default;
    __UTL_HIDE_FROM_ABI inline constexpr multi_union(multi_union&&) = delete;
    __UTL_HIDE_FROM_ABI inline constexpr multi_union(multi_union&&) noexcept(
        __UTL is_nothrow_move_constructible_v<first_type> &&
        __UTL is_nothrow_move_constructible_v<second_type>)
    requires __UTL is_move_constructible_v<first_type> &&
        __UTL is_move_constructible_v<second_type> &&
        __UTL is_trivially_move_constructible_v<first_type> &&
        __UTL is_trivially_move_constructible_v<second_type>
    = default;
    __UTL_HIDE_FROM_ABI inline constexpr multi_union& operator=(multi_union const&) = delete;
    __UTL_HIDE_FROM_ABI inline constexpr multi_union& operator=(multi_union const&) noexcept(
        __UTL is_nothrow_copy_assignable_v<first_type> &&
        __UTL is_nothrow_copy_assignable_v<second_type>)
    requires __UTL is_copy_assignable_v<first_type> && __UTL is_copy_assignable_v<second_type> &&
        __UTL is_trivially_copy_assignable_v<first_type> &&
        __UTL is_trivially_copy_assignable_v<second_type>
    = default;
    __UTL_HIDE_FROM_ABI inline constexpr multi_union& operator=(multi_union&&) = delete;
    __UTL_HIDE_FROM_ABI inline constexpr multi_union& operator=(multi_union&&) noexcept(
        __UTL is_nothrow_move_assignable_v<first_type> &&
        __UTL is_nothrow_move_assignable_v<second_type>)
    requires __UTL is_move_assignable_v<first_type> && __UTL is_move_assignable_v<second_type> &&
        __UTL is_trivially_move_assignable_v<first_type> &&
        __UTL is_trivially_move_assignable_v<second_type>
    = default;

    template <typename... Args>
    requires __UTL is_constructible_v<first_type, Args...>
    __UTL_HIDE_FROM_ABI explicit inline constexpr multi_union(__UTL in_place_type_t<first_type>,
        Args&&... args) noexcept(__UTL is_nothrow_constructible_v<first_type, Args...>)
        : first{__UTL forward<Args>(args)...} {}

    template <typename... Args>
    requires __UTL is_constructible_v<first_type, Args...>
    __UTL_HIDE_FROM_ABI explicit inline constexpr multi_union(__UTL in_place_index_t<0>,
        Args&&... args) noexcept(__UTL is_nothrow_constructible_v<first_type, Args...>)
        : first{__UTL forward<Args>(args)...} {}

    template <typename F, typename... Args>
    requires __UTL is_nothrow_invocable_r_v<first_type, F, Args...>
    __UTL_HIDE_FROM_ABI explicit inline constexpr multi_union(generator_index_t<0>, F&& f,
        Args&&... args) noexcept(__UTL is_nothrow_invocable_v<F, Args...>)
        : first{__UTL invoke_r<first_type>(__UTL forward<F>(f), __UTL forward<Args>(args)...)} {}

    template <typename F, typename... Args>
    requires __UTL is_nothrow_invocable_r_v<first_type, F, Args...>
    __UTL_HIDE_FROM_ABI explicit inline constexpr multi_union(generator_type_t<first_type>, F&& f,
        Args&&... args) noexcept(__UTL is_nothrow_invocable_v<F, Args...>)
        : first{__UTL invoke_r<first_type>(__UTL forward<F>(f), __UTL forward<Args>(args)...)} {}

    template <typename U, typename... Args>
    requires (!is_last_union &&
        __UTL is_constructible_v<second_type, __UTL in_place_type_t<U>, Args...>)
    __UTL_HIDE_FROM_ABI explicit inline constexpr multi_union(__UTL in_place_type_t<U> tag,
        Args&&... args) noexcept(__UTL is_nothrow_constructible_v<second_type, in_place_type_t<U>,
        Args...>)
        : second{tag, __UTL forward<Args>(args)...} {}

    template <size_t N, typename... Args>
    requires (!is_last_union &&
        __UTL is_constructible_v<second_type, __UTL in_place_index_t<N - 1>, Args...>)
    __UTL_HIDE_FROM_ABI explicit inline constexpr multi_union(__UTL in_place_index_t<N>,
        Args&&... args) noexcept(__UTL is_nothrow_constructible_v<second_type,
        __UTL in_place_index_t<N>, Args...>)
        : second{__UTL in_place_index<N - 1>, __UTL forward<Args>(args)...} {}

    template <size_t N, typename F, typename... Args>
    requires (!is_last_union &&
        __UTL is_constructible_v<second_type, generator_index_t<N - 1>, F, Args...>)
    __UTL_HIDE_FROM_ABI explicit inline constexpr multi_union(generator_index_t<N>, F&& f,
        Args&&... args) noexcept(__UTL is_nothrow_invocable_v<F, Args...>)
        : second{generator_index<N - 1>, __UTL forward<F>(f), __UTL forward<Args>(args)...} {}

    template <typename U, typename F, typename... Args>
    requires (
        !is_last_union && __UTL is_constructible_v<second_type, generator_type_t<U>, F, Args...>)
    __UTL_HIDE_FROM_ABI explicit inline constexpr multi_union(generator_type_t<U> tag, F&& f,
        Args&&... args) noexcept(__UTL is_nothrow_invocable_v<F, Args...>)
        : second{tag, __UTL forward<F>(f), __UTL forward<Args>(args)...} {}

    template <typename... Args>
    requires (is_last_union && __UTL is_constructible_v<second_type, Args...>)
    __UTL_HIDE_FROM_ABI explicit inline constexpr multi_union(__UTL in_place_type_t<second_type>,
        Args&&... args) noexcept(__UTL is_nothrow_constructible_v<second_type, Args...>)
        : second{__UTL forward<Args>(args)...} {}

    template <typename... Args>
    requires (is_last_union && __UTL is_constructible_v<second_type, Args...>)
    __UTL_HIDE_FROM_ABI explicit inline constexpr multi_union(__UTL in_place_index_t<1>,
        Args&&... args) noexcept(__UTL is_nothrow_constructible_v<second_type, Args...>)
        : second{__UTL forward<Args>(args)...} {}

    template <typename F, typename... Args>
    requires (is_last_union && __UTL is_nothrow_invocable_r_v<second_type, F, Args...>)
    __UTL_HIDE_FROM_ABI explicit inline constexpr multi_union(generator_index_t<1>, F&& f,
        Args&&... args) noexcept(__UTL is_nothrow_invocable_v<F, Args...>)
        : second{__UTL invoke_r<second_type>(__UTL forward<F>(f), __UTL forward<Args>(args)...)} {}

    template <typename F, typename... Args>
    requires (is_last_union && __UTL is_nothrow_invocable_r_v<second_type, F, Args...>)
    __UTL_HIDE_FROM_ABI explicit inline constexpr multi_union(generator_type_t<second_type>, F&& f,
        Args&&... args) noexcept(__UTL is_nothrow_invocable_v<F, Args...>)
        : second{__UTL invoke_r<second_type>(__UTL forward<F>(f), __UTL forward<Args>(args)...)} {}

    __UTL_HIDE_FROM_ABI inline constexpr ~multi_union() noexcept
    requires __UTL is_trivially_destructible_v<first_type> &&
        __UTL is_trivially_destructible_v<second_type>
    = default;
    __UTL_HIDE_FROM_ABI inline constexpr ~multi_union() noexcept {}

#if UTL_CXX23
    template <size_t I, typename Self>
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, FLATTEN, NODISCARD) inline constexpr decltype(auto) get(
        this Self&& self) noexcept {
        static_assert(I <= sizeof...(Tail));
        if constexpr (I == 0) {
            return __UTL forward_like<Self>(self.first);
        } else if constexpr (is_last_union) {
            return __UTL forward_like<Self>(self.second);
        } else {
            return __UTL forward_like<Self>(self.second).template get<I - 1>();
        }
    }

#else

    template <size_t I>
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, FLATTEN, NODISCARD) inline constexpr decltype(auto) get() const& noexcept {
        static_assert(I <= sizeof...(Tail));
        if constexpr (I == 0) {
            return first;
        } else if constexpr (is_last_union) {
            return second;
        } else {
            return second.template get<I - 1>();
        }
    }

    template <size_t I>
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, FLATTEN, NODISCARD) inline constexpr decltype(auto) get() & noexcept {
        static_assert(I <= sizeof...(Tail));
        if constexpr (I == 0) {
            return first;
        } else if constexpr (is_last_union) {
            return second;
        } else {
            return second.template get<I - 1>();
        }
    }

    template <size_t I>
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, FLATTEN, NODISCARD) inline constexpr decltype(auto) get() const&& noexcept {
        static_assert(I <= sizeof...(Tail));
        if constexpr (I == 0) {
            return __UTL move(first);
        } else if constexpr (is_last_union) {
            return __UTL move(second);
        } else {
            return __UTL move(second).template get<I - 1>();
        }
    }

    template <size_t I>
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, FLATTEN, NODISCARD) inline constexpr decltype(auto) get() && noexcept {
        static_assert(I <= sizeof...(Tail));
        if constexpr (I == 0) {
            return __UTL move(first);
        } else if constexpr (is_last_union) {
            return __UTL move(second);
        } else {
            return __UTL move(second).template get<I - 1>();
        }
    }

#endif

    UTL_ATTRIBUTE(NO_UNIQUE_ADDRESS) first_type first;
    UTL_ATTRIBUTE(NO_UNIQUE_ADDRESS) second_type second;
};

template <typename T>
__UTL_HIDE_FROM_ABI inline constexpr auto jump_table_for =
    []<size_t... Is>(__UTL index_sequence<Is...>) { return jump_table<Is...>{}; }(
        __UTL make_index_sequence<template_size_v<T>>{});

template <typename T, typename U>
__UTL_HIDE_FROM_ABI inline constexpr T make_from_multi_union(size_t index, U&& arg) noexcept(
    []<size_t... Is>(__UTL index_sequence<Is...>) {
        return (... &&
            __UTL is_nothrow_constructible_v<T, __UTL in_place_index_t<Is>,
                copy_cvref_t<U, template_element_t<Is, __UTL remove_cvref_t<U>>>>);
    }(__UTL make_index_sequence<template_size_v<T>>{})) {
    static_assert(template_size_v<T> == template_size_v<U>);
    return jump_table_for<U>(
        [&]<size_t I>(size_constant<I>) {
            return T{__UTL in_place_index<I>, __UTL forward<U>(arg).template get<I>()};
        },
        index);
}

template <typename... Ts>
class variant_base {
    using union_type = multi_union<Ts..., valueless_t>;
    using index_type = unsigned char;

    static_assert(sizeof...(Ts) < static_cast<index_type>(-1), "limit exceeded");

    __UTL_HIDE_FROM_ABI static constexpr bool place_index_in_tail =
        details::fits_in_tail_padding_v<union_type, index_type>;
    __UTL_HIDE_FROM_ABI static constexpr bool allow_external_overlap = !place_index_in_tail;

    struct container {
        template <typename T, typename... Args>
        __UTL_HIDE_FROM_ABI inline constexpr container(__UTL in_place_type_t<T> tag, Args&&... args)
            : union_{__UTL in_place, tag, __UTL forward<Args>(args)...}
            , index_{template_index_v<T, union_type>} {}

        template <size_t I, typename... Args>
        __UTL_HIDE_FROM_ABI inline constexpr container(
            __UTL in_place_index_t<I> tag, Args&&... args)
            : union_{__UTL in_place, tag, __UTL forward<Args>(args)...}
            , index_{I} {}

        template <typename T, typename F, typename... Args>
        __UTL_HIDE_FROM_ABI inline constexpr container(
            generator_type_t<T> tag, F&& callable, Args&&... args)
            : union_{__UTL in_place, tag, __UTL forward<F>(callable), __UTL forward<Args>(args)...}
            , index_{template_index_v<T, union_type>} {}

        template <size_t I, typename F, typename... Args>
        __UTL_HIDE_FROM_ABI inline constexpr container(
            generator_index_t<I> tag, F&& callable, Args&&... args)
            : union_{__UTL in_place, tag, __UTL forward<F>(callable), __UTL forward<Args>(args)...}
            , index_{I} {}

        template <typename U>
        __UTL_HIDE_FROM_ABI inline constexpr container(dispatch_t, size_t index, U&& arg) noexcept(
            noexcept(make_from_multi_union<union_type>(index, __UTL declval<U>())))
        requires allow_external_overlap
            : union_{generate_in_place,
                  [&]() {
                      return make_from_multi_union<union_type>(index, __UTL forward<U>(arg));
                  }}
            , index_(index) {}

        __UTL_HIDE_FROM_ABI inline constexpr container(container const&) = delete;
        __UTL_HIDE_FROM_ABI inline constexpr container(container const&) noexcept
        requires ((... && __UTL is_copy_constructible_v<Ts>) &&
                     (... && __UTL is_trivially_copy_constructible_v<Ts>))
        = default;
        __UTL_HIDE_FROM_ABI inline constexpr container(container&&) = delete;
        __UTL_HIDE_FROM_ABI inline constexpr container(container&&) noexcept
        requires ((... && __UTL is_move_constructible_v<Ts>) &&
                     (... && __UTL is_trivially_move_constructible_v<Ts>))
        = default;
        __UTL_HIDE_FROM_ABI inline constexpr container& operator=(container const&) = delete;
        __UTL_HIDE_FROM_ABI inline constexpr container& operator=(container const&) noexcept
        requires ((... && __UTL is_copy_assignable_v<Ts>) &&
                     (... && __UTL is_trivially_copy_assignable_v<Ts>))
        = default;
        __UTL_HIDE_FROM_ABI inline constexpr container& operator=(container&&) = delete;
        __UTL_HIDE_FROM_ABI inline constexpr container& operator=(container&&) noexcept
        requires ((... && __UTL is_move_assignable_v<Ts>) &&
                     (... && __UTL is_trivially_move_assignable_v<Ts>))
        = default;

        __UTL_HIDE_FROM_ABI inline constexpr ~container() noexcept
        requires ((... && __UTL is_trivially_destructible_v<Ts>))
        = default;
        __UTL_HIDE_FROM_ABI inline constexpr ~container() noexcept
        requires ((... || !__UTL is_trivially_destructible_v<Ts>))
        {
            destroy_member();
        }

        __UTL_HIDE_FROM_ABI inline constexpr void destroy_union() noexcept
        requires (allow_external_overlap && (... && __UTL is_trivially_destructible_v<Ts>))
        {
            __UTL destroy_at(__UTL addressof(union_.data));
        }

        __UTL_HIDE_FROM_ABI inline constexpr void destroy_union() noexcept
        requires (allow_external_overlap && (... || !__UTL is_trivially_destructible_v<Ts>))
        {
            destroy_member();
            __UTL destroy_at(__UTL addressof(union_.data));
        }

        template <typename U, typename... Args>
        __UTL_HIDE_FROM_ABI inline constexpr template_element_t<I, union_type>* construct_union(
            __UTL in_place_type_t<U> tag,
            Args&&... args) noexcept(__UTL is_nothrow_constructible_v<U, Args...>)
        requires (allow_external_overlap)
        {
            static_assert(template_index_v<U, union_type> < template_size_v<union_type>);
            auto ptr =
                __UTL construct_at(__UTL addressof(union_.data), tag, __UTL forward<Args>(args)...);
            index_ = template_index_v<U, union_type>;
            return ptr;
        }

        template <size_t I, typename... Args>
        __UTL_HIDE_FROM_ABI inline constexpr template_element_t<I, union_type>*
        construct_union(__UTL in_place_index_t<I> tag, Args&&... args) noexcept(
            __UTL is_nothrow_constructible_v<template_element_t<I, union_type>, Args...>)
        requires (allow_external_overlap)
        {
            static_assert(I < template_size_v<union_type>);
            auto ptr =
                __UTL construct_at(__UTL addressof(union_.data), tag, __UTL forward<Args>(args)...);
            index_ = I;
            return ptr;
        }

        UTL_ATTRIBUTES(NO_UNIQUE_ADDRESS) conditionally_overlapable<place_index_in_tail, union_type> union_;
        UTL_ATTRIBUTES(NO_UNIQUE_ADDRESS) index_type index_;

    private:
        __UTL_HIDE_FROM_ABI inline constexpr void destroy_member() noexcept {
            jump_table_for<union_type>(
                []<size_t I>(size_constant<I>) {
                    __UTL destroy_at(__UTL addressof(union_.data.template get<I>()));
                },
                static_cast<size_t>(index_));
        }
    };

    template <typename U>
    __UTL_HIDE_FROM_ABI static inline constexpr container make_container(
        size_t index, U&& arg) noexcept([]<size_t... Is>(__UTL index_sequence<Is...>) {
        return (... &&
            __UTL is_nothrow_constructible_v<container, __UTL in_place_index_t<Is>,
                copy_cvref_t<U, template_element_t<Is, __UTL remove_cvref_t<U>>>>);
    }(__UTL make_index_sequence<template_size_v<T>>{}))
    requires place_index_in_tail)
    {
        static_assert(template_size_v<union_type> == template_size_v<U>);
        return jump_table_for<union_type>(
            [&]<size_t I>(size_constant<I>) {
                return container{__UTL in_place_index<I>, __UTL forward<U>(arg).template get<I>()};
            },
            index);
    }

public:
    __UTL_HIDE_FROM_ABI inline constexpr ~variant_base() noexcept = default;
    __UTL_HIDE_FROM_ABI inline constexpr variant_base(variant_base const&) = delete;
    __UTL_HIDE_FROM_ABI inline constexpr variant_base(variant_base const&) noexcept(
        (... && __UTL is_nothrow_copy_constructible_v<Ts>))
    requires ((... && __UTL is_copy_constructible_v<Ts>) &&
                 (... && __UTL is_trivially_copy_constructible_v<Ts>))
    = default;

    __UTL_HIDE_FROM_ABI inline constexpr variant_base(variant_base const& other) noexcept(
        (... && __UTL is_nothrow_copy_constructible_v<Ts>))
    requires ((... && __UTL is_copy_constructible_v<Ts>) &&
        !(... && __UTL is_trivially_copy_constructible_v<Ts>))
        : variant_base(variant_dispatch, other.index(), other.union_ref()) {}

    __UTL_HIDE_FROM_ABI inline constexpr variant_base(variant_base&&) = delete;
    __UTL_HIDE_FROM_ABI inline constexpr variant_base(variant_base&&) noexcept
    requires ((... && __UTL is_move_constructible_v<Ts>) &&
                 (... && __UTL is_trivially_move_constructible_v<Ts>))
    = default;

    __UTL_HIDE_FROM_ABI inline constexpr variant_base(variant_base&& other) noexcept(
        (... && __UTL is_nothrow_move_constructible_v<Ts>))
    requires ((... && __UTL is_move_constructible_v<Ts>) &&
        !(... && __UTL is_trivially_move_constructible_v<Ts>))
        : variant_base(variant_dispatch, other.index(), __UTL move(other.union_ref())) {}

    __UTL_HIDE_FROM_ABI inline constexpr variant_base& operator=(variant_base const&) = delete;
    __UTL_HIDE_FROM_ABI inline constexpr variant_base& operator=(variant_base const&) noexcept
    requires ((... && __UTL is_copy_assignable_v<Ts>) &&
                 (... && __UTL is_trivially_copy_assignable_v<Ts>))
    = default;
    __UTL_HIDE_FROM_ABI inline constexpr variant_base&
    operator=(variant_base const& other) noexcept(
        (... && __UTL is_nothrow_copy_assignable_v<Ts>)&&(
            ... && __UTL is_nothrow_copy_constructible_v<Ts>))
    requires ((... && __UTL is_copy_assignable_v<Ts>) &&
        !(... && __UTL is_trivially_copy_assignable_v<Ts>))
    {
        if (this->index() != other.index()) {
            jump_table_for<union_type>(
                [&]<size_t I>(size_constant<I>) {
                    this->reinitialize_value<I>(other.template value_ref<I>());
                },
                other.index());
        } else {
            jump_table_for<union_type>(
                [&]<size_t I>(size_constant<I>) {
                    this->template value_ref<I>() = other.template value_ref<I>();
                },
                other.index());
        }

        return *this;
    }

    __UTL_HIDE_FROM_ABI inline constexpr variant_base& operator=(variant_base&&) = delete;
    __UTL_HIDE_FROM_ABI inline constexpr variant_base& operator=(variant_base&&) noexcept
    requires ((... && __UTL is_move_assignable_v<Ts>) &&
                 (... && __UTL is_trivially_move_assignable_v<Ts>))
    = default;
    __UTL_HIDE_FROM_ABI inline constexpr variant_base& operator=(variant_base&& other) noexcept(
        (... && __UTL is_nothrow_move_assignable_v<Ts>)&&(
            ... && __UTL is_nothrow_move_constructible_v<Ts>))
    requires ((... && __UTL is_move_assignable_v<Ts>) &&
        !(... && __UTL is_trivially_move_assignable_v<Ts>))
    {
        if (this->index() != other.index()) {
            jump_table_for<union_type>(
                [&]<size_t I>(size_constant<I>) {
                    this->reinitialize_value<I>(__UTL move(other).template value_ref<I>());
                },
                other.index());
        } else {
            jump_table_for<union_type>(
                [&]<size_t I>(size_constant<I>) {
                    this->template value_ref<I>() = __UTL move(other).template value_ref<I>();
                },
                other.index());
        }

        return *this;
    }

protected:
    template <typename U, typename... Args>
    __UTL_HIDE_FROM_ABI inline constexpr explicit variant_base(__UTL in_place_type_t<U> tag,
        Args&&... args) noexcept(__UTL is_nothrow_constructible_v<container,
        __UTL in_place_type_t<U>, Args...>)
        : container_{__UTL in_place, tag, __UTL forward<Args>(args)...} {}

    template <size_t I, typename... Args>
    __UTL_HIDE_FROM_ABI inline constexpr explicit variant_base( __UTL in_place_index_t<I> tag,
        Args&&... args) noexcept(is_nothrow_constructible_v<container, __UTL in_place_index_t<I>,
        Args...>)
        : container_{__UTL in_place, tag, __UTL forward<Args>(args)...} {}

    template <typename U, typename F, typename... Args>
    __UTL_HIDE_FROM_ABI inline constexpr explicit variant_base(generator_type_t<U> tag,
        F&& callable, Args&&... args) noexcept(__UTL is_nothrow_constructible_v<container,
        generator_type_t<U>, Args...>)
        : container_{
              __UTL in_place, tag, __UTL forward<F>(callable), __UTL forward<Args>(args)...} {}

    template <size_t I, typename F, typename... Args>
    __UTL_HIDE_FROM_ABI inline constexpr explicit variant_base(generator_index_t<I> tag,
        F&& callable, Args&&... args) noexcept(is_nothrow_constructible_v<container,
        generator_index_t<I>, F, Args...>)
        : container_{
              __UTL in_place, tag, __UTL forward<F>(callable), __UTL forward<Args>(args)...} {}

    __UTL_HIDE_FROM_ABI inline constexpr size_t index() const noexcept {
        return container_.data.index_;
    }

    UTL_ATTRIBUTES(_HIDE_FROM_ABI, NODISCARD, ALWAYS_INLINE) inline constexpr decltype(auto)
    union_ref() const& noexcept {
        return container_.data;
    }

    UTL_ATTRIBUTES(_HIDE_FROM_ABI, NODISCARD, ALWAYS_INLINE) inline constexpr decltype(auto)
    union_ref() & noexcept {
        return container_.data;
    }

    UTL_ATTRIBUTES(_HIDE_FROM_ABI, NODISCARD, ALWAYS_INLINE) inline constexpr decltype(auto)
    union_ref() const&& noexcept {
        return __UTL move(container_.data);
    }

    UTL_ATTRIBUTES(_HIDE_FROM_ABI, NODISCARD, ALWAYS_INLINE) inline constexpr decltype(auto)
    union_ref() && noexcept {
        return __UTL move(container_.data);
    }

    template <size_t I>
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, NODISCARD, ALWAYS_INLINE) inline constexpr decltype(auto)
    value_ref() const& noexcept {
        static_assert(I < template_size_v<union_type>);
        return union_ref().template get<I>();
    }

    template <size_t I>
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, NODISCARD, ALWAYS_INLINE) inline constexpr decltype(auto)
    value_ref() & noexcept {
        static_assert(I < template_size_v<union_type>);
        return union_ref().template get<I>();
    }

    template <size_t I>
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, NODISCARD, ALWAYS_INLINE) inline constexpr decltype(auto)
    value_ref() const&& noexcept {
        static_assert(I < template_size_v<union_type>);
        return __UTL move(union_ref().template get<I>());
    }

    template <size_t I>
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, NODISCARD, ALWAYS_INLINE) inline constexpr decltype(auto)
    value_ref() && noexcept {
        static_assert(I < template_size_v<union_type>);
        return __UTL move(union_ref().template get<I>());
    }

    template <size_t I, typename... Args>
    __UTL_HIDE_FROM_ABI inline constexpr auto reinitialize_value(Args&&... args) noexcept(
        __UTL is_nothrow_constructible_v<template_element_t<I, union_type>, Args...>) {
        using target_type = template_element_t<I, union_type>;

        destroy();
        if constexpr (__UTL is_nothrow_constructible_v<target_type, Args...>) {
            return construct_value<I>(__UTL forward<Args>(args)...);
        } else UTL_TRY {
            return construct_value<I>(__UTL forward<Args>(args)...);
        } UTL_CATCH(...) {
            construct_value<sizeof...(Ts)>();
            UTL_RETHROW();
        }
    }

    template <size_t I, typename F, typename... Args>
    __UTL_HIDE_FROM_ABI inline constexpr auto
    regenerate_value(F&& callable, Args&&... args) noexcept(
        __UTL is_nothrow_invocable_r_v<template_element_t<I, union_type>, F, Args...>) {
        using target_type = template_element_t<I, union_type>;

        destroy();
        if constexpr (__UTL is_nothrow_invocable_r_v<template_element_t<I, union_type>, F,
                          Args...>) {
            return generate_value<I>(__UTL forward<F>(callable), __UTL forward<Args>(args)...);
        } else UTL_TRY {
            return generate_value<I>(__UTL forward<F>(callable), __UTL forward<Args>(args)...);
        } UTL_CATCH(...) {
            construct_value<sizeof...(Ts)>();
            UTL_RETHROW();
        }
    }

private:
    template <typename U>
    __UTL_HIDE_FROM_ABI inline constexpr variant_base(dispatch_t tag, size_t index,
        U&& arg) noexcept(__UTL is_nothrow_constructible_v<container, dispatch_t, size_t, U>)
    requires (allow_external_overlap)
        : container_{__UTL in_place, tag, index, __UTL forward<U>(arg)} {}

    template <typename U>
    __UTL_HIDE_FROM_ABI inline constexpr variant_base(dispatch_t, size_t index, U&& arg) noexcept(
        noexcept(make_container(index, __UTL declval<U>())))
    requires place_index_in_tail
        : container_{generate_in_place,
              [&]() { return make_container(index, __UTL forward<U>(arg)); }} {}

    template <size_t I, typename... Args>
    __UTL_HIDE_FROM_ABI inline constexpr auto construct_value(Args&&... args) noexcept(
        __UTL is_nothrow_constructible_v<template_element_t<I, union_type>, Args...>) {
        if constexpr (place_index_in_tail) {
            __UTL construct_at(__UTL addressof(container_.data), __UTL in_place_index<I>,
                __UTL forward<Args>(args)...);
            return __UTL addressof(value_ref<I>());
        } else {
            return container_.data.construct_union(
                __UTL in_place_index<I>, __UTL forward<Args>(args)...);
        }
    }

    template <size_t I, typename F, typename... Args>
    __UTL_HIDE_FROM_ABI inline constexpr auto generate_value(F&& callable, Args&&... args) noexcept(
        __UTL is_nothrow_invocable_r_v<template_element_t<I, union_type>, F, Args...>) {
        if constexpr (place_index_in_tail) {
            __UTL construct_at(__UTL addressof(container_.data), generator_index<I>,
                __UTL forward<F>(callable), __UTL forward<Args>(args)...);
            return __UTL addressof(value_ref<I>());
        } else {
            return container_.data.construct_union(
                generator_index<I>, __UTL forward<F>(callable), __UTL forward<Args>(args)...);
        }
    }

    __UTL_HIDE_FROM_ABI inline constexpr void destroy() noexcept {
        if constexpr (place_index_in_tail) {
            __UTL destroy_at(__UTL addressof(container_.data));
        } else {
            container_.data.destroy_union();
        }
    }

    UTL_ATTRIBUTES(NO_UNIQUE_ADDRESS) conditionally_overlapable<allow_external_overlap, container> container_;
};

} // namespace variant
} // namespace details

UTL_NAMESPACE_END
