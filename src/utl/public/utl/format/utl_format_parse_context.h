// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/format/utl_format_fwd.h"

#include "utl/concepts/utl_same_as.h"
#include "utl/format/utl_format_arg.h"
#include "utl/format/utl_format_error.h"
#include "utl/format/utl_formattable_with.h"
#include "utl/iterator/utl_output_iterator.h"
#include "utl/memory/utl_to_address.h"
#include "utl/span/utl_span.h"
#include "utl/string/utl_basic_string_view.h"
#include "utl/string/utl_literal_sequence.h"
#include "utl/type_traits/utl_constants.h"
#include "utl/type_traits/utl_enable_if.h"
#include "utl/type_traits/utl_is_default_constructible.h"
#include "utl/type_traits/utl_is_same.h"
#include "utl/utility/utl_array_size.h"
#include "utl/utility/utl_is_constant_evaluated.h"
#include "utl/utility/utl_move.h"
#include "utl/utility/utl_signs.h"

UTL_NAMESPACE_BEGIN

namespace details {
namespace format {
/**
 * Argument should not be passed.
 *
 * Always returns true, but will exit constant evaluation by triggering integer overflow
 */
UTL_ATTRIBUTE(_HIDE_FROM_ABI, ALWAYS_INLINE)
constexpr bool exit_constant_evaluation(int value = 1 << 31) noexcept {
    // triggers undefined behaviour
    value -= 1;
    return value != 0 || __UTL always_true<decltype(value)>();
}

#if !UTL_CXX17
template <typename Char, typename Out UTL_CONSTRAINT_CXX11( UTL_TRAIT_is_output_iterator(Out, Char) &&
        !UTL_TRAIT_is_same(Out, sink_iterator<Char>))>
inline UTL_CONSTEXPR_CXX14 Out write(Out out, basic_string_view<Char> str) {
    for (auto val : str) {
        *out++ = val;
    }
    return out;
}

template <typename Char, typename Out UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_same(Out, sink_iterator<Char>))>
inline UTL_CONSTEXPR_CXX14 Out write(Out out, basic_string_view<Char> str) {
    if (!str.empty()) {
        out = str;
    }

    return out;
}
#else
template <typename Char, UTL_CONCEPT_CXX20(__UTL output_iterator<Char>) Out UTL_CONSTRAINT_CXX11(
    UTL_TRAIT_is_output_iterator(Out, Char) && !UTL_TRAIT_is_same(Out, sink_iterator<Char>))>
UTL_CONSTRAINT_CXX20(!__UTL same_as<sink_iterator<Char>, Out>)
inline UTL_CONSTEXPR_CXX14 Out write(Out out, basic_string_view<Char> str) {
    if constexpr (__UTL is_same_v<Out, sink_iterator<Char>>) {
        if (!str.empty()) {
            out = str;
        }
    } else {
        for (auto val : str) {
            *out++ = val;
        }
    }

    return out;
}

#endif

template <typename Char>
struct native_type_tag_converter {

    template <UTL_CONCEPT_CXX20(__UTL same_as<int>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(int, T))>
    __UTL_HIDE_FROM_ABI UTL_STATIC_CXX23 inline UTL_CONSTEVAL type_tag_t operator()(
        int) UTL_CONST_CALL noexcept {
        return type_tag_t::sint;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<unsigned int>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(unsigned int, T))>
    __UTL_HIDE_FROM_ABI UTL_STATIC_CXX23 inline UTL_CONSTEVAL type_tag_t operator()(
        int) UTL_CONST_CALL noexcept {
        return type_tag_t::uint;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<long long>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(long long, T))>
    __UTL_HIDE_FROM_ABI UTL_STATIC_CXX23 inline UTL_CONSTEVAL type_tag_t operator()(
        int) UTL_CONST_CALL noexcept {
        return type_tag_t::sll;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<unsigned long long>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(unsigned long long, T))>
    __UTL_HIDE_FROM_ABI UTL_STATIC_CXX23 inline UTL_CONSTEVAL type_tag_t operator()(
        int) UTL_CONST_CALL noexcept {
        return type_tag_t::ull;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<float>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(float, T))>
    __UTL_HIDE_FROM_ABI UTL_STATIC_CXX23 inline UTL_CONSTEVAL type_tag_t operator()(
        int) UTL_CONST_CALL noexcept {
        return type_tag_t::sp_float;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<double>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(double, T))>
    __UTL_HIDE_FROM_ABI UTL_STATIC_CXX23 inline UTL_CONSTEVAL type_tag_t operator()(
        int) UTL_CONST_CALL noexcept {
        return type_tag_t::dp_float;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<long double>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(long double, T))>
    __UTL_HIDE_FROM_ABI UTL_STATIC_CXX23 inline UTL_CONSTEVAL type_tag_t operator()(
        int) UTL_CONST_CALL noexcept {
        return type_tag_t::ldp_float;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<Char const*>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(Char const*, T))>
    __UTL_HIDE_FROM_ABI UTL_STATIC_CXX23 inline UTL_CONSTEVAL type_tag_t operator()(
        int) UTL_CONST_CALL noexcept {
        return type_tag_t::cstr;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<basic_string_view<Char>>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(basic_string_view<Char>, T))>
    __UTL_HIDE_FROM_ABI UTL_STATIC_CXX23 inline UTL_CONSTEVAL type_tag_t operator()(
        int) UTL_CONST_CALL noexcept {
        return type_tag_t::str;
    }

    template <UTL_CONCEPT_CXX20(__UTL same_as<void const*>) T UTL_CONSTRAINT_CXX11(
        UTL_TRAIT_is_same(void const*, T))>
    __UTL_HIDE_FROM_ABI UTL_STATIC_CXX23 inline UTL_CONSTEVAL type_tag_t operator()(
        int) UTL_CONST_CALL noexcept {
        return type_tag_t::ptr;
    }

    template <typename T>
    __UTL_HIDE_FROM_ABI UTL_STATIC_CXX23 inline UTL_CONSTEVAL type_tag_t operator()(
        ...) UTL_CONST_CALL noexcept {
        return type_tag_t::custom;
    }

#if UTL_SUPPORTS_INT128
    template <UTL_CONCEPT_CXX20(
        __UTL same_as<__int128_t>) T UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_same(__int128_t, T))>
    __UTL_HIDE_FROM_ABI UTL_STATIC_CXX23 inline UTL_CONSTEVAL type_tag_t operator()(
        int) UTL_CONST_CALL noexcept {
        return type_tag_t::s128;
    }

    template <UTL_CONCEPT_CXX20(
        __UTL same_as<__uint128_t>) T UTL_CONSTRAINT_CXX11(UTL_TRAIT_is_same(__uint128_t, T))>
    __UTL_HIDE_FROM_ABI UTL_STATIC_CXX23 inline UTL_CONSTEVAL type_tag_t operator()(
        int) UTL_CONST_CALL noexcept {
        return type_tag_t::u128;
    }

#endif
};

template <typename Char>
class scanner_base;

} // namespace format
} // namespace details

template <typename Char>
class basic_format_parse_context {
    using type_tag_t = details::format::type_tag_t;

    __UTL_HIDE_FROM_ABI static constexpr native_type_tag_converter<Char> to_type_tag_v{};

    template <typename T>
    __UTL_HIDE_FROM_ABI static constexpr type_tag_t to_type_tag() noexcept {
        return to_type_tag_v(0);
    }

public:
    using char_type = Char;
    using const_iterator = typename __UTL basic_string_view<Char>::const_iterator;
    using iterator = const_iterator;

    __UTL_HIDE_FROM_ABI explicit inline constexpr basic_format_parse_context(
        basic_string_view<Char> fmt) noexcept
        : begin_{fmt.begin()}
        , end_{fmt.end()}
        , index_{unknown}
        , next_idx_{0}
        , size_{0} {}
    basic_format_parse_context(basic_format_parse_context const&) = delete;
    basic_format_parse_context& operator=(basic_format_parse_context const&) = delete;

    __UTL_HIDE_FROM_ABI inline constexpr iterator begin() const noexcept { return begin_; }
    __UTL_HIDE_FROM_ABI inline constexpr iterator end() const noexcept { return end_; }
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void advance_to(const_iterator it) noexcept {
        begin_ = it;
    }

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
        static_assert((to_type_tag<T0>() != details::format::type_tag_t::custom) &&
            (... && (to_type_tag<Ts>() != details::format::type_tag_t::custom)));
#  if UTL_SUPPORTS_is_constant_evaluated
        if (__UTL is_constant_evaluated() &&
            (!check_dynamic_spec_impl<T0>(idx) && ... && !check_dynamic_spec_impl<Ts>(idx))) {
            details::format::throw_error("Invalid type");
        }
#  else  // UTL_SUPPORTS_is_constant_evaluated
        if ((!check_dynamic_spec_impl<T0>(idx) && ... && !check_dynamic_spec_impl<Ts>(idx)) &&
            !exit_constant_evaluation()) {
            UTL_BUILTIN_unreachable();
        }
#  endif // UTL_SUPPORTS_is_constant_evaluated
    }
#else // if UTL_CXX17
    template <typename T0>
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void check_dynamic_spec(size_t idx) {
        static_assert(to_type_tag<T0>() != details::format::type_tag_t::custom);
#  if UTL_SUPPORTS_is_constant_evaluated
        if (__UTL is_constant_evaluated() && !check_dynamic_spec_impl<T0>(idx)) {
            details::format::throw_error("Invalid type");
        }
#  else  // UTL_SUPPORTS_is_constant_evaluated
        if (!check_dynamic_spec_impl<T0>(idx) && !exit_constant_evaluation()) {
            UTL_BUILTIN_unreachable();
        }
#  endif // UTL_SUPPORTS_is_constant_evaluated
    }

    template <typename T0, typename... Ts>
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void check_dynamic_spec(size_t idx) {
        static_assert(to_type_tag<T0>() != details::format::type_tag_t::custom);
#  if UTL_SUPPORTS_is_constant_evaluated
        if (__UTL is_constant_evaluated() && !check_dynamic_spec_impl<T0>(idx)) {
            details::format::throw_error("Invalid type");
        }
#  else  // UTL_SUPPORTS_is_constant_evaluated
        if (!check_dynamic_spec_impl<T0>(idx) && !exit_constant_evaluation()) {
            UTL_BUILTIN_unreachable();
        }
#  endif // UTL_SUPPORTS_is_constant_evaluated
        else {
            check_dynamic_spec<Ts...>(idx);
        }
    }
#endif   // if UTL_CXX17

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void check_dynamic_spec_integral(size_t idx) {
        check_dynamic_spec<int, unsigned int, long long int, unsigned long long int>();
    }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void check_dynamic_spec_string(size_t idx) {
        check_dynamic_spec<char_type const*, __UTL basic_string_view<char_type>>();
    }

private:
    friend details::format::scanner_base<char_type>;

    __UTL_HIDE_FROM_ABI explicit inline constexpr basic_format_parse_context(
        basic_string_view<Char> fmt, size_t args) noexcept
        : begin_{fmt.begin()}
        , end_{fmt.end()}
        , index_{unknown}
        , next_idx_{0}
        , size_{args} {}

    template <typename T0>
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 bool check_dynamic_spec_impl(size_t idx) {
        if (size_ == 0) {
            return false;
        }

        using impl_type = typename details::format::scanner_base<char_type>::context;
        static_assert(
            UTL_TRAIT_is_base_of(basic_format_parse_context, impl_type), "Invalid implementation");
        return (impl_type*)(this)->verify_type(to_type_tag<T0>(), idx);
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

namespace details {
namespace format {
enum class scanner_type_t : unsigned char {
    formatting,
    checking,
    COUNT
};

template <typename Char, scanner_type_t V>
class scanner;

template <typename Char>
class scanner_base {
    using str_type = __UTL basic_string_view<Char>;
    using iterator = typename basic_format_parse_context<Char>::iterator;

    __UTL_HIDE_FROM_ABI static constexpr Char left_brace = (Char)'{';
    __UTL_HIDE_FROM_ABI static constexpr Char right_brace = (Char)'}';
    __UTL_HIDE_FROM_ABI static constexpr Char colon = (Char)':';
    using empty_brace_sequence = __UTL literal_sequence<Char, left_brace, right_brace>;
    using decimal_digit_sequence = __UTL literal_sequence<Char, (Char)'0', (Char)'1', (Char)'2',
        (Char)'3', (Char)'4', (Char)'5', (Char)'6', (Char)'7', (Char)'8', (Char)'9'>;

    __UTL_HIDE_FROM_ABI static constexpr str_type empty_brace{
        empty_brace_sequence::value, empty_brace_sequence::size};
    __UTL_HIDE_FROM_ABI static constexpr str_type decimal_digits{
        decimal_digit_sequence::value, decimal_digit_sequence::size};
    __UTL_HIDE_FROM_ABI static constexpr unsigned short exponents[] = {10000, 1000, 100, 10, 1};

public:
    class context : public basic_format_parse_context<Char> {
        using base_type = basic_format_parse_context<Char>;

    public:
        using base_type::base_type;

        template <size_t N>
        __UTL_HIDE_FROM_ABI inline constexpr context(
            __UTL span<type_tag_t const, N> types, Args&&... args) noexcept
            : types_{types} {}

        __UTL_HIDE_FROM_ABI
        inline constexpr bool verify_type(type_tag_t type, size_t idx) const noexcept {
            return types_ < types_.size() && types_[idx] == type;
        }

    private:
        __UTL span<type_tag_t const> types_;
    };

protected:
    // Making the destructor private may trigger warnings during static analysis
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX20 ~scanner_base() = default;

    struct integer_result {
        unsigned short value;
        iterator end;
    };

    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEXPR_CXX14 integer_result parse_integer(
        iterator first, iterator last) noexcept {
        str_typ str{first, last};
        auto const end_pos =
            __UTL numeric::min(first.find_first_not_of(decimal_digits), str.size());
        if (end_pos > UTL_ARRAY_SIZE(exponents)) {
            return integer_result{0, nullptr};
        }

        unsigned short val = 0;
        for (auto i = end_pos - 1; i < end_pos; ++i) {
            val += (str[j] - decimal_digits[0]) * exponents[i];
        }

        return {val, first + end_pos};
    }

    __UTL_HIDE_FROM_ABI static inline UTL_CONSTEXPR_CXX14 integer_result parse_arg_id(
        iterator first, iterator last) noexcept {
        if (start == last) {
            UTL_BUILTIN_unreachable();
        }
        constexpr Char zero = (Char)'0';
        unsigned const diff = *first - zero;
        if (diff == 0) {
            return {0, first + 1};
        }

        if (diff <= 9) {
            auto const next = first + 1;
            unsigned const next_diff = *next - zero;
            if (next == last || next_diff > 9) {
                return {diff, next};
            }
            return parse_integer(first, last);
        }

        return {0, iterator{}};
    }

    __UTL_HIDE_FROM_ABI explicit inline constexpr scanner_base(basic_string_view<Char> str) noexcept
        : context_{str, 0} {}

    template <size_t N>
    __UTL_HIDE_FROM_ABI explicit inline constexpr scanner_base(
        basic_string_view<Char> str, __UTL span<type_tag_t const, N> types) noexcept
        : context_{types, str, N} {}

    __UTL_HIDE_FROM_ABI
    inline constexpr iterator begin() const noexcept { return context_.begin(); }
    __UTL_HIDE_FROM_ABI
    inline constexpr iterator end() const noexcept { return context_.end(); }

    __UTL_HIDE_FROM_ABI inline constexpr str_type format_str() const noexcept {
        return str_type{begin(), end()};
    }

    context parse_context_;
};

template <typename D, typename Char>
class scanner_impl : protected scanner_base<Char> {
    using base_type = scanner_base<Char>;

public:
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void scan() {
        auto fmt_str = format_str();
        if (fmt_str.substr(0, empty_brace.size()) == empty_brace) {
            context_.advance_to(begin() + 1);
            format_arg(context_.next_arg_id());
            return;
        }

        auto left = fmt_str.find(left_brace);
        auto right = fmt_str.find(right_brace);
        while (!fmt_str.empty()) {
            auto const cmp = to_signed(left) - to_signed(right);
            if (cmp == 0) {
                on_chars(end());
                context_.advance_to(end());
                return;
            }

            if (cmp < 0) {
                if (left + 1 == fmt_str.size() ||
                    (right == fmt_str.npos && fmt_str[left + 1] != left_brace)) {
                    details::format::throw_error("Unmatched left brace in format string");
                }

                auto const is_escape = static_cast<int>(fmt_str[left + 1] == left_brace);
                auto const last = begin() + left + is_escape;
                on_chars(last);
                context_.advance_to(last + 1);
                fmt_str = format_str();
                if (is_escape) {
                    auto const offset = right != fmt_str.npos ? left + 2 : 0;
                    right -= offset;
                    left = fmt_str.find(left_brace);
                } else {
                    on_replacement();
                    fmt_str = format_str();
                    left = fmt_str.find(left_brace);
                    rigth = fmt_str.find(right_brace);
                }
            } else {
                if (++right == fmt_str.size() || fmt_str[right] != right_brace) {
                    details::format::throw_error("Unmatched right brace in format string");
                }
                auto const last = begin() + right;
                on_chars(last);
                context_.advance_to(last + 1);
                fmt_str = format_str();
                auto const offset = left != fmt_str.npos ? right + 1 : 0;
                left -= offset;
                right = fmt_str.find(right_brace);
            }
        }
    }

protected:
    using typename base_type::iterator;
    using typename base_type::str_type;

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX20 ~scanner_impl() = default;
    __UTL_HIDE_FROM_ABI explicit inline constexpr scanner_impl(basic_string_view<Char> str) noexcept
        : base_type{str} {}
    template <size_t N>
    __UTL_HIDE_FROM_ABI explicit inline constexpr scanner_impl(scanner_type_t impl,
        basic_string_view<Char> str, __UTL span<type_tag_t const, N> types) noexcept
        : base_type{types, str, N} {}

private:
    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void format_arg(size_t id) { ((D*)this)->format_arg(id); }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void on_chars(iterator it) { ((D*)this)->on_chars(it); }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void on_replacement() {
        auto next = begin();
        size_t idx = 0;
        if (*next == right_brace) {
            idx = parse_context_.next_arg_id();
        } else if (*next == colon) {
            idx = parse_context_.next_arg_id();
            parse_context_.advance_to(++next);
        } else {
            auto parsed = parse_arg_id(begin(), end());
            if (parsed.end == iterator{} || *parsed.end != right_brace && *parsed.end != colon) {
                details::format::throw_error("Invalid arg id in format string");
            }
            parse_context_.check_arg_id(idx = parsed.value);
            parse_context_.advance_to(parsed.end + (*parsed.end == colon));
        }
        format_arg(idx);
        if (begin() == end() || *begin() != right_brace) {
            details::format::throw_error("Unmatched left brace in format string");
        }
        parse_context_.advance_to(begin() + 1);
    }
};

template <typename OutIt, typename Char>
class formatting_scanner : private scanner_impl<formatting_scanner<OutIt, Char>, Char> {
    using base_type = scanner_impl<formatting_scanner<OutIt, Char>, Char>;
    using typename base_type::iterator;
    using typename base_type::str_type;
    using format_context_type = basic_format_context<OutIt, Char>;
    using parse_context_type = basic_format_parse_context<Char>;

#if !UTL_CXX17
    struct format_visitor {
        using handle = typename basic_format_arg<format_context_type>::handle;
        template <typename T>
        using formatter_type = typename format_context_type::template formatter_type<T>;

        template <typename T UTL_CONSTRAINT_CXX11(UTL_is_default_constructible(formatter_type<T>))>
        UTL_CONSTRAINT_CXX20(__UTL is_default_constructible_v<formatter_type<T>>)
        UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE) inline UTL_CONSTEXPR_CXX14 void operator()(T& arg) const {
            formatter_type<T> fmt;
            instance.parse_context_.advance_to(fmt.parse(instance.parse_context_));
            instance.format_context_.advance_to(fmt.format(arg, instance.format_context_));
        }

        template <typename T UTL_CONSTRAINT_CXX11(!UTL_is_default_constructible(formatter_type<T>))>
        UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE) inline UTL_CONSTEXPR_CXX14 void operator()(T& arg) const {
            static_assert(UTL_TRAIT_is_formattable_with(T, format_context_type));
        }

        UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE) inline UTL_CONSTEXPR_CXX14 void operator()(handle& arg) const {
            arg.format(instance.parse_context_, instance.format_context_);
        }

        template <typename T>
        UTL_ATTRIBUTES(_HIDE_FROM_ABI, ALWAYS_INLINE) inline void operator()(
            __UTL monostate& arg) const {
            details::format::throw_error("Invalid arg id in format string");
        }

        formatting_scanner& instance;
    };
#endif

public:
    using base_type::scan;

    __UTL_HIDE_FROM_ABI explicit inline constexpr formatting_scanner(
        basic_string_view<Char> str, basic_format_context<OutIt, Char>& format_context) noexcept
        : base_type{str}
        , format_context_{format_context} {}

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void format_arg(size_t id) {
#if UTL_CXX17
        format_context_.arg(id).visit([this](auto& arg) {
            using T = __UTL remove_reference_t<decltype(arg)>;
            using formatter_type = typename format_context_type::template formatter_type<T>;
            using handle = typename basic_format_arg<format_context_type>::handle;
            if constexpr (__UTL is_same_v<T, monostate>) {
                details::format::throw_error("Invalid arg id in format string");
            } else if constexpr (__UTL is_same_v<T, handle>) {
                arg.format(this->context_, (format_context_type&)format_context_);
            } else if constexpr (__UTL is_default_constructible_v<formatter_type>) {
                formatter_type<T> fmt;
                this->parse_context_.advance_to(fmt.parse(this->parse_context_));
                format_context_.advance_to(fmt.format(arg, format_context_));
            } else {
                static_assert(__UTL is_formattable_with_v<T, format_context_type>);
            }
        });
#else
        format_context_.arg(id).visit(format_visitor{*this});
#endif
    }

    __UTL_HIDE_FROM_ABI UTL_CONSTEXPR_CXX14 void on_chars(iterator it) {
        str_type str{this->begin(), it};
        format_context_.advance_to(details::format::write(format_context_.out(), str));
    }

private:
    format_context_type format_context_;
};

template <typename Char, typename... Args>
class checking_scanner : private scanner_impl<checking_scanner<Char, Args...>, Char> {
    using base_type = scanner_impl<checking_scanner<Char, Args...>, Char>;
    using typename base_type::iterator;

    template <typename... Tail>
    __UTL_HIDE_FROM_ABI UTL_CONSTEXPR_CXX14 void parse_format_spec(size_t id) noexcept {
        UTL_BUILTIN_unreachable();
    }

    template <typename Head, typename... Tail>
    __UTL_HIDE_FROM_ABI UTL_CONSTEXPR_CXX14 void parse_format_spec(size_t id) {
        if (id == 0) {
            __UTL formatter<Head, Char> fmt;
            this->parse_context_.advance_to(fmt.parse(this->parse_context_));
        } else {
            parse_format_spec<Tail...>(id - 1);
        }
    }

public:
    __UTL_HIDE_FROM_ABI explicit inline UTL_CONSTEVAL checking_scanner(
        basic_string_view<Char> str, __UTL span<type_tag_t const, sizeof...(Args)> types) noexcept
        : base_type{str, types} {}

    using base_type::scan;

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void format_arg(size_t id) {
        UTL_IF_CONSTEXPR(sizeof...(Args) != 0) {
            if (id < sizeof...(Args)) {
                parse_format_spec<Args...>(id);
                return;
            }
        }
        UTL_BUILTIN_unreachable();
    }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 void on_chars(iterator it) noexcept {}
};

} // namespace format
} // namespace details

UTL_NAMESPACE_END
