/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_MINMAX_HPP
#define ADOBE_ALGORITHM_MINMAX_HPP

#include <adobe/config.hpp>

#include <algorithm>
#include <functional>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>

#include <adobe/algorithm/select.hpp>

#include <adobe/functional/operator.hpp>

/**************************************************************************************************/

#include <adobe/implementation/algorithm_ranges.hpp>
#include <stlab/algorithm/minmax.hpp>

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup minmax min / max
\ingroup sorting

\note adobe::max differs is stable with respect to sort order where std::max is not. That is:

<code>
int a = 1;
int b = 1;

assert(&adobe::max(a, b) == b);
assert(&std::max(a, b) == a);
</code>

adobe::min and adobe::max also implement non-const forms which are not available in the standard
which allow the result to be used as an l-value.

<code>
int a = 1;
int b = 2;

adobe::min(a, b) = 10;

assert(a == 10);
</code>

\see
    - [STL documentation for min](https://www.boost.org/sgi/stl/min.html)
    - [STL documentation for max](https://www.boost.org/sgi/stl/max.html)
    - [STL documentation for min_element](https://www.boost.org/sgi/stl/min_element.html)
    - [STL documentation for max_element](https://www.boost.org/sgi/stl/max_element.html)
*/
/**************************************************************************************************/

/*!
    \ingroup minmax

    \brief minmax implementation
*/

template <class T, class R>
[[deprecated("Use stlab::min from stlab-algorithm.")]]
inline auto(min)(const T& a, const T& b, R r) -> const T& {
    return stlab::min(a, b, r);
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/

template <class T, class R>
[[deprecated("Use stlab::min from stlab-algorithm.")]]
inline auto(min)(T& a, T& b, R r) -> T& {
    return stlab::min(a, b, r);
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/

template <class T>
[[deprecated("Use stlab::min from stlab-algorithm.")]]
inline auto(min)(const T& a, const T& b) -> const T& {
    return stlab::min(a, b);
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/

template <class T>
[[deprecated("Use stlab::min from stlab-algorithm.")]]
inline auto(min)(T& a, T& b) -> T& {
    return stlab::min(a, b);
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/

template <class T, class R>
[[deprecated("Use stlab::max from stlab-algorithm.")]]
inline auto(max)(const T& a, const T& b, R r) -> const T& {
    return stlab::max(a, b, r);
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/

template <class T, class R>
[[deprecated("Use stlab::max from stlab-algorithm.")]]
inline auto(max)(T& a, T& b, R r) -> T& {
    return stlab::max(a, b, r);
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/

template <class T>
[[deprecated("Use stlab::max from stlab-algorithm.")]]
inline auto(max)(const T& a, const T& b) -> const T& {
    return stlab::max(a, b);
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/

template <class T>
[[deprecated("Use stlab::max from stlab-algorithm.")]]
inline auto(max)(T& a, T& b) -> T& {
    return stlab::max(a, b);
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/
template <class ForwardRange>
[[deprecated("Use std::ranges::min_element; adapt its result to the old return type if needed.")]]
inline auto min_element(ForwardRange& range) -> typename boost::range_iterator<ForwardRange>::type {
    return adobe::implementation::algorithm_ranges::min_element(boost::begin(range),
                                                                boost::end(range));
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/
template <class ForwardRange>
[[deprecated("Use std::ranges::min_element; adapt its result to the old return type if needed.")]]
inline auto min_element(const ForwardRange& range) ->
    typename boost::range_const_iterator<ForwardRange>::type {
    return adobe::implementation::algorithm_ranges::min_element(boost::begin(range),
                                                                boost::end(range));
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/
template <class ForwardIterator, class R>
[[deprecated("Use std::ranges::min_element; adapt its result to the old return type if needed.")]]
inline auto min_element(ForwardIterator first, ForwardIterator last, R r) -> ForwardIterator {
    return adobe::implementation::algorithm_ranges::min_element(
        first, last, std::bind(r, std::placeholders::_1, std::placeholders::_2));
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/
template <class ForwardRange, class R>
[[deprecated("Use std::ranges::min_element; adapt its result to the old return type if needed.")]]
inline auto min_element(ForwardRange& range, R r) ->
    typename boost::range_iterator<ForwardRange>::type {
    return adobe::implementation::algorithm_ranges::min_element(boost::begin(range),
                                                                boost::end(range), r);
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/
template <class ForwardRange, class R>
[[deprecated("Use std::ranges::min_element; adapt its result to the old return type if needed.")]]
inline auto min_element(const ForwardRange& range, R r) ->
    typename boost::range_const_iterator<ForwardRange>::type {
    return adobe::implementation::algorithm_ranges::min_element(boost::begin(range),
                                                                boost::end(range), r);
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/
template <class ForwardRange>
[[deprecated("Use std::ranges::max_element; adapt its result to the old return type if needed.")]]
inline auto max_element(ForwardRange& range) -> typename boost::range_iterator<ForwardRange>::type {
    return adobe::implementation::algorithm_ranges::max_element(boost::begin(range),
                                                                boost::end(range));
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/
template <class ForwardRange>
[[deprecated("Use std::ranges::max_element; adapt its result to the old return type if needed.")]]
inline auto max_element(const ForwardRange& range) ->
    typename boost::range_const_iterator<ForwardRange>::type {
    return adobe::implementation::algorithm_ranges::max_element(boost::begin(range),
                                                                boost::end(range));
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/
template <class ForwardIterator, class R>
[[deprecated("Use std::ranges::max_element; adapt its result to the old return type if needed.")]]
inline auto max_element(ForwardIterator first, ForwardIterator last, R r) -> ForwardIterator {
    return adobe::implementation::algorithm_ranges::max_element(
        first, last, std::bind(r, std::placeholders::_1, std::placeholders::_2));
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/
template <class ForwardRange, class R>
[[deprecated("Use std::ranges::max_element; adapt its result to the old return type if needed.")]]
inline auto max_element(ForwardRange& range, R r) ->
    typename boost::range_iterator<ForwardRange>::type {
    return adobe::implementation::algorithm_ranges::max_element(boost::begin(range),
                                                                boost::end(range), r);
}

/*!
    \ingroup minmax

    \brief minmax implementation
*/
template <class ForwardRange, class R>
[[deprecated("Use std::ranges::max_element; adapt its result to the old return type if needed.")]]
inline auto max_element(const ForwardRange& range, R r) ->
    typename boost::range_const_iterator<ForwardRange>::type {
    return adobe::implementation::algorithm_ranges::max_element(boost::begin(range),
                                                                boost::end(range), r);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
