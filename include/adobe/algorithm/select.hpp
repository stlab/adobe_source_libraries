/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_SELECT_HPP
#define ADOBE_ALGORITHM_SELECT_HPP

#include <cassert>
#include <stlab/algorithm/select.hpp>

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup select select
\ingroup sorting

The select() algorithms are building blocks for other algorithms such as median() and
clamp(). The general form of a select algorithm is:

select_<argument_index>_<argument_ordering>()

For example: <code>select_1_3_ab(a, b, c)</code> means "select the second of three element
(index starts at zero) assuming that arguments \c a and \c b are supplied in non-decreasing order."

Because these routines are low level, they do not atomatically bind their comparison argument
nor provide convience functions defaulting the comparison to less(). That is handled at a higher
level.

All of the select function are stable. An algorithm is stable if it respects the original order of
equivalent objects. So if we think of minimum and maximum as selecting, respectively, the smallest
and second-smallest from a list of two arguments, stability requires that when called with
equivalent elements, minimum should return the first and maximum the second.

\see
    - \ref minmax
    - \ref median
    - \ref clamp
*/

/**************************************************************************************************/

/*!
    \ingroup select
    \brief select_0 implementation
*/
template <class T, class R>
[[deprecated("Use stlab::select_0_2")]]
inline auto select_0_2(const T& a, const T& b, R r) -> const T& {
    return stlab::select_0_2(a, b, r);
}

/*!
    \ingroup select
    \brief select_0 implementation
*/
template <class T, class R>
[[deprecated("Use stlab::select_0_2")]]
inline auto select_0_2(T& a, T& b, R r) -> T& {
    return stlab::select_0_2(a, b, r);
}

/*!
    \ingroup select
    \brief select_0 implementation
*/
template <class T, class R>
[[deprecated("Use stlab::select_1_2")]]
inline auto select_1_2(const T& a, const T& b, R r) -> const T& {
    return stlab::select_1_2(a, b, r);
}

/*!
    \ingroup select
    \brief select_0 implementation
*/
template <class T, class R>
[[deprecated("Use stlab::select_1_2")]]
inline auto select_1_2(T& a, T& b, R r) -> T& {
    return stlab::select_1_2(a, b, r);
}

/*!
    \ingroup select
    \brief select_1_ab implementation
*/
template <typename T, typename R>
[[deprecated("Use stlab::select_1_3_ac")]]
inline auto select_1_3_ac(const T& a, const T& b, const T& c, R r) -> const T& {
    return stlab::select_1_3_ac(a, b, c, r);
}

/*!
    \ingroup select
    \brief select_1_ab implementation
*/
template <typename T, typename R>
[[deprecated("Use stlab::select_1_3_ac")]]
inline auto select_1_3_ac(T& a, T& b, T& c, R r) -> T& {
    return stlab::select_1_3_ac(a, b, c, r);
}

/*!
    \ingroup select
    \brief select_1_ab implementation
*/
template <typename T, typename R>
[[deprecated("Use stlab::select_1_3_ab")]]
inline auto select_1_3_ab(const T& a, const T& b, const T& c, R r) -> const T& {
    return stlab::select_1_3_ab(a, b, c, r);
}

/*!
    \ingroup select
    \brief select_1_ab implementation
*/
template <typename T, typename R>
[[deprecated("Use stlab::select_1_3_ab")]]
inline auto select_1_3_ab(T& a, T& b, T& c, R r) -> T& {
    return stlab::select_1_3_ab(a, b, c, r);
}

/*!
    \ingroup select
    \brief select_1 implementation
*/
template <typename T, typename R>
[[deprecated("Use stlab::select_1_3")]]
inline auto select_1_3(const T& a, const T& b, const T& c, R r) -> const T& {
    return stlab::select_1_3(a, b, c, r);
}

/*!
    \ingroup select
    \brief select_1 implementation
*/
template <typename T, typename R>
[[deprecated("Use stlab::select_1_3")]]
inline auto select_1_3(T& a, T& b, T& c, R r) -> T& {
    return stlab::select_1_3(a, b, c, r);
}

/**************************************************************************************************/

} // namespace adobe

#endif
