// Copyright 2023-2025 Bryan Wong

#pragma once

#include "utl/utl_config.h"

#include "utl/iterator/utl_iterator_tags.h"
#include "utl/memory/utl_addressof.h"
#include "utl/type_traits/utl_declval.h"
#include "utl/utility/utl_move.h"

UTL_NAMESPACE_BEGIN
template <typename T>
class __UTL_PUBLIC_TEMPLATE back_insert_iterator {
public:
    using iterator_category = output_iterator_tag;
    using value_type = void;
    using difference_type = decltype((char*)0 - (char*)0);
    using pointer = void;
    using reference = void;
    using container_type = T;

    __UTL_HIDE_FROM_ABI explicit inline constexpr back_insert_iterator(
        T& container UTL_LIFETIMEBOUND) noexcept
        : container{__UTL addressof(container)} {}

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 back_insert_iterator&
    operator=(typename T::value_type const& value) noexcept(
        noexcept(__UTL declval<T>().push_back(value))) {
        container->push_back(value);
        return *this;
    }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 back_insert_iterator&
    operator=(typename T::value_type&& value) noexcept(
        noexcept(__UTL declval<T>().push_back(__UTL move(value)))) {
        container->push_back(__UTL move(value));
        return *this;
    }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 back_insert_iterator& operator*() { return *this; }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 back_insert_iterator& operator++() { return *this; }

    __UTL_HIDE_FROM_ABI inline UTL_CONSTEXPR_CXX14 back_insert_iterator operator++(int) { return *this; }

protected:
    T* container;
};

#if UTL_CXX17
template <typename T>
UTL_ATTRIBUTE(maybe_unused) back_insert_iterator(T&) -> back_insert_iterator<T>;
#endif

template <typename T>
__UTL_HIDE_FROM_ABI inline constexpr back_insert_iterator<T> back_inserter(
    T& t UTL_LIFETIMEBOUND) {
    return back_insert_iterator<T>(t);
}

UTL_NAMESPACE_END
