// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/format/utl_format_fwd.h"

#include "utl/format/utl_format_arg.h"
#include "utl/format/utl_format_error.h"
#include "utl/iterator/utl_output_iterator.h"
#include "utl/utility/utl_move.h"

UTL_NAMESPACE_BEGIN

namespace details {
namespace format {
template <typename Context>
class context_factory {
    using iterator_type = typename Context::iterator;
    using arguments_type = basic_format_args<Context>;

public:
    UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE) static inline constexpr Context create(iterator_type it,
        arguments_type args) noexcept(UTL_TRAIT_is_nothrow_move_constructible(iterator_type)) {
        return Context{__UTL move(it), args};
    }
};

template <typename Char>
class context_base {
protected:
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX20 ~context_base() noexcept = default;
};
} // namespace format
} // namespace details

template <typename It, typename Char>
class basic_format_context : details::format::context_base<Char> {
    friend details::format::context_factory<basic_format_context>;

public:
    using iterator = It;
    using char_type = Char;
    template <typename T>
    using formatter_type = formatter<T, char_type>;

    basic_format_context(basic_format_context const&) = delete;
    basic_format_context& operator=(basic_format_context const&) = delete;

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 iterator out() noexcept(
        UTL_TRAIT_is_nothrow_move_constructible(It)) {
        return __UTL move(iterator_);
    }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 basic_format_arg<Context> arg(size_t idx) noexcept {
        return args_.get(idx);
    }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void advance_to(iterator it) noexcept(
        UTL_TRAIT_is_nothrow_move_assignable(It)) {
        iterator_ = __UTL move(it);
    }

private:
    __UTL_HIDE_FROM_ABI explicit inline constexpr basic_format_context(It it,
        basic_format_args<basic_format_context>
            args) noexcept(UTL_TRAIT_is_nothrow_move_constructible(It))
        : iterator_{__UTL move(it)}
        , args_{args} {}

    iterator iterator_;
    basic_format_args<basic_format_context> args_;
};

template <typename Char>
class
    __UTL_PUBLIC_TEMPLATE basic_format_context<typename details::format::retarget_buffer<Char>::iterator, Char> :
    details::format::context_base<Char> {

    using base_type = details::format::context_base<Char>;

    template <typename Context>
    struct throw_if_not_supported {
        using handle = typename details::format::arg_union<Context>::handle_type;
        __UTL_HIDE_FROM_ABI inline bool operator()(handle&) const {
            details::format::throw_error("Re-targeting handle not supported");
        }

        template <typename T>
        __UTL_HIDE_FROM_ABI inline constexpr bool operator()(T&) const noexcept {
            return true;
        }
    };

    template <typename Context>
    __UTL_HIDE_FROM_ABI static constexpr basic_format_arg<basic_format_context> arg(
        base_type* ptr, size_t idx) {
        auto const output = ((Context*)ptr)->arg(idx);
        if (!output.visit(throw_if_not_supported{})) {
            UTL_BUILTIN_unreachable();
        }

        return output;
    }

public:
    using iterator = typename details::format::retarget_buffer<Char>::iterator;
    using char_type = Char;
    template <typename T>
    using formatter_type = formatter<T, char_type>;

    template <typename Context UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_base_of(base_type, Context))>
    UTL_CONSTRAINT_CXX20(__UTL is_base_of_v<base_type, Context>)
    __UTL_HIDE_FROM_ABI explicit inline constexpr basic_format_context(
        iterator it, Context& context UTL_LIFETIMEBOUND) noexcept
        : iterator_{__UTL move(it)}
        , context_{(base_type*)__UTL addressof(context)}
        , arg_{&arg<Context>} {}

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 iterator out() noexcept(
        UTL_TRAIT_is_nothrow_move_constructible(It)) {
        return __UTL move(iterator_);
    }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 basic_format_arg<Context> arg(size_t idx) {
        return arg_(context_, idx);
    }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void advance_to(iterator it) noexcept(
        UTL_TRAIT_is_nothrow_move_assignable(It)) {
        iterator_ = __UTL move(it);
    }

private:
    iterator iterator_;
    details::format::context_base<Char>* context_;
    basic_format_arg<basic_format_context> (*arg_)(details::format::context_base<Char>*, size_t);
};
UTL_NAMESPACE_END
