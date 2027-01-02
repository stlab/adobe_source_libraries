/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_REVERSE_HPP
#define ADOBE_ALGORITHM_REVERSE_HPP

#include <adobe/config.hpp>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>
#include <boost/range/iterator.hpp>

#include <adobe/iterator/set_next.hpp>

#include <algorithm>
#include <utility>

/**************************************************************************************************/

#include <adobe/implementation/algorithm_ranges.hpp>
#include <stlab/algorithm/node_reverse.hpp>
#include <stlab/algorithm/reverse_until.hpp>

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup reverse reverse
\ingroup mutating_algorithm

\see
    - [STL documentation for reverse](https://www.boost.org/sgi/stl/reverse.html)
    - [STL documentation for reverse_copy](https://www.boost.org/sgi/stl/reverse_copy.html)
*/
/**************************************************************************************************/

namespace unsafe {

/**************************************************************************************************/

/*!
\ingroup node_algorithm
*/
template <typename I>
// I models NodeIterator
[[deprecated("Use stlab::unsafe::reverse_append from stlab-algorithm.")]]
auto reverse_append(I first, I last, I result) -> I {
    return stlab::unsafe::reverse_append(first, last, result);
}

/*!
\ingroup node_algorithm
*/
template <typename R, // R models NodeRange
          typename I>
// I models NodeIterator
[[deprecated("Use stlab::unsafe::reverse_append from stlab-algorithm.")]]
// I models NodeIterator
inline auto reverse_append(R& range, I result) -> I {
    return stlab::unsafe::reverse_append(boost::begin(range), boost::end(range), result);
}

/*!
\ingroup node_algorithm
*/
template <typename I>
[[deprecated("Use stlab::unsafe::reverse_nodes from stlab-algorithm.")]]
inline auto reverse_nodes(I first, I last) -> I {
    return stlab::unsafe::reverse_nodes(first, last);
}

/*!
\ingroup node_algorithm
*/
template <typename R>
// R models NodeRange
[[deprecated("Use stlab::unsafe::reverse_nodes from stlab-algorithm.")]]
inline auto reverse_nodes(R& range) -> typename boost::range_iterator<R>::type {
    return stlab::unsafe::reverse_nodes(boost::begin(range), boost::end(range));
}

/**************************************************************************************************/

} // namespace unsafe

/**************************************************************************************************/
/*!
    \ingroup reverse

    \brief reverse implementation
*/
template <class BidirectionalRange>
// I models Bidirectional Iterator
[[deprecated("Use std::ranges::reverse; adapt its result to the old return type if needed.")]]
inline void reverse(BidirectionalRange& range) {
    adobe::implementation::algorithm_ranges::reverse(boost::begin(range), boost::end(range));
}

/*!
    \ingroup reverse

    \brief reverse implementation
*/
template <class BidirectionalRange, class OutputIterator>
[[deprecated("Use std::ranges::reverse_copy; adapt its result to the old return type if needed.")]]
inline void reverse_copy(BidirectionalRange& range, OutputIterator result) {
    adobe::implementation::algorithm_ranges::reverse_copy(boost::begin(range), boost::end(range),
                                                          result);
}

/*!
    \ingroup reverse

    \brief reverse implementation
*/
template <class BidirectionalRange, class OutputIterator>
[[deprecated("Use std::ranges::reverse_copy; adapt its result to the old return type if needed.")]]
inline void reverse_copy(const BidirectionalRange& range, OutputIterator result) {
    adobe::implementation::algorithm_ranges::reverse_copy(boost::begin(range), boost::end(range),
                                                          result);
}

/**************************************************************************************************/
/*!
    \ingroup reverse

    \brief reverse implementation
*/
template <typename I>
[[deprecated("Use stlab::reverse_until from stlab-algorithm.")]]
auto reverse_until(I f, I m, I l) -> std::pair<I, I> {
    return stlab::reverse_until(f, m, l);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
