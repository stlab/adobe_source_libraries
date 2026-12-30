/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_NUMERIC_HPP
#define ADOBE_NUMERIC_HPP

#include <adobe/config.hpp>
#include <stlab/algorithm/numeric.hpp>

#include <functional>
#include <iterator>
#include <numeric>

#include <boost/range.hpp>

namespace adobe {
/*!
\defgroup numeric Numeric Algorithms
\ingroup algorithm

\brief
Extends the C++ standard numeric algorithms with \ref concept_convertible_to_range and \ref
concept_convertible_to_function concepts.

\note
These extensions reside in the <code>adobe::</code> namespace, not the <code>std::</code> namespace.
*/

/*!
\defgroup max_adjacent_difference max_adjacent_difference
\ingroup numeric
 */

/**************************************************************************************************/

/*!
\ingroup max_adjacent_difference
*/
template <typename ForwardIterator>
[[deprecated("Use stlab::max_adjacent_difference from <stlab/algorithm/numeric.hpp>.")]]
auto max_adjacent_difference(ForwardIterator first, ForwardIterator last) -> ForwardIterator {
    return stlab::max_adjacent_difference(first, last);
}

/*!
\ingroup max_adjacent_difference
*/
template <typename ForwardRange>
[[deprecated("Use stlab::max_adjacent_difference from <stlab/algorithm/numeric.hpp>.")]]
inline auto max_adjacent_difference(ForwardRange& range) ->
    typename boost::range_iterator<ForwardRange>::type {
    return stlab::max_adjacent_difference(boost::begin(range), boost::end(range));
}

/*!
\ingroup max_adjacent_difference
*/
template <typename ForwardRange>
[[deprecated("Use stlab::max_adjacent_difference from <stlab/algorithm/numeric.hpp>.")]]
inline auto max_adjacent_difference(const ForwardRange& range) ->
    typename boost::range_const_iterator<ForwardRange>::type {
    return stlab::max_adjacent_difference(boost::begin(range), boost::end(range));
}

/**************************************************************************************************/

// standard calls using bind and range

/**************************************************************************************************/

/*!
\defgroup accumulate accumulate
\ingroup numeric
 */

/*!
\ingroup accumulate
\see
    [STL documentation for accumulate](https://www.boost.org/sgi/stl/accumulate.html)
*/
template <typename InputRange, typename T>
[[deprecated("Use std::accumulate.")]]
inline auto accumulate(const InputRange& range, T init) -> T {
    return std::accumulate(boost::begin(range), boost::end(range), init);
}

/*!
\ingroup accumulate
\see
    [STL documentation for accumulate](https://www.boost.org/sgi/stl/accumulate.html)
*/
template <typename InputIterator, typename T, typename BinaryOperation>
[[deprecated("Use std::accumulate.")]]
inline auto accumulate(InputIterator first, InputIterator last, T init, BinaryOperation binary_op)
    -> T {
    return std::accumulate(first, last, init,
                           std::bind(binary_op, std::placeholders::_1, std::placeholders::_2));
}

/*!
\ingroup accumulate
\see
    [STL documentation for accumulate](https://www.boost.org/sgi/stl/accumulate.html)
*/
template <typename InputRange, typename T, typename BinaryOperation>
[[deprecated("Use std::accumulate.")]]
inline auto accumulate(const InputRange& range, T init, BinaryOperation binary_op) -> T {
    return std::accumulate(boost::begin(range), boost::end(range), init,
                           std::bind(binary_op, std::placeholders::_1, std::placeholders::_2));
}

/*!
\defgroup inner_product inner_product
\ingroup numeric
 */

/*!
\ingroup inner_product
\see
    [Standard documentation for
std::inner_product](https://en.cppreference.com/w/cpp/algorithm/inner_product)
*/
template <typename InputRange, typename InputIterator, typename T>
[[deprecated("Use std::inner_product.")]]
inline auto inner_product(const InputRange& range, InputIterator first, T init) -> T {
    return std::inner_product(boost::begin(range), boost::end(range), first, init);
}

/*!
\ingroup inner_product
\see
    [Standard documentation for
std::inner_product](https://en.cppreference.com/w/cpp/algorithm/inner_product)
*/
template <typename InputIterator1,
          typename InputIterator2,
          typename T,
          typename BinaryOperation1,
          typename BinaryOperation2>
[[deprecated("Use std::inner_product.")]]
inline auto inner_product(InputIterator1 first1,
                          InputIterator1 last1,
                          InputIterator2 first2,
                          T init,
                          BinaryOperation1 binary_op1,
                          BinaryOperation2 binary_op2) -> T {
    return std::inner_product(first1, last1, first2, init,
                              std::bind(binary_op1, std::placeholders::_1, std::placeholders::_2),
                              std::bind(binary_op2, std::placeholders::_1, std::placeholders::_2));
}

/*!
\ingroup inner_product
\see
    [Standard documentation for
std::inner_product](https://en.cppreference.com/w/cpp/algorithm/inner_product)
*/
template <typename InputRange,
          typename InputIterator,
          typename T,
          typename BinaryOperation1,
          typename BinaryOperation2>
[[deprecated("Use std::inner_product.")]]
inline auto inner_product(const InputRange& range,
                          InputIterator first,
                          T init,
                          BinaryOperation1 binary_op1,
                          BinaryOperation2 binary_op2) -> T {
    return std::inner_product(boost::begin(range), boost::end(range), first, init,
                              std::bind(binary_op1, std::placeholders::_1, std::placeholders::_2),
                              std::bind(binary_op2, std::placeholders::_1, std::placeholders::_2));
}

/*!
\defgroup partial_sum partial_sum
\ingroup numeric
 */

/*!
\ingroup partial_sum
\see
    [STL documentation for partial_sum](https://www.boost.org/sgi/stl/partial_sum.html)
*/
template <typename InputRange, typename OutputIterator>
[[deprecated("Use std::partial_sum.")]]
inline auto partial_sum(const InputRange& range, OutputIterator result) -> OutputIterator {
    return std::partial_sum(boost::begin(range), boost::end(range), result);
}

/*!
\ingroup partial_sum
\see
    [STL documentation for partial_sum](https://www.boost.org/sgi/stl/partial_sum.html)
*/
template <typename InputIterator, typename OutputIterator, typename BinaryOperation>
[[deprecated("Use std::partial_sum.")]]
inline auto partial_sum(InputIterator first,
                        InputIterator last,
                        OutputIterator result,
                        BinaryOperation binary_op) -> OutputIterator {
    return std::partial_sum(first, last, result,
                            std::bind(binary_op, std::placeholders::_1, std::placeholders::_2));
}

/*!
\ingroup partial_sum
\see
    [STL documentation for partial_sum](https://www.boost.org/sgi/stl/partial_sum.html)
*/
template <typename InputRange, typename OutputIterator, typename BinaryOperation>
[[deprecated("Use std::partial_sum.")]]
inline auto partial_sum(const InputRange& range, OutputIterator result, BinaryOperation binary_op)
    -> OutputIterator {
    return std::partial_sum(boost::begin(range), boost::end(range), result,
                            std::bind(binary_op, std::placeholders::_1, std::placeholders::_2));
}

/*!
\defgroup adjacent_difference adjacent_difference
\ingroup numeric
 */
/*!
\ingroup adjacent_difference
\see
    [STL documentation for
adjacent_difference](https://www.boost.org/sgi/stl/adjacent_difference.html)
*/
template <typename InputRange, typename OutputIterator>
[[deprecated("Use std::adjacent_difference.")]]
inline auto adjacent_difference(const InputRange& range, OutputIterator result) -> OutputIterator {
    return std::adjacent_difference(boost::begin(range), boost::end(range), result);
}

/*!
\ingroup adjacent_difference
\see
    [STL documentation for
adjacent_difference](https://www.boost.org/sgi/stl/adjacent_difference.html)
*/
template <typename InputIterator, typename OutputIterator, typename BinaryOperation>
[[deprecated("Use std::adjacent_difference.")]]
inline auto adjacent_difference(InputIterator first,
                                InputIterator last,
                                OutputIterator result,
                                BinaryOperation binary_op) -> OutputIterator {
    return std::adjacent_difference(
        first, last, result, std::bind(binary_op, std::placeholders::_1, std::placeholders::_2));
}

/*!
\ingroup adjacent_difference
\see
    [STL documentation for
adjacent_difference](https://www.boost.org/sgi/stl/adjacent_difference.html)
*/
template <typename InputRange, typename OutputIterator, typename BinaryOperation>
[[deprecated("Use std::adjacent_difference.")]]
inline auto adjacent_difference(const InputRange& range,
                                OutputIterator result,
                                BinaryOperation binary_op) -> OutputIterator {
    return std::adjacent_difference(
        boost::begin(range), boost::end(range), result,
        std::bind(binary_op, std::placeholders::_1, std::placeholders::_2));
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
