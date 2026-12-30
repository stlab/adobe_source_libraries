/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_LOWER_BOUND_HPP
#define ADOBE_ALGORITHM_LOWER_BOUND_HPP

#include <adobe/config.hpp>

#include <algorithm>
#include <functional>
#include <iterator>
#include <type_traits>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>
#include <boost/utility/enable_if.hpp>

#include <adobe/functional/operator.hpp>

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
I lower_bound_n_(I f, N n, const T& x, C c, P p) {
    return adobe::implementation::algorithm_ranges::lower_bound_n(f, n, x, c, p);
}

/**************************************************************************************************/

} // namespace implementation

/**************************************************************************************************/

/*!
\defgroup lower_bound lower_bound
\ingroup sorting

\see
    - [STL documentation for lower_bound](https://www.boost.org/sgi/stl/lower_bound.html)
*/

/**************************************************************************************************/

template <typename I, // I models ForwardIterator
          typename N, // N models IntegralType
          typename T>
// P models UnaryFunction(value_type(I)) -> T
[[deprecated("Use std::ranges::lower_bound with std::views::counted.")]]
// T == value_type(I)
inline I lower_bound_n(I f, N n, const T& x) {
    return implementation::lower_bound_n_(f, n, x, less(), identity<T>());
}

/**************************************************************************************************/

template <typename I, // I models FowardIterator
          typename N, // N models IntegralType
          typename T, // T == value_type(I)
          typename C>
[[deprecated("Use std::ranges::lower_bound with std::views::counted.")]]
// C models StrictWeakOrdering(T, T)
inline I lower_bound_n(I f, N n, const T& x, C c) {
    return implementation::lower_bound_n_(
        f, n, x, std::bind(c, std::placeholders::_1, std::placeholders::_2), identity<T>());
}

/**************************************************************************************************/

template <typename I, // I models ForwardIterator
          typename N, // N models IntegralType
          typename T, // T == result_type(P)
          typename C, // C models StrictWeakOrdering(T, T)
          typename P>
[[deprecated("Use std::ranges::lower_bound with std::views::counted.")]]
// P models UnaryFunction(value_type(I)) -> T
inline I lower_bound_n(I f, N n, const T& x, C c, P p) {
    return implementation::lower_bound_n_(
        f, n, x, std::bind(c, std::placeholders::_1, std::placeholders::_2),
        std::bind(p, std::placeholders::_1));
}

/**************************************************************************************************/

/*
    NOTE (sparent) : These functions collide with the std functions when called unqualified as
    is done by std::equal_range with VC++. We hide them from ADL by moving them into the
    fn namespace.
*/

namespace fn {}
using namespace fn;
namespace fn {

/**************************************************************************************************/

template <typename I, // I models ForwardIterator
          typename T>
[[deprecated("Use std::ranges::lower_bound; adapt its result to the old return type if needed.")]]
// T == value_type(I)
inline I lower_bound(I f, I l, const T& x) {
    return adobe::implementation::algorithm_ranges::lower_bound(f, l, x);
}

/**************************************************************************************************/

template <typename I, // I models FowardIterator
          typename T, // T == value_type(I)
          typename C>
[[deprecated("Use std::ranges::lower_bound; adapt its result to the old return type if needed.")]]
// C models StrictWeakOrdering(T, T)
inline I lower_bound(I f, I l, const T& x, C c) {
    return adobe::implementation::algorithm_ranges::lower_bound(f, l, x, c);
}

/**************************************************************************************************/

template <typename I, // I models ForwardIterator
          typename T, // T == result_type(P)
          typename C, // C models StrictWeakOrdering(T, T)
          typename P>
[[deprecated("Use std::ranges::lower_bound; adapt its result to the old return type if needed.")]]
// P models UnaryFunction(value_type(I)) -> T
inline I lower_bound(I f, I l, const T& x, C c, P p) {
    return adobe::implementation::algorithm_ranges::lower_bound(f, l, x, c, p);
}

/**************************************************************************************************/

template <typename I, // I models ForwardRange
          typename T, // T == result_type(P)
          typename C, // C models StrictWeakOrdering(T, T)
          typename P>
[[deprecated("Use std::ranges::lower_bound; adapt its result to the old return type if needed.")]]
inline
    typename boost::lazy_disable_if<std::is_same<I, T>, boost::range_iterator<I>>::type lower_bound(
        I& r, const T& x, C c, P p) {
    return adobe::implementation::algorithm_ranges::lower_bound(boost::begin(r), boost::end(r), x,
                                                                c, p);
}

/**************************************************************************************************/

template <typename I, // I models ForwardRange
          typename T, // T == result_type(P)
          typename C, // C models StrictWeakOrdering(T, T)
          typename P>
// P models UnaryFunction(value_type(I)) -> T
[[deprecated("Use std::ranges::lower_bound; adapt its result to the old return type if needed.")]]
inline typename boost::lazy_disable_if<std::is_same<I, T>,
                                       boost::range_const_iterator<I>>::type lower_bound(const I& r,
                                                                                         const T& x,
                                                                                         C c,
                                                                                         P p) {
    return adobe::implementation::algorithm_ranges::lower_bound(boost::begin(r), boost::end(r), x,
                                                                c, p);
}

/**************************************************************************************************/
/*!
    \ingroup lower_bound

    \brief lower_bound implementation
*/
template <class ForwardRange, class T>
[[deprecated("Use std::ranges::lower_bound; adapt its result to the old return type if needed.")]]
inline typename boost::range_iterator<ForwardRange>::type lower_bound(ForwardRange& range,
                                                                      const T& value) {
    return adobe::implementation::algorithm_ranges::lower_bound(boost::begin(range),
                                                                boost::end(range), value);
}

/*!
    \ingroup lower_bound

    \brief lower_bound implementation
*/
template <class ForwardRange, class T>
[[deprecated("Use std::ranges::lower_bound; adapt its result to the old return type if needed.")]]
inline
    typename boost::range_const_iterator<ForwardRange>::type lower_bound(const ForwardRange& range,
                                                                         const T& value) {
    return adobe::implementation::algorithm_ranges::lower_bound(boost::begin(range),
                                                                boost::end(range), value);
}

/*!
    \ingroup lower_bound

    \brief lower_bound implementation
*/
/*!
    \ingroup lower_bound

    \brief lower_bound implementation
*/
template <typename I, class T, class Compare>
[[deprecated("Use std::ranges::lower_bound; adapt its result to the old return type if needed.")]]
inline
    typename boost::lazy_disable_if<std::is_same<I, T>, boost::range_iterator<I>>::type lower_bound(
        I& range, const T& value, Compare comp) {
    return adobe::implementation::algorithm_ranges::lower_bound(boost::begin(range),
                                                                boost::end(range), value, comp);
}

/*!
    \ingroup lower_bound

    \brief lower_bound implementation
*/
template <class I, class T, class Compare>
[[deprecated("Use std::ranges::lower_bound; adapt its result to the old return type if needed.")]]
inline typename boost::lazy_disable_if<std::is_same<I, T>, boost::range_const_iterator<I>>::
    type lower_bound(const I& range, const T& value, Compare comp) {
    return adobe::implementation::algorithm_ranges::lower_bound(boost::begin(range),
                                                                boost::end(range), value, comp);
}

/**************************************************************************************************/

} // namespace fn
} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
