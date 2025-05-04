// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/format/utl_format_fwd.h"

#include "utl/concepts/utl_convertible_to.h"
#include "utl/concepts/utl_same_as.h"
#include "utl/concepts/utl_signed_integral.h"
#include "utl/concepts/utl_unsigned_integral.h"
#include "utl/string/utl_basic_string_view.h"
#include "utl/type_traits/utl_enable_if.h"
#include "utl/type_traits/utl_is_convertible.h"
#include "utl/type_traits/utl_is_same.h"
#include "utl/type_traits/utl_is_signed.h"
#include "utl/utility/utl_jump_table.h"
#include "utl/utility/utl_monostate.h"

#include <limits.h>

UTL_NAMESPACE_BEGIN

namespace details {
namespace format {

enum class type_tag_t : unsigned char {
    none,
    boolean,
    char_type,
    sint,
    uint,
    ll,
    ull,
    sp_float,
    dp_float,
    ldp_float,
    cstr,
    string_view,
    ptr,
    custom,
    s128, // extension
    u128, // extension
    COUNT
};

template <typename, type_tag_t>
struct get_arg_value_t;
template <typename T, type_tag_t V>
using arg_type_t = typename get_arg_value_t<T, V>::type;

template <typename Context>
struct arg_union {
    using char_type = typename Context::char_type;
    struct handle_type {
        template <typename T>
        __UTL_HIDE_FROM_ABI explicit inline handle_type(T& arg) noexcept
            : ptr_{__UTL addressof(arg)}
            , format_{&format_impl<T>} {}

        __UTL_HIDE_FROM_ABI static inline constexpr void format(
            basic_format_parse_context<Context>& parse_ctx, Context& ctx) {
            format_(parse_ctx, ctx, ptr_);
        }

    private:
        template <typename T>
        __UTL_HIDE_FROM_ABI static inline UTL_CONSTEXPR_VOIDP void format_impl(
            basic_format_parse_context<Context>& parse_ctx, Context& ctx, void const* ptr) {
            using D = remove_const_t<T>;
            using Q = conditional_t<formattable_with<D const, Context>, D const, D>;
            static_assert(formattable_with<Q, Context>, "Mandated by [format.arg]/10");

            typename Context::template formatter_type<D> formatter;
            parse_ctx.advance_to(formatter.parse(parse_ctx));
            ctx.advance_to(formatter.format(*const_cast<Q*>(static_cast<D const*>(ptr)), ctx));
        }

        void const* ptr_;
        void (*format_)(basic_format_parse_context<Context>&, Context&, void const*);
    };

    __UTL_HIDE_FROM_ABI inline constexpr arg_union() noexcept : none{} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(bool val) noexcept : bool_val{val} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(char_type val) noexcept : char_val{val} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(int val) noexcept : int_val{val} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(unsigned val) noexcept : uint_val{val} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(long long val) noexcept : ll_val{val} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(unsigned long long val) noexcept
        : ull_val{val} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(float val) noexcept : float_val{val} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(double val) noexcept : double_val{val} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(long double val) noexcept : ldouble_val{val} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(char_type const* val) noexcept : cstr_val{val} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(basic_string_view<char_type> val) noexcept
        : str_val{val} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(void const* val) noexcept : ptr_val{val} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(handle_type&& value) noexcept
        : custom_val{ __UTL move(value)} {}
#if UTL_SUPPORTS_INT128
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(__int128_t val) noexcept : s128_val{val} {}
    __UTL_HIDE_FROM_ABI inline constexpr arg_union(__uint128_t val) noexcept : u128_val{val} {}
#endif

    union {
        monostate none;
        bool bool_val;
        char_type char_val;
        int int_val;
        unsigned uint_val;
        long long ll_val;
        unsigned long long ull_val;
        float float_val;
        double double_val;
        long double ldouble_val;
        char_type const* cstr_val;
        basic_string_view<char_type> str_val;
        void const* ptr_val;
        handle_type custom_val;
#if UTL_SUPPORTS_INT128
        __int128_t s128_val;
        __uint128_t u128_val;
#endif
    };
};

template <typename Context>
struct get_arg_value_t<Context, type_tag_t::none> {
    using type = monostate;

    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context>) UTL_CONST_CALL noexcept {
        return monostate{};
    }
};
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::boolean> {
    using type = bool;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.bool_val;
    }
};
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::char_type> {
    using type = typename Context::char_type;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.char_val;
    }
};
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::sint> {
    using type = int;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.int_val;
    }
};
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::ll> {
    using type = long long;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.ll_val;
    }
};
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::uint> {
    using type = unsigned int;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.uint_val;
    }
};
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::ull> {
    using type = unsigned long long;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.ull_val;
    }
};
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::sp_float> {
    using type = float;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.float_val;
    }
};
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::dp_float> {
    using type = double;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.double_val;
    }
};
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::ldp_float> {
    using type = long double;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.ldouble_val;
    }
};
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::cstr> {
    using type = typename Context::char_type const*;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.cstr_val;
    }
};
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::string_view> {
    using type = basic_string_view<typename Context::char_type>;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.str_val;
    }
};
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::ptr> {
    using type = void const*;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.ptr_val;
    }
};
#if UTL_SUPPORTS_INT128
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::s128> {
    using type = __int128_t;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.s128_val;
    }
};
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::u128> {
    using type = __uint128_t;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.u128_val;
    }
};
#endif
template <typename Context>
struct get_arg_value_t<Context, type_tag_t::custom> {
    using type = typename arg_union<Context>::handle_type;
    __UTL_HIDE_FROM_ABI explicit inline constexpr get_arg_value_t() noexcept = default;
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE, NODISCARD) UTL_STATIC_CXX23 inline constexpr type operator()(
        arg_union<Context> val) UTL_CONST_CALL noexcept {
        return val.custom_val;
    }
};

#if !UTL_CXX14
template <typename Context, type_tag_t V>
__UTL_HIDE_FROM_ABI constexpr auto get_arg_value(arg_union<Context> val) noexcept {
    return get_arg_value_t<Context, V>{}(val);
}
#else
template <typename Context, type_tag_t V>
__UTL_HIDE_FROM_ABI UTL_INLINE_CXX17 constexpr get_arg_value_t get_arg_value{};
#endif

__UTL_HIDE_FROM_ABI UTL_INLINE_CXX17 constexpr make_index_sequence<(size_t)arg_type::COUNT> type_sequence{};

template <size_t... Is>
__UTL_HIDE_FROM_ABI UTL_CONSTEVAL jump_table<static_cast<arg_type>(Is)...> make_visit_table(
    index_sequence<Is...>) noexcept {
    return {};
}

__UTL_HIDE_FROM_ABI UTL_INLINE_CXX17 constexpr auto visit = make_visit_table(type_sequence);
using visit_table_t UTL_NODEBUG = decltype(make_visit_table(type_sequence));

template <typename Context, typename T>
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept = delete;

template <typename Context,
    UTL_CONCEPT_CXX20(same_as<bool>) T UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_same(T, bool))>
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    return type_tag_t::boolean;
}

template <typename Context, UTL_CONCEPT_CXX20(same_as<typename Context::char_type>) T
        UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_same(T, typename Context::char_type))>
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    return type_tag_t::char_type;
}

template <typename Context, typename T UTL_CONSTRAINT_CXX11(
    UTL_TRAIT_is_same(wchar_t, typename Context::char_type) && UTL_TRAIT_is_same(char, T))>
UTL_CONSTRAINT_CXX20(same_as<wchar_t, typename Context::char_type> && same_as<char, T>)
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    return type_tag_t::char_type;
}

template <typename Context,
    UTL_CONCEPT_CXX20(signed_integral) T UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_signed(T))>
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    UTL_IF_CONSTEXPR(sizeof(T) <= sizeof(int)) {
        return type_tag_t::sint;
    } else UTL_IF_CONSTEXPR(sizeof(T) <= sizeof(long long)) {
        return type_tag_t::ll;
    }
#if UTL_SUPPORTS_INT128
    else UTL_IF_CONSTEXPR(sizeof(T) <= sizeof(__int128_t)) {
        return type_tag_t::s128;
    }
#endif
    else {
#if UTL_CXX17
        static_assert(__UTL always_false<T>(), "Invalid type");
#else
        UTL_BUILTIN_unreachable();
#endif
    }
}

template <typename Context,
    UTL_CONCEPT_CXX20(unsigned_integral) T UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_unsigned(T))>
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    UTL_IF_CONSTEXPR(sizeof(T) <= sizeof(unsigned)) {
        return type_tag_t::uint;
    } else UTL_IF_CONSTEXPR(sizeof(T) <= sizeof(unsigned long long)) {
        return type_tag_t::ull;
    }
#if UTL_SUPPORTS_INT128
    else UTL_IF_CONSTEXPR(sizeof(T) <= sizeof(__uint128_t)) {
        return type_tag_t::u128;
    }
#endif
    else {
#if UTL_CXX17
        static_assert(__UTL always_false<T>(), "Invalid type");
#else
        UTL_BUILTIN_unreachable();
#endif
    }
}

template <typename Context,
    UTL_CONCEPT_CXX20(same_as<float>) T UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_same(T, float))>
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    return type_tag_t::sp_float;
}

template <typename Context,
    UTL_CONCEPT_CXX20(same_as<double>) T UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_same(T, double))>
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    return type_tag_t::dp_float;
}

template <typename Context, UTL_CONCEPT_CXX20(same_as<long double>) T UTL_CONSTRAINT_CXX11(
    UTL_TRAIT_is_same(T, long double))>
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    return type_tag_t::ldp_float;
}

template <typename Context, typename T UTL_CONSTRAINT_CXX11(
    UTL_TRAIT_is_same(T, typename Context::char_type*) ||
    UTL_TRAIT_is_same(T, typename Context::char_type const*))>
UTL_CONSTRAINT_CXX20(same_as<T, typename Context::char_type*> && same_as<T, typename Context::char_type const*>)
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    return type_tag_t::cstr;
}

template <typename Context, typename T UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_array(T) &&
    (UTL_TRAIT_is_same(T, typename Context::char_type const[UTL_TRAIT_extent(T)]) ||
        UTL_TRAIT_is_same(T, typename Context::char_type[UTL_TRAIT_extent(T)])))>
UTL_CONSTRAINT_CXX20(is_array_v<T> && (same_as<T, typename Context::char_type const[extent_v<T>]> || //
    same_as<T, typename Context::char_type[extent_v<T>]>))
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    return type_tag_t::cstr;
}

template <typename Context, typename T UTL_CONSTRAINT_CXX11(
    UTL_TRAIT_is_same(typename T::value_type, typename Context::char_type) &&
        UTL_TRAIT_is_same(T, basic_string_view<typename T::value_type, typename T::traits_type>))>
UTL_CONSTRAINT_CXX20(same_as<typename T::value_type, typename Context::char_type>&&
        same_as<T, basic_string_view<typename T::value_type, typename T::traits_type>>)
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    return type_tag_t::str;
}

template <typename Context, typename T UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_class(T) &&
    UTL_TRAIT_is_convertible(T, basic_string_view<typename Context::char_type>))>
UTL_CONSTRAINT_CXX20(is_class_v<T> && convertible_to<T, basic_string_view<typename Context::char_type>>)
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    return type_tag_t::str;
}

template <typename Context, typename T UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_same(T, void*) ||
    UTL_TRAIT_is_same(T, void const*) || UTL_TRAIT_is_same(T, decltype(nullptr)))>
UTL_CONSTRAINT_CXX20(same_as<T, void*> || same_as<T, void const*> || same_as<T, decltype(nullptr)>)
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    return type_tag_t::ptr;
}

template <typename Context, typename T UTL_CONSTRAINT_CXX11(
    UTL_TRAIT_is_formattable_with(T, Context))>
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    return type_tag_t::custom;
}

template <typename Context, typename T UTL_CONSTRAINT_CXX11(
    !UTL_TRAIT_is_formattable_with(T, Context))>
UTL_CONSTRAINT_CXX20(!formattable_with<T, Context>)
__UTL_HIDE_FROM_ABI inline UTL_CONSTEVAL type_tag_t to_type_tag() noexcept {
    return type_tag_t::none;
}

} // namespace format
} // namespace details

template <typename Context>
class basic_format_arg {
    using arg_type = details::format::type_tag_t;
    template <typename T>
    using arg_type_constant =
        __UTL integral_constant<arg_type, details::format::to_type_tag<Context, T>()>;

    template <typename T, arg_type V UTL_CONSTRAINT_CXX11(V != arg_type::custom)>
    UTL_CONSTRAINT_CXX20(V != arg_type::custom)
    __UTL_HIDE_FROM_ABI inline constexpr basic_format_arg(
        __UTL integral_constant<arg_type, V>, T& val) noexcept
        : data_{static_cast<arg_type_t<Context, V>>(val)}
        , type_{V} {}

    template <typename T, arg_type V UTL_CONSTRAINT_CXX11(V == arg_type::custom)>
    __UTL_HIDE_FROM_ABI inline constexpr basic_format_arg(
        __UTL integral_constant<arg_type, V>, T& val) noexcept
        : data_{details::format::arg_union<Context>::handle_type{val}}
        , type_{V} {}

public:
    class handle;

    __UTL_HIDE_FROM_ABI inline constexpr basic_format_arg() noexcept = default;

    __UTL_HIDE_FROM_ABI inline constexpr basic_format_arg(
        details::format::arg_union<Context> data, arg_type type) noexcept
        : data_{data}
        , type_{type} {}

    template <typename T>
    __UTL_HIDE_FROM_ABI inline constexpr basic_format_arg(T& val) noexcept
        : basic_format_arg{arg_type_constant<T>{}, val} {}

    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE) explicit inline constexpr operator bool() const noexcept {
        return type_ != arg_type::none;
    }

#if UTL_CXX23
    __UTL_HIDE_FROM_ABI inline constexpr decltype(auto) visit(
        this basic_format_arg arg, auto&& visitor) {
        return details::format::visit(
            [&](auto idx) {
                return __UTL invoke(__UTL forward<Visitor>(visitor),
                    details::format::get_arg_value<Context, decltype(idx)::value>(arg.data_));
            },
            arg.type_);
    }

    template <typename R, typename Visitor>
    __UTL_HIDE_FROM_ABI R visit(this basic_format_arg arg, Visitor&& visitor) {
        return details::format::visit(
            [&](auto idx) {
                return __UTL invoke_r<R>(__UTL forward<Visitor>(visitor),
                    details::format::get_arg_value<Context, decltype(idx)::value>(arg.data_));
            },
            arg.type_);
    }
#else // if UTL_CXX23

private:
    template <typename R>
    struct visit_impl_r_t {
        template <typename Visitor, arg_type V>
        UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE) inline constexpr R operator()(
            __UTL integral_constant<arg_type, V>, Visitor&& visitor, basic_format_arg arg) const
            noexcept(UTL_TRAIT_is_nothrow_invocable(Visitor, arg_type_t<Context, V>)) {
            return __UTL invoke_r<R>( __UTL forward<Visitor>(visitor),
                details::format::get_arg_value<Context, V>(arg.data_));
        }
    };

    struct visit_impl_t {
        template <typename Visitor, arg_type V>
        UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE) inline constexpr
#  if UTL_CXX14
            decltype(auto)
#  else
        __UTL invoke_result_t<Visitor, arg_type_t<Context, V>>
#  endif
            operator()(
                __UTL integral_constant<arg_type, V>, Visitor&& visitor,
                basic_format_arg arg) const
            noexcept(UTL_TRAIT_is_nothrow_invocable(Visitor, arg_type_t<Context, V>)) {
            return __UTL invoke( __UTL forward<Visitor>(visitor),
                details::format::get_arg_value<Context, V>(arg.data_));
        }
    };

public:
    template <typename Visitor>
    __UTL_HIDE_FROM_ABI inline constexpr auto visit(Visitor&& visitor) const
        noexcept(UTL_TRAIT_is_nothrow_invocable(
            details::format::visit_table_t, visit_impl_t, arg_type, Visitor, basic_format_arg)) ->
#  if UTL_CXX14
        decltype(auto)
#  else
        details::format::visit_table_t::template result_type<visit_impl_t, Visitor,
            basic_format_arg>
#  endif
    {
        return details::format::visit(
            visit_impl_t{}, arg.type_, __UTL forward<Visitor>(visitor), *this);
    }

    template <typename R, typename Visitor>
    __UTL_HIDE_FROM_ABI inline constexpr R visit(Visitor&& visitor) const
        noexcept(UTL_TRAIT_is_nothrow_invocable(details::format::visit_table_t, visit_impl_r_t<R>,
            arg_type, Visitor, basic_format_arg)) {
        return details::format::visit(
            visit_impl_r_t<R>{}, arg.type_, __UTL forward<Visitor>(visitor), *this);
    }

#endif // if UTL_CXX23
private:
    using char_type = typename Context::char_type;

    details::format::arg_union<Context> data_;
    details::format::type_tag_t type_;
};

template <typename Context>
class basic_format_arg<Context>::handle {
    using handle_type = typename details::format::arg_union<Context>::handle_type;

public:
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void format(
        basic_format_parse_context<char_type>& parse_ctx, Context& ctx) const
        noexcept(noexcept(__UTL decval<handle_type&>().format(parse_ctx, ctx, nullptr))) {
        handle_.format(parse_ctx, ctx, handle_.ptr);
    }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 basic_format_arg(handle_type& handle) noexcept
        : handle_{handle} {}

private:
    handle_type& handle_;
};

template <typename Visitor, typename Context>
__UTL_HIDE_FROM_ABI inline constexpr
#if UTL_CXX14
    decltype(auto)
#else
    decltype(__UTL declval<details::format::arg_union<Context>>().visit(__UTL declval<Visitor>()))
#endif
    visit_format_arg(Visitor&& visitor, basic_format_arg<Context> arg) noexcept(noexcept(
        __UTL declval<details::format::arg_union<Context>>().visit( __UTL declval<Visitor>()))) {

    return arg.visit(__UTL forward<Visitor>(visitor));
}

template <typename R, typename Visitor, typename Context>
__UTL_HIDE_FROM_ABI inline constexpr R
visit_format_arg(Visitor&& visitor, basic_format_arg<Context> arg) noexcept(
    noexcept(__UTL declval<details::format::arg_union<Context>>().template visit<R>(
        __UTL declval<Visitor>()))) {

    return arg.template visit<R>(__UTL forward<Visitor>(visitor));
}

UTL_NAMESPACE_END
