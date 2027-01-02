/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_EMPTY_HPP
#define ADOBE_EMPTY_HPP

/**************************************************************************************************/

#include <adobe/config.hpp>

#include <boost/mpl/bool.hpp>
#include <boost/operators.hpp>

#if defined(ADOBE_STD_SERIALIZATION)
#include <iosfwd>
#endif

/**************************************************************************************************/

namespace adobe {
inline namespace version_1 {

/**************************************************************************************************/

/*!
\model_of
    - \ref concept_regular_type
    - \ref stldoc_LessThanComparable

\brief An empty regular- and less-than-comparable- type.

\rationale
    empty_t is useful for default values. For example, value_t() will construct a value_t
containing
an empty_t by default.
*/

struct empty_t : private boost::totally_ordered<empty_t> {
    friend inline auto operator==(const empty_t&, const empty_t&) -> bool { return true; }
    friend inline auto operator<(const empty_t&, const empty_t&) -> bool { return false; }
    friend inline void swap(empty_t&, empty_t&) noexcept {}
};

#if defined(ADOBE_STD_SERIALIZATION)
auto operator<<(std::ostream& stream, const empty_t&) -> std::ostream&;
#endif

/**************************************************************************************************/

} // namespace version_1

/**************************************************************************************************/

/*!
    empty_base is used to provide a unique empty base class when base class chaining is used to
    reduce object size overhead such as with Boost operators in Boost 1.31.0
*/

//!\ingroup util_misc
template <typename Derived>
// Derived is a tag, not a CRTP interface.
// NOLINTNEXTLINE(bugprone-crtp-constructor-accessibility)
struct empty_base {};

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
