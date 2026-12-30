/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_ROTATE_HPP
#define ADOBE_ALGORITHM_ROTATE_HPP

#include <adobe/config.hpp>
#include <stlab/algorithm/rotate.hpp>

#include <adobe/algorithm/reverse.hpp>

#include <algorithm>
#include <iterator>
#include <utility>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/
/*!
    \defgroup rotate rotate
    \ingroup mutating_algorithm

    A better algorithm than std::rotate because:
        - It returns both m and m' in the order in which they show up in the sequence,
          allowing you to derive whether or not m is before or after m'.
*/
/**************************************************************************************************/
/*!
    \ingroup rotate

    This is the bidirectional optimization for rotate.
*/
template <typename I> // I models Bidirectional Iterator
[[deprecated("Use stlab::rotate")]]
auto rotate(I f, I m, I l, std::bidirectional_iterator_tag) -> std::pair<I, I> {
    return stlab::rotate(std::move(f), std::move(m), std::move(l));
}

/*!
    \ingroup rotate

    \param f first item in the sequence
    \param m the midpoint around which the range will be rotated
    \param l one past the last item in the sequence

    \returns
        m and m' as a pair in the order in which they appear in the range.
*/
template <typename I> // I models Forward Iterator
[[deprecated("Use stlab::rotate")]]
auto rotate(I f, I m, I l) -> std::pair<I, I> {
    return stlab::rotate(std::move(f), std::move(m), std::move(l));
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
