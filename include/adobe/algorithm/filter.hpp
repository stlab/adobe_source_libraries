/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_FILTER_HPP
#define ADOBE_ALGORITHM_FILTER_HPP

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>
#include <stlab/algorithm/filter.hpp>

#include <functional>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup filter filter
\ingroup mutating_algorithm

Filter is similar to \c std::transform. The \c op function is passed an instance of an
[output_iterator](https://www.boost.org/sgi/stl/output_iterator.html) and can generate more than (or
fewer than) a single result.

The \c op function is called once for each item in the range <code>[first, last)</code>. The \c
result parameter is passed into the first call to \c op, the result of \c op is passed to subsequent
calls to \c op.

\see std::transform, std::remove

\requirements
    - \em I models [input_iterator](https://www.boost.org/sgi/stl/input_iterator.html).
    - \em O models [output_iterator](https://www.boost.org/sgi/stl/output_iterator.html).
    - \em F models \ref concept_convertible_to_function with signature O op(value_type(I), O)
    - <code>[first, last)</code> is a valid range.

\result
Result of last invocation of \c op or \c result if <code>[first, last)</code> is empty.

\complexity
Linear. Exactly <code>distance(first, last)</code> calls to \c op.
*/
/**************************************************************************************************/
/**************************************************************************************************/
/*!
    \ingroup filter

    \brief filter implementation
*/
template <typename I, // I models InputIterator
          typename O, // O models OutputIterator
          typename F>
// F is a function type of the form O F()(value_type(I), O)
[[deprecated("Use stlab::filter")]]
inline auto filter(I first, I last, O result, F op) -> O {
    return stlab::filter(first, last, result, op);
}

/*!
    \ingroup filter

    \brief filter implementation
*/
template <typename I, // I models InputRange
          typename O, // O models OutputIterator
          typename F>
// F is a function type of the form O F()(value_type(I), O)
[[deprecated("Use stlab::filter")]]
auto filter(I& source, O result, F op) -> O {
    return stlab::filter(boost::begin(source), boost::end(source), result, op);
}

/*!
    \ingroup filter

    \brief filter implementation
*/
template <typename I, // I models InputRange
          typename O, // O models OutputIterator
          typename F>
// F is a function type of the form O F()(value_type(I), O)
[[deprecated("Use stlab::filter")]]
auto filter(const I& source, O result, F op) -> O {
    return stlab::filter(boost::begin(source), boost::end(source), result, op);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
