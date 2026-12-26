/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_FIND_HPP
#define ADOBE_ALGORITHM_FIND_HPP

#include <adobe/config.hpp>

#include <algorithm>
#include <functional>
#include <iterator>
#include <utility>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>

/**************************************************************************************************/

#include <adobe/implementation/algorithm_ranges.hpp>
#include <stlab/algorithm/find.hpp>

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup find find
\ingroup non_mutating_algorithm

\see
    - [STL documentation for find](https://www.boost.org/sgi/stl/find.html)
    - [STL documentation for find_if](https://www.boost.org/sgi/stl/find_if.html)
    - [STL documentation for find_end](https://www.boost.org/sgi/stl/find_end.html)
    - [STL documentation for find_first_of](https://www.boost.org/sgi/stl/find_first_of.html)
        - find_first_of is a quadratic algorithm. Use find_if with is_member instead.
    - [STL documentation for adjacent_find](https://www.boost.org/sgi/stl/adjacent_find.html)
*/

/**************************************************************************************************/

/*!
\defgroup find_not find_not
\ingroup find

\c find_not is similar to \c find, except \c find_not will return the first iterator
\c i in the range <code>[first, last)</code> for which \c *i is not equal to \c value. Returns \c
last if no such iterator exists.

\requirements
    - Same as for find_if

\complexity
    - Same as for find_if
*/

/**************************************************************************************************/

/**************************************************************************************************/
/*!
\defgroup find_if_not find_if_not
\ingroup find

\c find_if_not is similar to \c find_if, except \c find_if_not will return the first
iterator \c i in the range <code>[first, last)</code> for which \c pred(*i) is \c false.
Returns \c last if no such iterator exists.

\requirements
    - Same as for find_if

\complexity
    - Same as for find_if
*/
/**************************************************************************************************/
/*!
    \ingroup find_if_not

    \brief find_if_not implementation
*/
template <class InputIterator, class Predicate>
[[deprecated("Use std::ranges::find_if_not; adapt its result to the old return type if needed.")]]
inline InputIterator find_if_not(InputIterator first, InputIterator last, Predicate pred) {
    return adobe::implementation::algorithm_ranges::find_if_not(
        first, last, std::bind(pred, std::placeholders::_1));
}

/*!
    \ingroup find_if_not

    \brief find_if_not implementation
*/
template <class InputRange, class Predicate>
[[deprecated("Use std::ranges::find_if_not; adapt its result to the old return type if needed.")]]
inline typename boost::range_iterator<InputRange>::type find_if_not(InputRange& range,
                                                                    Predicate pred) {
    return adobe::implementation::algorithm_ranges::find_if_not(boost::begin(range),
                                                                boost::end(range), pred);
}

/*!
    \ingroup find_if_not

    \brief find_if_not implementation
*/
template <class InputRange, class Predicate>
[[deprecated("Use std::ranges::find_if_not; adapt its result to the old return type if needed.")]]
inline typename boost::range_const_iterator<InputRange>::type find_if_not(const InputRange& range,
                                                                          Predicate pred) {
    return adobe::implementation::algorithm_ranges::find_if_not(boost::begin(range),
                                                                boost::end(range), pred);
}

/**************************************************************************************************/

/*!
    \ingroup find_not
*/
template <class InputIterator, class T>
[[deprecated("Use stlab::find_not from stlab-algorithm.")]]
inline InputIterator find_not(InputIterator first, InputIterator last, const T& value) {
    return stlab::find_not(first, last, value);
}

/*!
    \ingroup find_not

    \brief find_not implementation
*/
template <class InputRange, class T>
[[deprecated("Use stlab::find_not from stlab-algorithm.")]]
inline
    typename boost::range_iterator<InputRange>::type find_not(InputRange& range, const T& value) {
    return stlab::find_not(boost::begin(range), boost::end(range), value);
}

/*!
    \ingroup find_not

    \brief find_not implementation
*/
template <class InputRange, class T>
[[deprecated("Use stlab::find_not from stlab-algorithm.")]]
inline typename boost::range_const_iterator<InputRange>::type find_not(const InputRange& range,
                                                                       const T& value) {
    return stlab::find_not(boost::begin(range), boost::end(range), value);
}

/*!
    \ingroup find
    \brief find implementation
*/
template <class InputRange, class T>
[[deprecated("Use std::ranges::find; adapt its result to the old return type if needed.")]]
inline typename boost::range_iterator<InputRange>::type find(InputRange& range, const T& value) {
    return adobe::implementation::algorithm_ranges::find(boost::begin(range), boost::end(range),
                                                         value);
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class InputRange, class T>
[[deprecated("Use std::ranges::find; adapt its result to the old return type if needed.")]]
inline typename boost::range_const_iterator<InputRange>::type find(const InputRange& range,
                                                                   const T& value) {
    return adobe::implementation::algorithm_ranges::find(boost::begin(range), boost::end(range),
                                                         value);
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class InputIterator, class Predicate>
[[deprecated("Use std::ranges::find_if; adapt its result to the old return type if needed.")]]
inline InputIterator find_if(InputIterator first, InputIterator last, Predicate pred) {
    return adobe::implementation::algorithm_ranges::find_if(first, last,
                                                            std::bind(pred, std::placeholders::_1));
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class InputRange, class Predicate>
[[deprecated("Use std::ranges::find_if; adapt its result to the old return type if needed.")]]
inline typename boost::range_iterator<InputRange>::type find_if(InputRange& range, Predicate pred) {
    return adobe::implementation::algorithm_ranges::find_if(boost::begin(range), boost::end(range),
                                                            pred);
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class InputRange, class Predicate>
[[deprecated("Use std::ranges::find_if; adapt its result to the old return type if needed.")]]
inline typename boost::range_const_iterator<InputRange>::type find_if(const InputRange& range,
                                                                      Predicate pred) {
    return adobe::implementation::algorithm_ranges::find_if(boost::begin(range), boost::end(range),
                                                            pred);
}

/*!
    \ingroup find
*/

template <typename I, // I models ForwardIterator
          typename T>
[[deprecated("Use stlab::find_range from stlab-algorithm.")]]
// T is value_type(I)
std::pair<I, I> find_range(I f, I l, const T& x) {
    return stlab::find_range(f, l, x);
}

/*!
    \ingroup find
*/

template <typename I, // I models ForwardIterator
          typename P>
[[deprecated("Use stlab::find_range_if from stlab-algorithm.")]]
// P models UnaryPredicate(value_type(I))
std::pair<I, I> find_range_if(I f, I l, P p) {
    return stlab::find_range_if(f, l, p);
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class ForwardRange1, class ForwardRange2>
[[deprecated("Use std::ranges::find_end; adapt its result to the old return type if needed.")]]
inline typename boost::range_iterator<ForwardRange1>::type find_end(ForwardRange1& range1,
                                                                    const ForwardRange2& range2) {
    return adobe::implementation::algorithm_ranges::find_end(
        boost::begin(range1), boost::end(range1), boost::begin(range2), boost::end(range2));
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class ForwardRange1, class ForwardRange2>
[[deprecated("Use std::ranges::find_end; adapt its result to the old return type if needed.")]]
inline typename boost::range_const_iterator<ForwardRange1>::type find_end(
    const ForwardRange1& range1, const ForwardRange2& range2) {
    return adobe::implementation::algorithm_ranges::find_end(
        boost::begin(range1), boost::end(range1), boost::begin(range2), boost::end(range2));
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class ForwardIterator1, class ForwardIterator2, class BinaryPredicate>
[[deprecated("Use std::ranges::find_end; adapt its result to the old return type if needed.")]]
inline ForwardIterator1 find_end(ForwardIterator1 first1,
                                 ForwardIterator1 last1,
                                 ForwardIterator2 first2,
                                 ForwardIterator2 last2,
                                 BinaryPredicate comp) {
    return adobe::implementation::algorithm_ranges::find_end(
        first1, last1, first2, last2,
        std::bind(comp, std::placeholders::_1, std::placeholders::_2));
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class ForwardRange1, class ForwardRange2, class BinaryPredicate>
[[deprecated("Use std::ranges::find_end; adapt its result to the old return type if needed.")]]
inline typename boost::range_iterator<ForwardRange1>::type find_end(ForwardRange1& range1,
                                                                    const ForwardRange2& range2,
                                                                    BinaryPredicate comp) {
    return adobe::implementation::algorithm_ranges::find_end(
        boost::begin(range1), boost::end(range1), boost::begin(range2), boost::end(range2), comp);
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class ForwardRange1, class ForwardRange2, class BinaryPredicate>
[[deprecated("Use std::ranges::find_end; adapt its result to the old return type if needed.")]]
inline
    typename boost::range_const_iterator<ForwardRange1>::type find_end(const ForwardRange1& range1,
                                                                       const ForwardRange2& range2,
                                                                       BinaryPredicate comp) {
    return adobe::implementation::algorithm_ranges::find_end(
        boost::begin(range1), boost::end(range1), boost::begin(range2), boost::end(range2), comp);
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class ForwardRange>
[[deprecated("Use std::ranges::adjacent_find; adapt its result to the old return type if needed.")]]
inline typename boost::range_iterator<ForwardRange>::type adjacent_find(ForwardRange& range) {
    return adobe::implementation::algorithm_ranges::adjacent_find(boost::begin(range),
                                                                  boost::end(range));
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class ForwardRange>
[[deprecated("Use std::ranges::adjacent_find; adapt its result to the old return type if needed.")]]
inline typename boost::range_const_iterator<ForwardRange>::type adjacent_find(
    const ForwardRange& range) {
    return adobe::implementation::algorithm_ranges::adjacent_find(boost::begin(range),
                                                                  boost::end(range));
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class ForwardIterator, class BinaryPredicate>
[[deprecated("Use std::ranges::adjacent_find; adapt its result to the old return type if needed.")]]
inline ForwardIterator adjacent_find(ForwardIterator first,
                                     ForwardIterator last,
                                     BinaryPredicate pred) {
    return adobe::implementation::algorithm_ranges::adjacent_find(
        first, last, std::bind(pred, std::placeholders::_1, std::placeholders::_2));
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class ForwardRange, class BinaryPredicate>
[[deprecated("Use std::ranges::adjacent_find; adapt its result to the old return type if needed.")]]
inline typename boost::range_iterator<ForwardRange>::type adjacent_find(ForwardRange& range,
                                                                        BinaryPredicate pred) {
    return adobe::implementation::algorithm_ranges::adjacent_find(boost::begin(range),
                                                                  boost::end(range), pred);
}

/*!
    \ingroup find

    \brief find implementation
*/
template <class ForwardRange, class BinaryPredicate>
[[deprecated("Use std::ranges::adjacent_find; adapt its result to the old return type if needed.")]]
inline typename boost::range_const_iterator<ForwardRange>::type adjacent_find(
    const ForwardRange& range, BinaryPredicate pred) {
    return adobe::implementation::algorithm_ranges::adjacent_find(boost::begin(range),
                                                                  boost::end(range), pred);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
