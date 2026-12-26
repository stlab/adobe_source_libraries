/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_SORTED_HPP
#define ADOBE_ALGORITHM_SORTED_HPP

#include <algorithm>
#include <functional>
#include <iterator>
#include <stlab/algorithm/sorted.hpp>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>

#include <adobe/functional/operator.hpp>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup sorted sorted
\ingroup sorting
*/

/*!
\ingroup sorted
*/
/// Returns the second position of the first nonincreasing pair, or l, in O(n) comparisons.
///
/// O is a strict weak ordering. Example: [1, 1, 2] returns the second 1.
template <typename I, // I models ForwardIterator
          typename O>
// O models StrictWeakOrdering on value_type(I)
[[deprecated("Use stlab::strictly_sorted_until")]]
I sorted(I f, I l, O o) {
    return stlab::strictly_sorted_until(f, l, o);
}

/**************************************************************************************************/

/*!
\ingroup sorted
*/
/// Uses sorted's strict-order contract with the default ordering.
///
/// Example: [1, 1, 2] returns the second 1; the result borrows the input.
template <typename I> // I models ForwardIterator, value_type(I) models LessThanComparable
[[deprecated("Use stlab::strictly_sorted_until")]]
I sorted(I f, I l) {
    return stlab::strictly_sorted_until(f, l, less());
}

/**************************************************************************************************/

/*!
\ingroup sorted
*/
/// Tests strict increase under strict weak ordering o in O(n) comparisons.
///
/// Example: [1, 1, 2] is not strictly increasing.
template <typename I, // I models ForwardIterator
          typename O>
// O models StrictWeakOrdering on value_type(I)
[[deprecated("Use stlab::is_strictly_sorted")]]
inline bool is_sorted(I f, I l, O o) {
    return stlab::is_strictly_sorted(f, l, o);
}

/**************************************************************************************************/

/*!
\ingroup sorted
*/
/// Tests strict increase with the default ordering in O(n) comparisons.
///
/// Example: [1, 1, 2] returns false, unlike the no-argument range overload.
template <typename I> // I models ForwardIterator, value_type(I) models LessThanComparable
[[deprecated("Use stlab::is_strictly_sorted")]]
inline bool is_sorted(I f, I l) {
    return stlab::is_strictly_sorted(f, l, less());
}

/**************************************************************************************************/

/*!
\ingroup sorted
*/
/// Tests strict increase after projection p under strict weak ordering c.
///
/// Uses O(n) comparisons. Example: project records onto their keys.
template <typename I, // I models ForwardIterator
          typename C, // C models StrictWeakOrdering(T, T)
          typename P>
// P models UnaryFunction(value_type(I)) -> T
[[deprecated("Use stlab::is_strictly_sorted")]]
inline bool is_sorted(I f, I l, C c, P p) {
    return stlab::is_strictly_sorted(f, l, c, p);
}

/**************************************************************************************************/

/*!
\ingroup sorted
*/
/// Tests a Boost range's projected strict order in O(n) comparisons.
///
/// Uses the iterator overload's ordering contract; iterator-pair ranges remain supported.
/// Example: is_sorted(records, std::less<>{}, &record::key).
template <typename I, // I models ForwardRange
          typename C, // C models StrictWeakOrdering(T, T)
          typename P>
// P models UnaryFunction(value_type(I)) -> T
[[deprecated("Use stlab::is_strictly_sorted")]]
inline bool is_sorted(const I& r, C c, P p) {
    return stlab::is_strictly_sorted(boost::begin(r), boost::end(r), c, p);
}

/**************************************************************************************************/

/*!
\ingroup sorted
*/
/// Tests a Boost range's strict order under strict weak ordering c in O(n) comparisons.
///
/// Example: is_sorted(values, std::less<>{}) rejects adjacent equivalents.
template <typename I, // I models ForwardRange
          typename C>
// C models StrictWeakOrdering(T, T)
[[deprecated("Use stlab::is_strictly_sorted")]]
inline bool is_sorted(const I& r, C c) {
    return stlab::is_strictly_sorted(boost::begin(r), boost::end(r), c);
}

/**************************************************************************************************/

/*!
\ingroup sorted
*/
/// Tests nondecreasing order in O(n) comparisons, unlike the strict comparator overloads.
///
/// Example: [1, 1, 2] returns true. Boost iterator-pair ranges remain supported.
template <typename I> // I models ForwardRange
[[deprecated("Use std::ranges::is_sorted")]]
inline bool is_sorted(const I& r) {
    return std::ranges::is_sorted(boost::begin(r), boost::end(r), less());
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
