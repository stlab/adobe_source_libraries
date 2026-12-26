/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/

#ifndef ADOBE_FOREST_HPP
#define ADOBE_FOREST_HPP

#include <adobe/algorithm/reverse.hpp>
#include <adobe/iterator/set_next.hpp>

#include <boost/range.hpp>

#include <stlab/forest.hpp>
#include <stlab/forest_algorithms.hpp>

#include <utility>

namespace adobe {

/// Forest names in namespace `adobe` are deprecated; use their `stlab` equivalents.
/// The edge type is `stlab::forest_edge`, rather than the former integer edge type.
using stlab::child_adaptor;
using stlab::child_begin;
using stlab::child_end;
using stlab::child_iterator;
using stlab::depth_fullorder_iterator;
using stlab::edge_iterator;
using stlab::filter_fullorder_iterator;
using stlab::find_edge;
using stlab::find_edge_reverse;
using stlab::find_parent;
using stlab::forest;
using stlab::forest_edge;
using stlab::forest_leading_edge;
using stlab::forest_trailing_edge;
using stlab::has_children;
using stlab::leading_of;
using stlab::operator!=;
using stlab::operator==;
using stlab::pivot;
using stlab::pivot_of;
using stlab::reverse_fullorder_iterator;
using stlab::trailing_of;
using stlab::transform_forest;

namespace unsafe {
template <typename T>
struct set_next_fn<stlab::STLAB_FOREST_VERSION_NAMESPACE()::forest_detail::forest_iterator<T>> {
    void operator()(
        stlab::STLAB_FOREST_VERSION_NAMESPACE()::forest_detail::forest_iterator<T> x,
        stlab::STLAB_FOREST_VERSION_NAMESPACE()::forest_detail::forest_iterator<T> y) const {
        stlab::unsafe::set_next(x, y);
    }
};
template <typename I>
struct set_next_fn<stlab::STLAB_FOREST_VERSION_NAMESPACE()::child_iterator<I>> {
    void operator()(stlab::STLAB_FOREST_VERSION_NAMESPACE()::child_iterator<I> x,
                    stlab::STLAB_FOREST_VERSION_NAMESPACE()::child_iterator<I> y) const {
        adobe::unsafe::set_next(adobe::pivot_of(x.base()), y.base());
    }
};
} // namespace unsafe

// These requires-clauses prefer the Adobe overloads when ADL also finds STLab.
// FullorderIterator is a caller precondition until STLab publishes the concept:
// https://github.com/stlab/stlab-forest/issues/3
// Replace the comment-only requirement and verify lookup as tracked in
// https://github.com/stlab/adobe_source_libraries/issues/176.

/// Returns a Boost iterator range over the immediate children of `x`.
///
/// \pre `I` models the proposed
/// <a href="https://github.com/stlab/stlab-forest/issues/3">`FullorderIterator` contract</a>.
template <class I> // I models FullorderIterator
requires true auto child_range(const I& x) {
    return boost::make_iterator_range(stlab::child_range(x));
}

// R models FullorderRange: the iterator used by each overload models FullorderIterator.

/// Returns a Boost iterator range over `x` that tracks depth during traversal.
template <class R>
requires requires {
    typename R::iterator;
}
auto depth_range(R& x) { return boost::make_iterator_range(stlab::depth_range(x)); }

/// Returns a Boost iterator range over `x` that tracks depth during traversal.
template <class R>
requires requires {
    typename R::const_iterator;
}
auto depth_range(const R& x) { return boost::make_iterator_range(stlab::depth_range(x)); }

/// Returns a Boost iterator range over `x`, excluding subtrees rejected by `p`.
/// Finding the first match takes up to O(n) steps and calls to `p` for n edges.
template <class R, class P>
requires requires {
    typename R::iterator;
}
auto filter_fullorder_range(R& x, P p) {
    return boost::make_iterator_range(stlab::filter_fullorder_range(x, std::move_if_noexcept(p)));
}

/// Returns a Boost iterator range over `x`, excluding subtrees rejected by `p`.
/// Finding the first match takes up to O(n) steps and calls to `p` for n edges.
template <class R, class P>
requires requires {
    typename R::const_iterator;
}
auto filter_fullorder_range(const R& x, P p) {
    return boost::make_iterator_range(stlab::filter_fullorder_range(x, std::move_if_noexcept(p)));
}

/// Returns a Boost iterator range over the trailing edges in `x`.
/// Finding the first trailing edge takes up to linear time in the size of `x`.
template <class R>
requires requires {
    typename R::iterator;
}
auto postorder_range(R& x) { return boost::make_iterator_range(stlab::postorder_range(x)); }

/// Returns a Boost iterator range over the trailing edges in `x`.
/// Finding the first trailing edge takes up to linear time in the size of `x`.
template <class R>
requires requires {
    typename R::const_iterator;
}
auto postorder_range(const R& x) { return boost::make_iterator_range(stlab::postorder_range(x)); }

/// Returns a Boost iterator range over the leading edges in `x`.
/// Finding the first leading edge takes up to linear time in the size of `x`.
template <class R>
requires requires {
    typename R::iterator;
}
auto preorder_range(R& x) { return boost::make_iterator_range(stlab::preorder_range(x)); }

/// Returns a Boost iterator range over the leading edges in `x`.
/// Finding the first leading edge takes up to linear time in the size of `x`.
template <class R>
requires requires {
    typename R::const_iterator;
}
auto preorder_range(const R& x) { return boost::make_iterator_range(stlab::preorder_range(x)); }

/// Returns a Boost iterator range over `x` in reverse fullorder.
template <class R>
requires requires {
    typename R::iterator;
}
auto reverse_fullorder_range(R& x) {
    return boost::make_iterator_range(stlab::reverse_fullorder_range(x));
}

/// Returns a Boost iterator range over `x` in reverse fullorder.
template <class R>
requires requires {
    typename R::const_iterator;
}
auto reverse_fullorder_range(const R& x) {
    return boost::make_iterator_range(stlab::reverse_fullorder_range(x));
}

} // namespace adobe

#endif
