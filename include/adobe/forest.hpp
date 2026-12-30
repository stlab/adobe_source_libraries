/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/

#ifndef ADOBE_FOREST_HPP
#define ADOBE_FOREST_HPP

#include <adobe/iterator/set_next.hpp>

#include <boost/range.hpp>

#include <stlab/forest.hpp>
#include <stlab/forest_algorithms.hpp>

#include <utility>

namespace adobe {

/// Forest names in namespace `adobe` are compatibility names. Use `stlab` names in new code.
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
// Preserve direct calls to the Adobe specializations. For native Forest
// iterators, set_next dispatches to STLab's own hooks.
template <typename T>
struct set_next_fn<stlab::STLAB_FOREST_VERSION_NAMESPACE()::forest_detail::forest_iterator<T>> {
    void operator()(
        stlab::STLAB_FOREST_VERSION_NAMESPACE()::forest_detail::forest_iterator<T> x,
        stlab::STLAB_FOREST_VERSION_NAMESPACE()::forest_detail::forest_iterator<T> y) const {
        stlab::unsafe::set_next(x, y);
    }
};
template <stlab::full_order_iterator I>
struct set_next_fn<stlab::STLAB_FOREST_VERSION_NAMESPACE()::child_iterator<I>> {
    void operator()(stlab::STLAB_FOREST_VERSION_NAMESPACE()::child_iterator<I> x,
                    stlab::STLAB_FOREST_VERSION_NAMESPACE()::child_iterator<I> y) const {
        stlab::unsafe::set_next(adobe::pivot_of(x.base()), y.base());
    }
};
} // namespace unsafe

// The extra `true` constraint makes each Adobe overload more constrained than
// the corresponding STLab overload found by ADL, preserving the Boost result.

/// Returns a Boost iterator range over the immediate children of `x`.
template <stlab::full_order_iterator I>
    requires true
auto child_range(const I& x) {
    return boost::make_iterator_range(stlab::child_range(x));
}

/// Returns a Boost iterator range over `x` that tracks depth during traversal.
template <class R>
    requires stlab::full_order_iterator<typename R::iterator> && true
auto depth_range(R& x) {
    return boost::make_iterator_range(stlab::depth_range(x));
}

/// Returns a Boost iterator range over `x` that tracks depth during traversal.
template <class R>
    requires stlab::full_order_iterator<typename R::const_iterator> && true
auto depth_range(const R& x) {
    return boost::make_iterator_range(stlab::depth_range(x));
}

/// Returns a Boost iterator range over `x`, excluding subtrees rejected by `p`.
/// Finding the first match takes up to O(n) steps and calls to `p` for n edges.
template <class R, class P>
    requires stlab::full_order_iterator<typename R::iterator> && true
auto filter_fullorder_range(R& x, P p) {
    return boost::make_iterator_range(stlab::filter_fullorder_range(x, std::move_if_noexcept(p)));
}

/// Returns a Boost iterator range over `x`, excluding subtrees rejected by `p`.
/// Finding the first match takes up to O(n) steps and calls to `p` for n edges.
template <class R, class P>
    requires stlab::full_order_iterator<typename R::const_iterator> && true
auto filter_fullorder_range(const R& x, P p) {
    return boost::make_iterator_range(stlab::filter_fullorder_range(x, std::move_if_noexcept(p)));
}

/// Returns a Boost iterator range over the trailing edges in `x`.
/// Finding the first trailing edge takes up to linear time in the size of `x`.
template <class R>
    requires stlab::full_order_iterator<typename R::iterator> && true
auto postorder_range(R& x) {
    return boost::make_iterator_range(stlab::postorder_range(x));
}

/// Returns a Boost iterator range over the trailing edges in `x`.
/// Finding the first trailing edge takes up to linear time in the size of `x`.
template <class R>
    requires stlab::full_order_iterator<typename R::const_iterator> && true
auto postorder_range(const R& x) {
    return boost::make_iterator_range(stlab::postorder_range(x));
}

/// Returns a Boost iterator range over the leading edges in `x`.
/// Finding the first leading edge takes up to linear time in the size of `x`.
template <class R>
    requires stlab::full_order_iterator<typename R::iterator> && true
auto preorder_range(R& x) {
    return boost::make_iterator_range(stlab::preorder_range(x));
}

/// Returns a Boost iterator range over the leading edges in `x`.
/// Finding the first leading edge takes up to linear time in the size of `x`.
template <class R>
    requires stlab::full_order_iterator<typename R::const_iterator> && true
auto preorder_range(const R& x) {
    return boost::make_iterator_range(stlab::preorder_range(x));
}

/// Returns a Boost iterator range over `x` in reverse fullorder.
template <class R>
    requires stlab::full_order_iterator<typename R::iterator> && true
auto reverse_fullorder_range(R& x) {
    return boost::make_iterator_range(stlab::reverse_fullorder_range(x));
}

/// Returns a Boost iterator range over `x` in reverse fullorder.
template <class R>
    requires stlab::full_order_iterator<typename R::const_iterator> && true
auto reverse_fullorder_range(const R& x) {
    return boost::make_iterator_range(stlab::reverse_fullorder_range(x));
}

} // namespace adobe

#endif
