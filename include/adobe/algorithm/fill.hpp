/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_FILL_HPP
#define ADOBE_ALGORITHM_FILL_HPP

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>

#include <algorithm>

/**************************************************************************************************/

#include <adobe/implementation/algorithm_ranges.hpp>

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup fill fill
\ingroup mutating_algorithm

\see
    - [STL documentation for fill](https://www.boost.org/sgi/stl/fill.html)
*/
/**************************************************************************************************/
/*!
    \ingroup fill

    \brief fill implementation
*/
template <class ForwardRange, class T>
[[deprecated("Use std::ranges::fill; adapt its result to the old return type if needed.")]]
inline void fill(ForwardRange& range, const T& value) {
    adobe::implementation::algorithm_ranges::fill(boost::begin(range), boost::end(range), value);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
