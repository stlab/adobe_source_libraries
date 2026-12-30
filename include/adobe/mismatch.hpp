/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_MISMATCH_HPP
#define ADOBE_MISMATCH_HPP

#include <adobe/config.hpp>

#include <algorithm>
#include <iterator>
#include <ranges>
#include <utility>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

namespace implementation {

/**************************************************************************************************/

template <typename C1, // Category of I1
          typename C2> // Category of I2
struct mismatch_t;

/**************************************************************************************************/

} // namespace implementation

/**************************************************************************************************/

/*
    REVISIT (sparent) : With mismatch_n() we are throwing away the resulting value of n - this is
    only because it complciates using it in the implementation of mismatch() but I'm not
    convinced that the interface to mismatch() is correct either.
*/

template <typename I1, // I1 models InputIterator
          typename I2, // I2 models InputIterator
          typename N>
[[deprecated("Use std::ranges::mismatch with a counted first range.")]]
auto mismatch_n(I1 first1, I2 first2, N n) -> std::pair<I1, I2> {
    auto first = std::counted_iterator(first1, static_cast<std::iter_difference_t<I1>>(n));
    auto result =
        std::ranges::mismatch(first, std::default_sentinel, first2, std::unreachable_sentinel);
    return {result.in1.base(), result.in2};
}

template <typename I1, // I1 models InputIterator
          typename I2>
[[deprecated("Use std::ranges::mismatch; adapt its result to a pair if needed.")]]
auto mismatch(I1 first1, I1 last1, I2 first2, I2 last2) -> std::pair<I1, I2> {
    return implementation::mismatch_t<typename std::iterator_traits<I1>::iterator_category,
                                      typename std::iterator_traits<I2>::iterator_category>()(
        first1, last1, first2, last2);
}

/**************************************************************************************************/

namespace implementation {

/**************************************************************************************************/

template <typename C1, // Category of I1
          typename C2> // Category of I2
struct mismatch_t {
    template <typename I1, // I1 models InputIterator
              typename I2>
    // I2 models InputIterator
    auto operator()(I1 first1, I1 last1, I2 first2, I2 last2) const -> std::pair<I1, I2> {
        auto result = std::ranges::mismatch(first1, last1, first2, last2);
        return {result.in1, result.in2};
    }
};

template <>
struct mismatch_t<std::random_access_iterator_tag, std::random_access_iterator_tag> {
    template <typename I1, // I1 models RandomAccessIterator
              typename I2>
    // I2 models RandomAccessIterator
    auto operator()(I1 first1, I1 last1, I2 first2, I2 last2) const -> std::pair<I1, I2> {
        auto result = std::ranges::mismatch(first1, last1, first2, last2);
        return {result.in1, result.in2};
    }
};

/**************************************************************************************************/

} // namespace implementation

} // namespace adobe

/**************************************************************************************************/

#endif
// ADOBE_MISMATCH_HPP

/**************************************************************************************************/
