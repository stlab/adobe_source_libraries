/*
    Copyright 2024 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_APPEND_HPP
#define ADOBE_ALGORITHM_APPEND_HPP

#include <iterator>

/**************************************************************************************************/

#include <adobe/implementation/algorithm_ranges.hpp>
#include <stlab/algorithm/append.hpp>

namespace adobe {

/**************************************************************************************************/

/// Insert the elements  of _input_range_ `r` at the end of the _sequence container_ `c`,
/// returning the position corresponding to the incoming `end` of `c`.
template <class T, class R>
[[deprecated("Use stlab::append from stlab-algorithm.")]]
inline auto append(T& c, const R& r) {
    return stlab::append(c, r);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif
