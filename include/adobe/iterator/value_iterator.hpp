/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ITERATOR_VALUE_ITERATOR_HPP
#define ADOBE_ITERATOR_VALUE_ITERATOR_HPP

#include <adobe/config.hpp>
#include <utility>

#include <cassert>
#include <functional>
#include <iterator>

#include <adobe/functional.hpp>
#include <adobe/type_traits.hpp>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

//! \addtogroup adobe_iterator
//! @{

template <typename I,               // I models Incrementable
          typename F = identity<I>> // F models UnaryFunction
class value_iterator {
public:
    using value_type = adobe::invoke_result_t<F, I>;
    using pointer = value_type*;
    using reference = value_type&;
    using difference_type = ptrdiff_t;
    using iterator_category = std::forward_iterator_tag;

private:
    I i{};
    F f{};

public:
    value_iterator() = default;

    value_iterator(I x, F y) : i(std::move(x)), f(std::move(y)) {}

    auto operator++() -> value_iterator& {
        ++i;
        return *this;
    }

    auto operator++(int) -> value_iterator {
        value_iterator tmp = *this;

        ++*this;

        return tmp;
    }

    auto operator*() const -> value_type { return f(i); }

    auto operator*() -> value_type { return f(i); }

    friend auto operator==(const value_iterator& a, const value_iterator& b) -> bool {
        // assert(a.f == b.f);

        return a.i == b.i;
    }

    friend auto operator!=(const value_iterator& a, const value_iterator& b) -> bool {
        return !(a == b);
    }
};

//! @}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif
// ADOBE_ITERATOR_DISTANCE_HPP
