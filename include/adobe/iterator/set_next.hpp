/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
#ifndef ADOBE_ITERATOR_SET_NEXT_HPP
#define ADOBE_ITERATOR_SET_NEXT_HPP

#include <adobe/config.hpp>
#include <stlab/iterator/set_next.hpp>

namespace adobe::unsafe {

/// \addtogroup adobe_iterator
/// @{

/// Legacy node-link customization; existing specializations remain supported.
template <class I>
struct set_next_fn;

/// @}

} // namespace adobe::unsafe

// The version namespace must remain inside stlab.
// NOLINTNEXTLINE(modernize-concat-nested-namespaces)
namespace stlab {
STLAB_ALGORITHM_VERSION_NAMESPACE_BEGIN()
namespace unsafe {

/// Bridges an existing ASL link customization to stlab-algorithm.
template <class I>
    requires requires(I first, I next) { adobe::unsafe::set_next_fn<I>{}(first, next); }
struct set_next_fn<I> {
    /// Sets the successor using the existing ASL hook.
    void operator()(const I& first, const I& next) const {
        adobe::unsafe::set_next_fn<I>{}(first, next);
    }
};

} // namespace unsafe
STLAB_ALGORITHM_VERSION_NAMESPACE_END()
} // namespace stlab

namespace adobe::unsafe {

/// \addtogroup adobe_iterator
/// @{

/// Sets `first`'s successor to `next` using the existing customization.
template <class I>
[[deprecated("Use stlab::unsafe::set_next from <stlab/iterator/set_next.hpp>.")]]
inline void set_next(I first, I next) {
    stlab::unsafe::set_next(first, next);
}

/// Inserts the inclusive node sequence after `position`, preserving node identities.
template <class I>
[[deprecated("Use stlab::unsafe::splice_node_range.")]]
inline void splice_node_range(I position, I first, I last) {
    stlab::unsafe::splice_node_range(position, first, last);
}

/// Unlinks the successor of `position`.
template <class I>
[[deprecated("Use stlab::unsafe::skip_next_node.")]]
inline void skip_next_node(I position) {
    stlab::unsafe::skip_next_node(position);
}

/// Unlinks the node at a bidirectional position.
template <class I>
[[deprecated("Use stlab::unsafe::skip_node.")]]
inline void skip_node(I position) {
    stlab::unsafe::skip_node(position);
}

/// @}

} // namespace adobe::unsafe

#endif
