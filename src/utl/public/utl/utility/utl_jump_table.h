// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/concepts/utl_convertible_to.h"
#include "utl/concepts/utl_semiregular.h"
#include "utl/type_traits/utl_constants.h"
#include "utl/type_traits/utl_invoke.h"
#include "utl/type_traits/utl_is_enum.h"
#include "utl/type_traits/utl_is_integral.h"
#include "utl/type_traits/utl_is_void.h"
#include "utl/type_traits/utl_type_identity.h"
#include "utl/utility/utl_sequence.h"

UTL_NAMESPACE_BEGIN

template <typename T, T... Ns>
class jump_table;

template <typename T>
class jump_table<T> {
public:
    template <T N, T... Others>
    __UTL_HIDE_FROM_ABI static constexpr jump_table<T, N, Others...> add_case() {
        return {};
    }
};

namespace details {

template <typename T, typename... Ts UTL_CONSTRAINT_CXX11(
    UTL_TRAIT_is_void(T) || ... || UTL_TRAIT_is_void(Ts))>
UTL_CONSTRAINT_CXX20(__UTL is_void_v<T> || ... || __UTL is_void_v<Ts>)
__UTL_HIDE_FROM_ABI auto multi_return_impl(int) noexcept -> type_identity<T>;

template <typename... Ts>
__UTL_HIDE_FROM_ABI auto multi_return_impl(float) noexcept -> common_reference<Ts...>;

template <typename... Ts>
using multi_return_t UTL_NODEBUG = decltype(multi_return_impl<Ts...>(0));

} // namespace details

template <typename T, T... Ns>
class __UTL_ABI_PUBLI jump_table<T, Ns...> {
    static_assert(
#if UTL_CXX20
        semiregular<T> &&
            requires(T value) {
                [](T value, __UTL integral_constant<T, (..., Ns)> first) {
                    switch (value) {
                    case (first.value):
                        return 0;
                    default:
                        return 1;
                    }
                }(value, {});
            }
#else
        UTL_TRAIT_is_integral(T) || UTL_TRAIT_is_enum(T)
#endif
        ,
        "Invalid jump table index type");

    __UTL_HIDE_FROM_ABI static constexpr size_t size = sizeof...(Ns);

    __UTL_HIDE_FROM_ABI static UTL_CONSTEVAL T get_value(size_t idx) noexcept {
        T const values[]{Ns...};
        return values[idx];
    }

    using first_type UTL_NODEBUG = __UTL integral_constant<T, get_value(0)>;
    template <size_t I>
    using ith_type UTL_NODEBUG = __UTL integral_constant<T, get_value(I)>;

public:
    template <typename F, typename... Args>
    using result_type UTL_NODEBUG = __UTL conditional_t<UTL_TRAIT_is_invocable(F, T, Args...),
        details::multi_return_t<__UTL invoke_result_t<F, T, Args...>,
            __UTL invoke_result_t<F, __UTL integral_constant<T, Ns>, Args...>...>,
        details::multi_return_t<
            __UTL invoke_result_t<F, __UTL integral_constant<T, Ns>, Args...>...>>;

private:
    template <typename... Args, UTL_CONCEPT_CXX20(invocable<T, Args...>) F UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_invocable(F, T, Args...))>
    __UTL_HIDE_FROM_ABI static constexpr auto default_(F&& callable, T value,
        Args&&... args) noexcept(UTL_TRAIT_is_nothrow_invocable(F, T, Args...)) ->
#if UTL_CXX14
        decltype(auto)
#else
        __UTL
        invoke_result_t<F, T, Args...>
#endif
    {
        return __UTL invoke( __UTL forward<F>(callable), value, __UTL forward<Args>(args)...);
    }

    template <typename F, typename... Args UTL_CONSTRAINT_CXX11(
        !UTL_TRAIT_is_invocable(F, T, Args...) && !UTL_TRAIT_is_void(result_type<F, Args...>))>
    UTL_CONSTRAINT_CXX20(!invocable<F, T, Args...> && !__UTL is_void_v<result_type<F, Args...>>)
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, NORETURN ) static constexpr result_type<F, Args...> default_(
        F&& callable, T, Args&&... args) noexcept {
        // If the callable can returns a result, but there's no default case,
        // we cannot reach it
        UTL_BUILTIN_unreachable();
    }

    template <typename F, typename... Args UTL_CONSTRAINT_CXX11(
        !UTL_TRAIT_is_invocable(F, T, Args...) && UTL_TRAIT_is_void(result_type<F, Args...>))>
    UTL_CONSTRAINT_CXX20(!invocable<F, T, Args...>)
    __UTL_HIDE_FROM_ABI static constexpr void default_(F&& callable, T, Args&&...) noexcept {
        // If the callable returns nothing, the default case can be ignored
    }

    template <size_t I, typename F, typename... Args UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_invocable(F, ith_type<I>, Args...))>
    UTL_CONSTRAINT_CXX20(__UTL invocable<F, ith_type<I>, Args...>)
    __UTL_HIDE_FROM_ABI static constexpr auto case_(F&& callable, T, Args&&... args) noexcept(
        __UTL is_nothrow_invocable_v<F, ith_type<I>>) ->
#if UTL_CXX14
        decltype(auto)
#else
        __UTL invoke_result_t<F, ith_type<I>,
        Args...>
#endif
    {
        return __UTL invoke(
            __UTL forward<F>(callable), ith_type<I>{}, __UTL forward<Args>(args)...);
    }

    template <size_t I, typename F, typename... Args UTL_CONSTRAINT_CXX11(I >= size)>
#if UTL_CXX20
    requires requires {
        requires (I >= size);
        default_(__UTL declval<F>(), __UTL declval<T>(), __UTL declval<Args>()...);
    }
#endif
    __UTL_HIDE_FROM_ABI static constexpr auto case_(F&& callable, T value, Args&&... args) noexcept(
        noexcept(default_(__UTL declval<F>(), __UTL declval<T>(), __UTL declval<Args>()...)))
        ->
#if UTL_CXX14
        decltype(auto)
#else
        decltype(default_(__UTL declval<F>(), __UTL declval<T>(), __UTL declval<Args>()...))
#endif
    {
        return default_( __UTL forward<F>(callable), value, __UTL forward<Args>(args)...);
    }

    template <size_t O, typename F, typename... Args>
#if UTL_CXX20
    requires requires {
        requires (O >= size);
        default_(__UTL declval<F>(), __UTL declval<T>(), __UTL declval<Args>()...);
    }
#endif
    __UTL_HIDE_FROM_ABI static constexpr auto next_(F&& callable, T value, Args&&... args) noexcept(
        noexcept(default_(__UTL declval<F>(), __UTL declval<T>(), __UTL declval<Args>()...)))
        ->
#if UTL_CXX14
        decltype(auto)
#else
        decltype(default_(__UTL declval<F>(), __UTL declval<T>(), __UTL declval<Args>()...))
#endif
    {
        return default_( __UTL forward<F>(callable), value, __UTL forward<Args>(args)...);
    }

    template <size_t O, typename F, typename... Args UTL_CONSTRAINT_CXX11((O < size))>
    UTL_CONSTRAINT_CXX20(O < size)
    __UTL_HIDE_FROM_ABI static constexpr auto next_(F&& callable, T value, Args&&... args) noexcept(
        noexcept(impl<O>(__UTL declval<F>(), __UTL declval<T>(), __UTL declval<Args>()...)))
        ->
#if UTL_CXX14
        decltype(auto)
#else
        decltype(impl<O>( __UTL declval<F>(), __UTL declval<T>(), __UTL declval<Args>()...))
#endif
    {
        return impl<O>( __UTL forward<F>(callable), value, __UTL forward<Args>(args)...);
    }

    template <size_t O, typename F, typename... Args>
    __UTL_HIDE_FROM_ABI static constexpr is_nothrow_dispatchable_v =
        []<size_t... Is>(__UTL index_sequence<Is...>) {
            return (noexcept(next_<O + 16>(
                        __UTL declval<F>(), __UTL declval<T>(), __UTL declval<Args>()...)) &&
                ...&& noexcept(case_<O + 16>(
                    __UTL declval<F>(), __UTL declval<T>(), __UTL declval<Args>()...)));
        }(__UTL make_index_sequence<16>{});

    template <size_t O, typename F, typename... Args>
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, FLATTEN) static constexpr decltype(auto) impl(F&& callable, T value,
        Args&&... args) noexcept(is_nothrow_dispatchable_v<O, F, T, Args...>) {
#define __UTL_JT_CASE(X)   \
    case get_value(O + X): \
        return case_<O + X>(__UTL forward<F>(callable), value, __UTL forward<Args>(args)...)
#define __UTL_JT_DEFAULT(X) \
    default:                \
        return next_<O + X>(__UTL forward<F>(callable), value, __UTL forward<Args>(args)...)

        switch (value) {
            __UTL_JT_CASE(0);
            __UTL_JT_CASE(1);
            __UTL_JT_CASE(2);
            __UTL_JT_CASE(3);
            __UTL_JT_CASE(4);
            __UTL_JT_CASE(5);
            __UTL_JT_CASE(6);
            __UTL_JT_CASE(7);
            __UTL_JT_CASE(8);
            __UTL_JT_CASE(9);
            __UTL_JT_CASE(10);
            __UTL_JT_CASE(11);
            __UTL_JT_CASE(12);
            __UTL_JT_CASE(13);
            __UTL_JT_CASE(14);
            __UTL_JT_CASE(15);
            __UTL_JT_DEFAULT(16);
        }
#undef __UTL_JT_CASE
#undef __UTL_JT_DEFAULT
        UTL_BUILTIN_unreachable();
    }

public:
    template <T N0, T... Others>
    __UTL_HIDE_FROM_ABI static constexpr jump_table<T, Ns..., N0, Others...> add_case() noexcept {
        return {};
    }

    // if return type is not void, must have a default_case
    // if return type void, default_case is optional
    template <typename F, UTL_CONCEPT_CXX20(convertible_to<T>) U, typename... Args //
    UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_convertible(U, T))>
#if UTL_CXX20
    requires requires { typename result_type<F, Args...>; }
#endif
    __UTL_HIDE_FROM_ABI constexpr decltype(auto)
    operator()(F&& callable, U&& value, Args&&... args) const noexcept(
        noexcept(impl<0>(__UTL declval<F>(),
        __UTL declval<U>(), __UTL declval<Args>()...))) {
        return impl<0>(
            __UTL forward<F>(callable), static_cast<T>(value), __UTL forward<Args>(args)...);
    }
};

UTL_NAMESPACE_END
