/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_REDUCE_HPP
#define ADOBE_ALGORITHM_REDUCE_HPP

#include <adobe/config.hpp>
#include <stlab/algorithm/reduce.hpp>
#include <utility>

#include <adobe/algorithm/find.hpp>
#include <adobe/algorithm/identity_element.hpp>
#include <adobe/algorithm/other_of.hpp>
#include <adobe/functional.hpp>
#include <adobe/iterator/type_functions.hpp>

#include <iterator>
#include <vector>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/
/*!
    \defgroup reduce reduce
    \ingroup numeric
*/
/**************************************************************************************************/
/*!
    \ingroup reduce

    \brief reduce implementation
*/
template <typename I,  // I models InputIterator
          typename Op> // Op model BinaryOperation
[[deprecated("Use stlab::reduce_nonzeros")]]
auto reduce_nonzeros(I f, I l, Op op, ADOBE_VALUE_TYPE(I) z = adobe::identity_element<Op>()()) ->
    typename std::iterator_traits<I>::value_type {
    return stlab::reduce_nonzeros(f, l, op, z);
}

/**************************************************************************************************/
/*!
    \ingroup reduce

    \brief reduce implementation
*/
template <typename I,  // I models Forward Iterator
          typename Op> // Op models Binary Operation
[[deprecated("Use stlab::add_to_counter")]]
auto add_to_counter(
    I f, I l, Op op, ADOBE_VALUE_TYPE(I) x, ADOBE_VALUE_TYPE(I) z = adobe::identity_element<Op>()())
    -> typename std::iterator_traits<I>::value_type {
    return stlab::add_to_counter(f, l, op, x, z);
}

/**************************************************************************************************/
/*!
    \ingroup reduce

    \brief reduce implementation
*/
template <typename I,  // I models InputIterator
          typename Op> // Op models BinaryOperation
[[deprecated("Use stlab::reduce_balanced")]]
auto reduce_balanced(I f, I l, Op op, ADOBE_VALUE_TYPE(I) z = adobe::identity_element<Op>()()) ->
    typename std::iterator_traits<I>::value_type {
    return stlab::reduce_balanced(std::move(f), std::move(l), std::move(op), std::move(z));
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
