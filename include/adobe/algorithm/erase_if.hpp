/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_ERASE_IF_HPP
#define ADOBE_ALGORITHM_ERASE_IF_HPP

#include <adobe/config.hpp>

#include <cassert>
#include <iterator>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>

#include <adobe/algorithm/find.hpp>
#include <adobe/algorithm/remove.hpp>
#include <adobe/container/storage.hpp>

/**************************************************************************************************/

#include <adobe/implementation/algorithm_ranges.hpp>
#include <stlab/algorithm/erase.hpp>
#include <utility>

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup erase erase [review]
\ingroup container_algorithm

The current \c erase member function on containers does not have a uniform interface. The \c erase
algorithm here provides a normalized interface to erase on all containers.

The \c erase_if algorithm erases any value from the container (within the optionally supplied range)
which satisfies the predicate. The erase is handled efficiently for any container type.

\complexity
    Linear. Exactly <code>last - first</code> applications of \c pred.
*/
/**************************************************************************************************/

namespace implementation {

template <typename T> // T models Container
auto erase(T& x, typename T::iterator f, typename T::iterator l, block_tag) ->
    typename T::iterator {
    return x.erase(f, l);
}

template <typename T> // T models Container
auto erase(T& x, typename T::iterator f, typename T::iterator l, node_tag) -> typename T::iterator {
    x.erase(std::move(f), l);
    return l;
}

} // namespace implementation

/**************************************************************************************************/

/*!
    \ingroup erase
*/
template <typename T>
// T models Container
[[deprecated("Use the container's erase member.")]]
auto erase(T& x, typename T::iterator f, typename T::iterator l) -> typename T::iterator {
    return implementation::erase(x, std::move(f), std::move(l),
                                 typename storage_category<T>::type());
}

/**************************************************************************************************/

/*!
    \ingroup erase
*/
template <typename T, // T models Container
          typename R>
// T models Container
[[deprecated("Use the container's erase member.")]]
// R models Range(iterator(T), iterator(T))
auto erase(T& x, const R& r) -> typename T::iterator {
    return erase(x, boost::begin(r), boost::end(r));
}

/*!
    \ingroup erase
*/

template <typename T>
[[deprecated("Use the container's erase member.")]]
auto erase(T& x, typename T::iterator f) -> typename T::iterator {
    assert(f != end(x) && "FATAL (sparent) : Attempt to erase the end of a container.");
    return erase(x, f, std::next(f));
}

/**************************************************************************************************/

namespace implementation {

template <typename T, // T models Container
          typename P>
// P models UnaryPredicate
void erase_if(T& x, typename T::iterator f, typename T::iterator l, P p, block_tag) {
    stlab::erase_if(x, f, l, p);
}

template <typename T, // T models Container
          typename P>
// P models UnaryPredicate
void erase_if(T& x, typename T::iterator f, typename T::iterator l, P p, node_tag) {
    stlab::erase_if(x, f, l, p);
}

} // namespace implementation

/**************************************************************************************************/

/*!
    \ingroup erase
*/

template <typename T, // T models Container
          typename P>
[[deprecated("Use std::erase_if, or stlab::erase_if for a partial range.")]]
// P models UnaryPredicate
void erase_if(T& x, typename T::iterator f, typename T::iterator l, P p) {
    stlab::erase_if(x, f, l, p);
}

/*!
    \ingroup erase
*/

template <typename T, // T models Container
          typename P>
[[deprecated("Use std::erase_if, or stlab::erase_if for a partial range.")]]
// P models UnaryPredicate
void erase_if(T& x, P p) {
    stlab::erase_if(x, boost::begin(x), boost::end(x), p);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
