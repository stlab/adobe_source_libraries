/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_MEDIAN_HPP
#define ADOBE_ALGORITHM_MEDIAN_HPP

#include <adobe/algorithm/select.hpp>
#include <adobe/functional.hpp>
#include <stlab/algorithm/median.hpp>

#include <functional>

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup median median
\ingroup sorting

As with adobe::min and adobe::max, adobe::median is a select algorithm. The median algorithm returns
the second of three arguments. The algorithm is stable, which is to say that if the arguments are
in non-decresing order then the identity of the returned element will be the second identity of the
second argument.

\see
    - \ref minmax
    - \ref clamp
    - \ref select
*/

/**************************************************************************************************/

/*!
    \ingroup median
    \brief median implementation
*/
template <typename T, typename R>
[[deprecated("Use stlab::median")]]
inline auto median(const T& a, const T& b, const T& c, R r) -> const T& {
    return stlab::median(a, b, c, r);
}

/*!
    \ingroup median
    \brief median implementation
*/
template <typename T, typename R>
[[deprecated("Use stlab::median")]]
inline auto median(T& a, T& b, T& c, R r) -> T& {
    return stlab::median(a, b, c, r);
}

/*!
    \ingroup median
    \brief median implementation
*/
template <typename T>
[[deprecated("Use stlab::median")]]
inline auto median(const T& a, const T& b, const T& c) -> const T& {
    return stlab::median(a, b, c, less());
}

/*!
    \ingroup median
    \brief median implementation
*/
template <typename T>
[[deprecated("Use stlab::median")]]
inline auto median(T& a, T& b, T& c) -> T& {
    return stlab::median(a, b, c, less());
}

/**************************************************************************************************/

} // namespace adobe
#endif
