/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_IOTA_HPP
#define ADOBE_ALGORITHM_IOTA_HPP

#include <adobe/config.hpp>
#include <stlab/algorithm/iota.hpp>
#include <utility>

#include <adobe/functional.hpp>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup iota iota
\ingroup numeric

\c iota assigns sequentially increasing values to a range. That is, it assigns \c value to
\c *first, <code>value + 1</code> to <code>*(first + 1)</code> and so on. In general, each
iterator \c i in the range <code>[first, last)</code> is assigned
<code>value + (i - first)</code>.

\result the next value is returned.

\requirements
    - \c ForwardIterator is mutable.
    - \c T is Assignable.
    - If \c x is an object of type \c T, then \c ++x is defined.
    - \c T is convertible to <code>ForwardIterator::value_type</code>
    - <code>[first, last)</code> is a valid range.

\complexity
    - Linear. Exactly <code>last - first</code> assignments.
*/
/**************************************************************************************************/
/*!
    \ingroup iota

    \brief iota implementation
*/
template <class ForwardIterator, class T>
[[deprecated("Use stlab::iota")]]
auto iota(ForwardIterator first, ForwardIterator last, const T& value) -> T {
    return stlab::iota(std::move(first), std::move(last), value);
}

/*!
    \ingroup iota

    \brief iota implementation
*/
template <class ForwardRange, class T>
[[deprecated("Use stlab::iota")]]
auto iota(ForwardRange& range, const T& value) -> T {
    return stlab::iota(boost::begin(range), boost::end(range), value);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
