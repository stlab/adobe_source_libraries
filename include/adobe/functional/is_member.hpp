/*
    Copyright 2008 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#ifndef ADOBE_FUNCTIONAL_IS_MEMBER_HPP
#define ADOBE_FUNCTIONAL_IS_MEMBER_HPP

#include <adobe/config.hpp>

#include <boost/iterator/iterator_traits.hpp>
#include <boost/range/begin.hpp>
#include <boost/range/const_iterator.hpp>
#include <boost/range/end.hpp>

#include <adobe/algorithm/binary_search.hpp>
#include <adobe/functional/operator.hpp>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

/*! \addtogroup misc_functional
@{
*/

template <typename I,        // I ForwardIterator
          typename O = less> // O modles StrictWeakOrdering
struct is_member {
    using result_type = bool;

    // Standard [first, last) ordering.
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    is_member(I f, I l, O o = O()) : first(f), last(l), compare(o) {}

    auto operator()(const typename boost::iterator_value<I>::type& x) const -> bool {
        return binary_search(first, last, x, compare) != last;
    }

    I first;
    I last;
    O compare;
};

template <typename I> // I models ForwardIterator
auto make_is_member(I f, I l) -> is_member<I, less> {
    return is_member<I, less>(f, l);
}

template <typename I, // I models ForwardIterator
          typename O>
// O modles StrictWeakOrdering
auto make_is_member(I f, I l, O o) -> is_member<I, O> {
    return is_member<I, O>(f, l, o);
}

template <typename I> // I models ForwardRange
auto make_is_member(const I& r) -> is_member<typename boost::range_const_iterator<I>::type, less> {
    return make_is_member(begin(r), end(r));
}

template <typename I, // I models ForwardRange
          typename O>
// O modles StrictWeakOrdering
auto make_is_member(const I& r, O o)
    -> is_member<typename boost::range_const_iterator<I>::type, O> {
    return make_is_member(begin(r), end(r), o);
}

//!@}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
