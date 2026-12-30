/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_HEAP_HPP
#define ADOBE_ALGORITHM_HEAP_HPP

#include <adobe/config.hpp>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>

#include <algorithm>
#include <functional>

/**************************************************************************************************/

#include <adobe/implementation/algorithm_ranges.hpp>

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup heap heap operations
\ingroup sorting

\see
    - [STL documentation for push_heap](https://www.boost.org/sgi/stl/push_heap.html)
    - [STL documentation for pop_heap](https://www.boost.org/sgi/stl/pop_heap.html)
    - [STL documentation for make_heap](https://www.boost.org/sgi/stl/make_heap.html)
    - [STL documentation for sort_heap](https://www.boost.org/sgi/stl/sort_heap.html)
*/
/**************************************************************************************************/
/*!
    \ingroup heap

    \brief heap implementation
*/
template <class RandomAccessRange>
[[deprecated("Use std::ranges::push_heap; adapt its result to the old return type if needed.")]]
inline void push_heap(RandomAccessRange& range) {
    return adobe::implementation::algorithm_ranges::push_heap(boost::begin(range),
                                                              boost::end(range));
}

/*!
    \ingroup heap

    \brief heap implementation
*/
template <class RandomAccessIterator, class Compare>
[[deprecated("Use std::ranges::push_heap; adapt its result to the old return type if needed.")]]
inline void push_heap(RandomAccessIterator first, RandomAccessIterator last, Compare comp) {
    return adobe::implementation::algorithm_ranges::push_heap(
        first, last, std::bind(comp, std::placeholders::_1, std::placeholders::_2));
}

/*!
    \ingroup heap

    \brief heap implementation
*/
template <class RandomAccessRange, class Compare>
[[deprecated("Use std::ranges::push_heap; adapt its result to the old return type if needed.")]]
inline void push_heap(RandomAccessRange& range, Compare comp) {
    return adobe::implementation::algorithm_ranges::push_heap(boost::begin(range),
                                                              boost::end(range), comp);
}

/*!
    \ingroup heap

    \brief heap implementation
*/
template <class RandomAccessRange>
[[deprecated("Use std::ranges::pop_heap; adapt its result to the old return type if needed.")]]
inline void pop_heap(RandomAccessRange& range) {
    return adobe::implementation::algorithm_ranges::pop_heap(boost::begin(range),
                                                             boost::end(range));
}

/*!
    \ingroup heap

    \brief heap implementation
*/
template <class RandomAccessIterator, class Compare>
[[deprecated("Use std::ranges::pop_heap; adapt its result to the old return type if needed.")]]
inline void pop_heap(RandomAccessIterator first, RandomAccessIterator last, Compare comp) {
    return adobe::implementation::algorithm_ranges::pop_heap(
        first, last, std::bind(comp, std::placeholders::_1, std::placeholders::_2));
}

/*!
    \ingroup heap

    \brief heap implementation
*/
template <class RandomAccessRange, class Compare>
[[deprecated("Use std::ranges::pop_heap; adapt its result to the old return type if needed.")]]
inline void pop_heap(RandomAccessRange& range, Compare comp) {
    return adobe::implementation::algorithm_ranges::pop_heap(boost::begin(range), boost::end(range),
                                                             comp);
}

/*!
    \ingroup heap

    \brief heap implementation
*/
template <class RandomAccessRange>
[[deprecated("Use std::ranges::make_heap; adapt its result to the old return type if needed.")]]
inline void make_heap(RandomAccessRange& range) {
    return adobe::implementation::algorithm_ranges::make_heap(boost::begin(range),
                                                              boost::end(range));
}

/*!
    \ingroup heap

    \brief heap implementation
*/
template <class RandomAccessIterator, class Compare>
[[deprecated("Use std::ranges::make_heap; adapt its result to the old return type if needed.")]]
inline void make_heap(RandomAccessIterator first, RandomAccessIterator last, Compare comp) {
    return adobe::implementation::algorithm_ranges::make_heap(
        first, last, std::bind(comp, std::placeholders::_1, std::placeholders::_2));
}

/*!
    \ingroup heap

    \brief heap implementation
*/
template <class RandomAccessRange, class Compare>
[[deprecated("Use std::ranges::make_heap; adapt its result to the old return type if needed.")]]
inline void make_heap(RandomAccessRange& range, Compare comp) {
    return adobe::implementation::algorithm_ranges::make_heap(boost::begin(range),
                                                              boost::end(range), comp);
}

/*!
    \ingroup heap

    \brief heap implementation
*/
template <class RandomAccessRange>
[[deprecated("Use std::ranges::sort_heap; adapt its result to the old return type if needed.")]]
inline void sort_heap(RandomAccessRange& range) {
    return adobe::implementation::algorithm_ranges::sort_heap(boost::begin(range),
                                                              boost::end(range));
}

/*!
    \ingroup heap

    \brief heap implementation
*/
template <class RandomAccessIterator, class Compare>
[[deprecated("Use std::ranges::sort_heap; adapt its result to the old return type if needed.")]]
inline void sort_heap(RandomAccessIterator first, RandomAccessIterator last, Compare comp) {
    return adobe::implementation::algorithm_ranges::sort_heap(
        first, last, std::bind(comp, std::placeholders::_1, std::placeholders::_2));
}

/*!
    \ingroup heap

    \brief heap implementation
*/
template <class RandomAccessRange, class Compare>
[[deprecated("Use std::ranges::sort_heap; adapt its result to the old return type if needed.")]]
inline void sort_heap(RandomAccessRange& range, Compare comp) {
    return adobe::implementation::algorithm_ranges::sort_heap(boost::begin(range),
                                                              boost::end(range), comp);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
