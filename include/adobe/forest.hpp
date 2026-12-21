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

namespace adobe {

/// Forest names in namespace `adobe` are deprecated; use their `stlab` equivalents.
/// The edge type is `stlab::forest_edge`, rather than the former integer edge type.
using stlab::child_adaptor;
using stlab::child_begin;
using stlab::child_end;
using stlab::child_iterator;
using stlab::child_range;
using stlab::depth_fullorder_iterator;
using stlab::depth_range;
using stlab::edge_iterator;
using stlab::filter_fullorder_iterator;
using stlab::filter_fullorder_range;
using stlab::find_edge;
using stlab::find_edge_reverse;
using stlab::find_parent;
using stlab::forest;
using stlab::forest_edge;
using stlab::forest_leading_edge;
using stlab::forest_trailing_edge;
using stlab::has_children;
using stlab::leading_of;
using stlab::pivot;
using stlab::pivot_of;
using stlab::postorder_range;
using stlab::preorder_range;
using stlab::reverse_fullorder_iterator;
using stlab::reverse_fullorder_range;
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

} // namespace adobe

#endif
