/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_PERMUTATION_HPP
#define ADOBE_ALGORITHM_PERMUTATION_HPP

#include <adobe/config.hpp>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>

#include <algorithm>
#include <functional>

/**************************************************************************************************/

#include <adobe/implementation/algorithm_ranges.hpp>

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup permutation permutation
\ingroup sorting

\see
    - [STL documentation for next_permutation](https://www.boost.org/sgi/stl/next_permutation.html)
    - [STL documentation for prev_permutation](https://www.boost.org/sgi/stl/prev_permutation.html)
*/
/**************************************************************************************************/
/*!
    \ingroup permutation

    \brief permutation implementation
*/
template <class BidirectionalRange>
[[deprecated(
    "Use std::ranges::next_permutation; adapt its result to the old return type if needed.")]]
inline bool next_permutation(BidirectionalRange& range) {
    return adobe::implementation::algorithm_ranges::next_permutation(boost::begin(range),
                                                                     boost::end(range));
}

/*!
    \ingroup permutation

    \brief permutation implementation
*/
template <class BidirectionalIterator, class Compare>
[[deprecated(
    "Use std::ranges::next_permutation; adapt its result to the old return type if needed.")]]
inline bool next_permutation(BidirectionalIterator first,
                             BidirectionalIterator last,
                             Compare comp) {
    return adobe::implementation::algorithm_ranges::next_permutation(
        first, last, std::bind(comp, std::placeholders::_1, std::placeholders::_2));
}

/*!
    \ingroup permutation

    \brief permutation implementation
*/
template <class BidirectionalRange, class Compare>
[[deprecated(
    "Use std::ranges::next_permutation; adapt its result to the old return type if needed.")]]
inline bool next_permutation(BidirectionalRange& range, Compare comp) {
    return adobe::implementation::algorithm_ranges::next_permutation(boost::begin(range),
                                                                     boost::end(range), comp);
}

/*!
    \ingroup permutation

    \brief permutation implementation
*/
template <class BidirectionalRange>
[[deprecated(
    "Use std::ranges::prev_permutation; adapt its result to the old return type if needed.")]]
inline bool prev_permutation(BidirectionalRange& range) {
    return adobe::implementation::algorithm_ranges::prev_permutation(boost::begin(range),
                                                                     boost::end(range));
}

/*!
    \ingroup permutation

    \brief permutation implementation
*/
template <class BidirectionalIterator, class Compare>
[[deprecated(
    "Use std::ranges::prev_permutation; adapt its result to the old return type if needed.")]]
inline bool prev_permutation(BidirectionalIterator first,
                             BidirectionalIterator last,
                             Compare comp) {
    return adobe::implementation::algorithm_ranges::prev_permutation(
        first, last, std::bind(comp, std::placeholders::_1, std::placeholders::_2));
}

/*!
    \ingroup permutation

    \brief permutation implementation
*/
template <class BidirectionalRange, class Compare>
[[deprecated(
    "Use std::ranges::prev_permutation; adapt its result to the old return type if needed.")]]
inline bool prev_permutation(BidirectionalRange& range, Compare comp) {
    return adobe::implementation::algorithm_ranges::prev_permutation(boost::begin(range),
                                                                     boost::end(range), comp);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
