/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_FIND_MATCH_HPP
#define ADOBE_ALGORITHM_FIND_MATCH_HPP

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
\defgroup find_match find_match
\ingroup non_mutating_algorithm

Returns the first iterator \c i in the range <code>[first, last)</code> such that <code>comp(value,
*i)</code> return true. Returns last if no such iterator exists.

\complexity
Linear: at most <code>last - first</code> applications of \c comp.
*/
/**************************************************************************************************/
/*!
    \ingroup find_match

    \brief find_match implementation
*/
// Preserve bind-expression arguments, reference wrappers, and typed conversions.
// NOLINTBEGIN(modernize-avoid-bind,modernize-use-transparent-functors)
template <class InputIterator, class T, class Compare>
[[deprecated("Use std::ranges::find_if with a bound predicate.")]]
inline auto find_match(InputIterator first, InputIterator last, const T& value, Compare comp)
    -> InputIterator {
    // Preserve nested-bind and reference-wrapper semantics.
    // NOLINTNEXTLINE(modernize-avoid-bind)
    return std::ranges::find_if(first, last, std::bind(comp, value, std::placeholders::_1));
}

/*!
    \ingroup find_match

    \brief find_match implementation
*/
template <class InputRange, class T, class Compare>
[[deprecated("Use std::ranges::find_if with a bound predicate.")]]
inline auto find_match(InputRange& range, const T& value, Compare comp) ->
    typename boost::range_iterator<InputRange>::type {
    return std::ranges::find_if(
        boost::begin(range), boost::end(range),
        std::bind(comp, value, std::placeholders::_1)); // NOLINT(modernize-avoid-bind): Preserve
                                                        // bound-value semantics.
}

/*!
    \ingroup find_match

    \brief find_match implementation
*/
template <class InputRange, class T, class Compare>
[[deprecated("Use std::ranges::find_if with a bound predicate.")]]
inline auto find_match(const InputRange& range, const T& value, Compare comp) ->
    typename boost::range_const_iterator<InputRange>::type {
    return std::ranges::find_if(
        boost::begin(range), boost::end(range),
        std::bind(comp, value, std::placeholders::_1)); // NOLINT(modernize-avoid-bind): Preserve
                                                        // bound-value semantics.
}

/*!
    \ingroup find_match

    \brief find_match implementation
*/
template <class InputIterator, class T, class Compare = std::equal_to<T>>
[[deprecated("Use std::ranges::find_if with a bound predicate.")]]
inline auto find_match(InputIterator first, InputIterator last, const T& value) -> InputIterator {
    return std::ranges::find_if(
        first, last,
        std::bind(std::equal_to<T>{}, value,
                  std::placeholders::
                      _1)); // NOLINT(modernize-avoid-bind,modernize-use-transparent-functors):
                            // Preserve bound values and typed conversions.
}

/*!
    \ingroup find_match

    \brief find_match implementation
*/
template <class InputRange, class T, class Compare = std::equal_to<T>>
[[deprecated("Use std::ranges::find_if with a bound predicate.")]]
inline auto find_match(InputRange& range, const T& value) ->
    typename boost::range_iterator<InputRange>::type {
    return std::ranges::find_if(
        boost::begin(range), boost::end(range),
        std::bind(std::equal_to<T>{}, value,
                  std::placeholders::
                      _1)); // NOLINT(modernize-avoid-bind,modernize-use-transparent-functors):
                            // Preserve bound values and typed conversions.
}

/*!
    \ingroup find_match

    \brief find_match implementation
*/
template <class InputRange, class T, class Compare = std::equal_to<T>>
[[deprecated("Use std::ranges::find_if with a bound predicate.")]]
inline auto find_match(const InputRange& range, const T& value) ->
    typename boost::range_const_iterator<InputRange>::type {
    return std::ranges::find_if(
        boost::begin(range), boost::end(range),
        std::bind(std::equal_to<T>{}, value,
                  std::placeholders::
                      _1)); // NOLINT(modernize-avoid-bind,modernize-use-transparent-functors):
                            // Preserve bound values and typed conversions.
}

/**************************************************************************************************/

// NOLINTEND(modernize-avoid-bind,modernize-use-transparent-functors)
} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
