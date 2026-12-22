/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_EQUAL_RANGE_HPP
#define ADOBE_ALGORITHM_EQUAL_RANGE_HPP

#include <adobe/config.hpp>

#include <algorithm>
#include <cassert>
#include <functional>
#include <iterator>
#include <type_traits>
#include <utility>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>

#include <adobe/algorithm/lower_bound.hpp>
#include <adobe/algorithm/upper_bound.hpp>
#include <adobe/functional.hpp>

/**************************************************************************************************/

/*!
\defgroup equal_range equal_range
\ingroup sorting

\see
    - [STL documentation for equal_range](https://www.boost.org/sgi/stl/equal_range.html)
*/

/**************************************************************************************************/

#include <adobe/implementation/algorithm_ranges.hpp>

namespace adobe {
namespace implementation {

/**************************************************************************************************/

template <typename I, // I models ForwardIterator
          typename N, // N models IntegralType
          typename T, // T == result_type(P)
          typename C, // C models StrictWeakOrdering(T, T)
          typename P>
// P models UnaryFunction(value_type(I)) -> T
std::pair<I, I> equal_range_n(I f, N n, const T& x, C c, P p) {
    return adobe::implementation::algorithm_ranges::equal_range_n(f, n, x, c, p);
}

/**************************************************************************************************/

template <typename I> // I models ForwardRange
struct lazy_range {
    typedef std::pair<typename boost::range_iterator<I>::type,
                      typename boost::range_iterator<I>::type>
        type;
};

/**************************************************************************************************/

template <typename I> // I models ForwardRange
struct lazy_range_const {
    typedef std::pair<typename boost::range_const_iterator<I>::type,
                      typename boost::range_const_iterator<I>::type>
        type;
};

/**************************************************************************************************/

} // namespace implementation

/**************************************************************************************************/

/*!
    \ingroup equal_range
*/

template <typename I, // I models ForwardIterator
          typename N, // N models IntegralType
          typename T>
// P models UnaryFunction(value_type(I)) -> T
[[deprecated("Use std::ranges::equal_range with std::views::counted.")]]
// T == result_type(P)
inline std::pair<I, I> equal_range_n(I f, N n, const T& x) {
    return implementation::equal_range_n(f, n, x, less(), identity<T>());
}

/**************************************************************************************************/

/*!
    \ingroup equal_range
*/

template <typename I, // I models ForwardIterator
          typename N, // N models IntegralType
          typename T, // T == result_type(P)
          typename C>
[[deprecated("Use std::ranges::equal_range with std::views::counted.")]]
// C models StrictWeakOrdering(T, T)
inline std::pair<I, I> equal_range_n(I f, N n, const T& x, C c) {
    return implementation::equal_range_n(
        f, n, x, std::bind(c, std::placeholders::_1, std::placeholders::_2), identity<T>());
}

/**************************************************************************************************/

/*!
    \ingroup equal_range
*/

template <typename I, // I models ForwardIterator
          typename N, // N models IntegralType
          typename T, // T == result_type(P)
          typename C, // C models StrictWeakOrdering(T, T)
          typename P>
[[deprecated("Use std::ranges::equal_range with std::views::counted.")]]
// P models UnaryFunction(value_type(I)) -> T
inline std::pair<I, I> equal_range_n(I f, N n, const T& x, C c, P p) {
    return implementation::equal_range_n(f, n, x,
                                         std::bind(c, std::placeholders::_1, std::placeholders::_2),
                                         std::bind(p, std::placeholders::_1));
}

/**************************************************************************************************/

/*!
    \ingroup equal_range
*/

template <typename I, // I models ForwardIterator
          typename T>
[[deprecated("Use std::ranges::equal_range; adapt its result to the old return type if needed.")]]
// T == value_type(I)
inline std::pair<I, I> equal_range(I f, I l, const T& x) {
    return adobe::implementation::algorithm_ranges::equal_range(f, l, x);
}

/**************************************************************************************************/

/*!
    \ingroup equal_range
*/

template <typename I, // I models ForwardIterator
          typename T, // T == result_type(P)
          typename C>
[[deprecated("Use std::ranges::equal_range; adapt its result to the old return type if needed.")]]
// C models StrictWeakOrdering(T, T)
inline std::pair<I, I> equal_range(I f, I l, const T& x, C c) {
    return adobe::implementation::algorithm_ranges::equal_range(f, l, x, c);
}

/**************************************************************************************************/

/*!
    \ingroup equal_range
*/

template <typename I, // I models ForwardIterator
          typename T, // T == result_type(P)
          typename C, // C models StrictWeakOrdering(T, T)
          typename P>
[[deprecated("Use std::ranges::equal_range; adapt its result to the old return type if needed.")]]
// P models UnaryFunction(value_type(I)) -> T
inline std::pair<I, I> equal_range(I f, I l, const T& x, C c, P p) {
    return adobe::implementation::algorithm_ranges::equal_range(f, l, x, c, p);
}

/**************************************************************************************************/

/*!
    \ingroup equal_range
*/

template <typename I, // I models ForwardRange
          typename T, // T == result_type(P)
          typename C, // C models StrictWeakOrdering(T, T)
          typename P>
[[deprecated("Use std::ranges::equal_range; adapt its result to the old return type if needed.")]]
inline typename boost::lazy_disable_if<std::is_same<I, T>,
                                       implementation::lazy_range<I>>::type equal_range(I& r,
                                                                                        const T& x,
                                                                                        C c,
                                                                                        P p) {
    return adobe::implementation::algorithm_ranges::equal_range(boost::begin(r), boost::end(r), x,
                                                                c, p);
}

/**************************************************************************************************/

/*!
    \ingroup equal_range
*/

template <typename I, // I models ForwardRange
          typename T, // T == result_type(P)
          typename C, // C models StrictWeakOrdering(T, T)
          typename P>
// P models UnaryFunction(value_type(I)) -> T
[[deprecated("Use std::ranges::equal_range; adapt its result to the old return type if needed.")]]
inline typename boost::lazy_disable_if<std::is_same<I, T>, implementation::lazy_range_const<I>>::
    type equal_range(const I& r, const T& x, C c, P p) {
    return adobe::implementation::algorithm_ranges::equal_range(boost::begin(r), boost::end(r), x,
                                                                c, p);
}

/**************************************************************************************************/

/*!
    \ingroup equal_range
*/

template <typename I, // I models ForwardRange
          typename T>
// T == result_type(P)
[[deprecated("Use std::ranges::equal_range; adapt its result to the old return type if needed.")]]
inline std::pair<typename boost::range_iterator<I>::type,
                 typename boost::range_iterator<I>::type> equal_range(I& r, const T& x) {
    return adobe::implementation::algorithm_ranges::equal_range(boost::begin(r), boost::end(r), x);
}

/**************************************************************************************************/

/*!
    \ingroup equal_range
*/

template <typename I, // I models ForwardRange
          typename T>
// T == result_type(P)
[[deprecated("Use std::ranges::equal_range; adapt its result to the old return type if needed.")]]
inline std::pair<typename boost::range_const_iterator<I>::type,
                 typename boost::range_const_iterator<I>::type> equal_range(const I& r,
                                                                            const T& x) {
    return adobe::implementation::algorithm_ranges::equal_range(boost::begin(r), boost::end(r), x);
}

/**************************************************************************************************/

/*!
    \ingroup equal_range
*/

template <typename I, // I models ForwardRange
          typename T, // T == result_type(P)
          typename C>
// C models StrictWeakOrdering(T, T)
[[deprecated("Use std::ranges::equal_range; adapt its result to the old return type if needed.")]]
inline typename boost::lazy_disable_if<std::is_same<I, T>,
                                       implementation::lazy_range<I>>::type equal_range(I& r,
                                                                                        const T& x,
                                                                                        C c) {
    return adobe::implementation::algorithm_ranges::equal_range(boost::begin(r), boost::end(r), x,
                                                                c);
}

/**************************************************************************************************/

/*!
    \ingroup equal_range
*/

template <typename I, // I models ForwardRange
          typename T, // T == result_type(P)
          typename C>
// C models StrictWeakOrdering(T, T)
[[deprecated("Use std::ranges::equal_range; adapt its result to the old return type if needed.")]]
inline typename boost::lazy_disable_if<std::is_same<I, T>, implementation::lazy_range_const<I>>::
    type equal_range(const I& r, const T& x, C c) {
    return adobe::implementation::algorithm_ranges::equal_range(boost::begin(r), boost::end(r), x,
                                                                c);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
