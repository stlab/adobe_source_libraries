/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_EQUAL_HPP
#define ADOBE_ALGORITHM_EQUAL_HPP

#include <adobe/config.hpp>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>

#include <algorithm>
#include <functional>

/**************************************************************************************************/

#include <adobe/implementation/algorithm_ranges.hpp>
#include <utility>

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup equal equal
\ingroup non_mutating_algorithm

\see
    - [STL documentation for equal](https://www.boost.org/sgi/stl/equal.html)
*/
/**************************************************************************************************/
/*!
    \ingroup equal
*/
template <class InputIterator1, class InputIterator2, class BinaryPredicate>
[[deprecated("Use std::ranges::equal; adapt its result to the old return type if needed.")]]
inline auto equal(InputIterator1 first1,
                  InputIterator1 last1,
                  InputIterator2 first2,
                  BinaryPredicate pred) -> bool {
    return adobe::implementation::algorithm_ranges::equal(
        first1, last1, first2, std::bind(pred, std::placeholders::_1, std::placeholders::_2));
}

/*!
    \ingroup equal
*/
template <class InputRange1, class InputIterator2>
[[deprecated("Use std::ranges::equal; adapt its result to the old return type if needed.")]]
inline auto equal(const InputRange1& range1, InputIterator2 first2) -> bool {
    return adobe::implementation::algorithm_ranges::equal(boost::begin(range1), boost::end(range1),
                                                          std::move(first2));
}

/*!
    \ingroup equal
*/
template <class InputRange1, class InputIterator2, class BinaryPredicate>
[[deprecated("Use std::ranges::equal; adapt its result to the old return type if needed.")]]
inline auto equal(const InputRange1& range1, InputIterator2 first2, BinaryPredicate pred) -> bool {
    return adobe::implementation::algorithm_ranges::equal(boost::begin(range1), boost::end(range1),
                                                          first2, pred);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
