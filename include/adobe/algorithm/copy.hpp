/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ALGORITHM_COPY_HPP
#define ADOBE_ALGORITHM_COPY_HPP

#include <adobe/config.hpp>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>
#include <boost/range/size.hpp>

#include <algorithm>
#include <iterator>

/**************************************************************************************************/

#include <adobe/implementation/algorithm_ranges.hpp>
#include <stlab/algorithm/copy.hpp>

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup copy copy
\ingroup mutating_algorithm

\see
    - [STL documentation for copy](https://www.boost.org/sgi/stl/copy.html)
    - [STL documentation for copy_n](https://www.boost.org/sgi/stl/copy_n.html)
    - [STL documentation for copy_backward](https://www.boost.org/sgi/stl/copy_backward.html)
*/
/**************************************************************************************************/

/*!
    \ingroup copy

    \brief copy implementation
*/
template <class InputRange, class OutputIterator>
[[deprecated("Use std::ranges::copy; adapt its result to the old return type if needed.")]]
inline OutputIterator copy(const InputRange& range, OutputIterator result) {
    return adobe::implementation::algorithm_ranges::copy(boost::begin(range), boost::end(range),
                                                         result);
}

/*!
    \ingroup copy

    \brief copy implementation
*/
template <class BidirectionalRange1, class BidirectionalIterator2>
[[deprecated("Use std::ranges::copy_backward; adapt its result to the old return type if needed.")]]
inline BidirectionalIterator2 copy_backward(BidirectionalRange1& range1,
                                            BidirectionalIterator2 result) {
    return adobe::implementation::algorithm_ranges::copy_backward(boost::begin(range1),
                                                                  boost::end(range1), result);
}

/*!
    \ingroup copy

    \brief copy implementation
*/
template <class BidirectionalRange1, class BidirectionalIterator2>
[[deprecated("Use std::ranges::copy_backward; adapt its result to the old return type if needed.")]]
inline BidirectionalIterator2 copy_backward(const BidirectionalRange1& range1,
                                            BidirectionalIterator2 result) {
    return adobe::implementation::algorithm_ranges::copy_backward(boost::begin(range1),
                                                                  boost::end(range1), result);
}

/**************************************************************************************************/
#ifndef ADOBE_NO_DOCUMENTATION
namespace implementation {

/**************************************************************************************************/
/*!
    \ingroup copy
    \brief taken from SGI STL.
*/
template <class InputIter, class Size, class OutputIter>
std::pair<InputIter, OutputIter> copy_n(InputIter first,
                                        Size count,
                                        OutputIter result,
                                        std::input_iterator_tag) {
    return adobe::implementation::algorithm_ranges::copy_n(first, count, result);
}

/*!
    \ingroup copy

    \brief copy implementation
*/
template <class RAIter, class Size, class OutputIter>
inline std::pair<RAIter, OutputIter> copy_n(RAIter first,
                                            Size count,
                                            OutputIter result,
                                            std::random_access_iterator_tag) {
    return adobe::implementation::algorithm_ranges::copy_n(first, count, result);
}

/**************************************************************************************************/

} // namespace implementation
#endif
/**************************************************************************************************/

/*!
    \ingroup copy

    \brief copy implementation
*/
template <class InputIter, class Size, class OutputIter>
[[deprecated("Use std::ranges::copy_n; its result has .in and .out members.")]]
inline std::pair<InputIter, OutputIter> copy_n(InputIter first, Size count, OutputIter result) {
    return adobe::implementation::algorithm_ranges::copy_n(first, count, result);
}

/**************************************************************************************************/

#ifndef ADOBE_NO_DOCUMENTATION
namespace implementation {

/**************************************************************************************************/
/*!
    \ingroup copy

    REVIST (sparent) : There is an assumption here that the difference types of the two ranges
   are
    the same.  We need a way to promote the smaller integral type to the larger.
*/
template <typename I, // I models RandomAccessIterator
          typename F>
// F models RandomAccessIterator
inline std::pair<I, F> copy_bounded(I first,
                                    I last,
                                    F result_first,
                                    F result_last,
                                    std::random_access_iterator_tag,
                                    std::random_access_iterator_tag) {
    return stlab::copy_bounded(first, last, result_first, result_last);
}

/*!
    \ingroup copy

    \brief copy implementation
*/
template <typename I, // I models InputIterator
          typename F>
// F models ForwardIterator
inline std::pair<I, F> copy_bounded(I first,
                                    I last,
                                    F result_first,
                                    F result_last,
                                    std::input_iterator_tag,
                                    std::forward_iterator_tag) {
    return stlab::copy_bounded(first, last, result_first, result_last);
}

/**************************************************************************************************/

} // namespace implementation
#endif

/**************************************************************************************************/
/*!
    \ingroup copy

    \brief copy implementation
*/
template <typename I, // I models InputIterator
          typename F>
[[deprecated("Use stlab::copy_bounded from stlab-algorithm.")]]
// F models ForwardIterator
inline std::pair<I, F> copy_bounded(I first, I last, F result_first, F result_last) {
    return stlab::copy_bounded(first, last, result_first, result_last);
}

/**************************************************************************************************/

/*!
    \ingroup copy

    \brief copy implementation
*/
template <typename I, // I models InputIterator
          typename O, // O models OutputIterator
          typename T>
[[deprecated("Use stlab::copy_sentinel from stlab-algorithm.")]]
// T == value_type(I)
inline std::pair<I, O> copy_sentinal(I f, O o, const T& x) {
    return stlab::copy_sentinel(f, o, x);
}

/**************************************************************************************************/

/*!
    \ingroup copy

    \brief copy implementation
*/
template <typename I, // I models InputIterator
          typename O>
[[deprecated("Use stlab::copy_sentinel from stlab-algorithm.")]]
// O models OutputIterator
inline std::pair<I, O> copy_sentinal(I f, O o) {
    return stlab::copy_sentinel(f, o);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
