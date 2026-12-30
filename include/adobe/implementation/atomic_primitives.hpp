/*
    Copyright 2008 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/******************************************************************************/

#ifndef ADOBE_IMPLEMENTATION_ATOMIC_PRIMITIVES_HPP
#define ADOBE_IMPLEMENTATION_ATOMIC_PRIMITIVES_HPP

#include <adobe/config.hpp>

#include <atomic>
#include <cstddef>
#ifndef NDEBUG
#include <iostream>
#endif

#include <adobe/typeinfo.hpp>

/******************************************************************************/

namespace adobe::implementation {

/******************************************************************************/
template <typename T>
struct atomic {
    using value_type = T;

    using type = std::atomic<T>;
};

/******************************************************************************/

#ifndef NDEBUG
template <typename T>
auto operator<<(std::ostream& s, const typename atomic<T>::type& x) -> std::ostream& {
    return s << static_cast<T>(x);
}
#endif

/******************************************************************************/

using atomic_t = adobe::implementation::atomic<std::size_t>;

static_assert(sizeof(atomic_t::type) == sizeof(atomic_t::value_type));

/******************************************************************************/

} // namespace adobe::implementation

/******************************************************************************/
// ADOBE_IMPLEMENTATION_ATOMIC_PRIMITIVES_HPP
#endif

/******************************************************************************/
