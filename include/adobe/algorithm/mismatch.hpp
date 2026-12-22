/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_MISMATCH_HPP
#define ADOBE_ALGORITHM_MISMATCH_HPP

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
\defgroup mismatch mismatch
\ingroup non_mutating_algorithm

\see
    - [STL documentation for mismatch](https://www.boost.org/sgi/stl/mismatch.html)
*/
/**************************************************************************************************/
/*!
    \ingroup mismatch

    \brief mismatch implementation
*/
template <class InputRange1, class InputIterator2>
[[deprecated("Use std::ranges::mismatch; adapt its result to the old return type if needed.")]]
inline std::pair<typename boost::range_iterator<InputRange1>::type, InputIterator2> mismatch(
    InputRange1& range1, InputIterator2 first2) {
    return adobe::implementation::algorithm_ranges::mismatch(boost::begin(range1),
                                                             boost::end(range1), first2);
}

/*!
    \ingroup mismatch

    \brief mismatch implementation
*/
template <class InputRange1, class InputIterator2>
[[deprecated("Use std::ranges::mismatch; adapt its result to the old return type if needed.")]]
inline std::pair<typename boost::range_const_iterator<InputRange1>::type, InputIterator2> mismatch(
    const InputRange1& range1, InputIterator2 first2) {
    return adobe::implementation::algorithm_ranges::mismatch(boost::begin(range1),
                                                             boost::end(range1), first2);
}

/*!
    \ingroup mismatch

    \brief mismatch implementation
*/
template <class InputIterator1, class InputIterator2, class BinaryPredicate>
[[deprecated("Use std::ranges::mismatch; adapt its result to the old return type if needed.")]]
inline std::pair<InputIterator1, InputIterator2> mismatch(InputIterator1 first1,
                                                          InputIterator1 last1,
                                                          InputIterator2 first2,
                                                          BinaryPredicate pred) {
    return adobe::implementation::algorithm_ranges::mismatch(
        first1, last1, first2, std::bind(pred, std::placeholders::_1, std::placeholders::_2));
}

/*!
    \ingroup mismatch

    \brief mismatch implementation
*/
template <class InputRange1, class InputIterator2, class BinaryPredicate>
[[deprecated("Use std::ranges::mismatch; adapt its result to the old return type if needed.")]]
inline std::pair<typename boost::range_iterator<InputRange1>::type, InputIterator2> mismatch(
    InputRange1& range1, InputIterator2 first2, BinaryPredicate pred) {
    return adobe::implementation::algorithm_ranges::mismatch(boost::begin(range1),
                                                             boost::end(range1), first2, pred);
}

/*!
    \ingroup mismatch

    \brief mismatch implementation
*/
template <class InputRange1, class InputIterator2, class BinaryPredicate>
[[deprecated("Use std::ranges::mismatch; adapt its result to the old return type if needed.")]]
inline std::pair<typename boost::range_const_iterator<InputRange1>::type, InputIterator2> mismatch(
    const InputRange1& range1, InputIterator2 first2, BinaryPredicate pred) {
    return adobe::implementation::algorithm_ranges::mismatch(boost::begin(range1),
                                                             boost::end(range1), first2, pred);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
