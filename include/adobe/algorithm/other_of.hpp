/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_OTHER_OF_HPP
#define ADOBE_ALGORITHM_OTHER_OF_HPP

#include <adobe/config.hpp>
#include <stlab/algorithm/other_of.hpp>

#include <algorithm>
#include <functional>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup other_of other_of
\ingroup non_mutating_algorithm

Given a pair and an EqualityComparable item, this will return the item that is not equal to the
item passed. In the case when neither item is equal to the item passed the results are
undefined.
*/
/**************************************************************************************************/
/*!
    \ingroup other_of

    \brief other_of implementation
*/
template <typename T, // T models EqualityComparable
          typename P, // P models pair<T, T>
          typename BinaryPredicate>
[[deprecated("Use stlab::other_of")]]
inline auto other_of(const P& pair, const T& x, BinaryPredicate pred) -> const T& {
    return stlab::other_of(pair, x, pred);
}

/*!
    \ingroup other_of

    \brief other_of implementation
*/
template <typename T, // T models EqualityComparable
          typename P>
// P models pair<T, T>
[[deprecated("Use stlab::other_of")]]
inline auto other_of(const P& pair, const T& x) -> const T& {
    return stlab::other_of(pair, x, std::equal_to<T>());
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
