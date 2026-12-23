/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/

#ifndef ADOBE_ALGORITHM_SELECTION_HPP
#define ADOBE_ALGORITHM_SELECTION_HPP

#include <adobe/config.hpp>

#include <functional>
#include <iterator>
#include <ranges>
#include <utility>

#include <boost/next_prior.hpp>
#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>
#include <boost/range/iterator.hpp>
#include <boost/range/size_type.hpp>

#include <stlab/algorithm/selection_algorithms.hpp>

namespace adobe {

/// \defgroup selection_algorithms selection
/// \ingroup algorithm
/// Deprecated compatibility adapters for stlab's boundary-selection algorithms.
///
/// Boundaries are strictly ordered toggles. The stlab counterparts document
/// preconditions, complexity, and shared examples; these adapters preserve those
/// contracts and legacy return types. Boost iterator-pair data ranges remain supported.
namespace selection_algorithm_detail {

/// Converts a legacy Boolean initial state to the canonical state type.
constexpr stlab::selection_state state(bool selected) {
    return selected ? stlab::selection_state::selected : stlab::selection_state::unselected;
}

/// A borrowed boundary range retaining the state before its first boundary.
template <class Range>
struct boundary_selection {
    Range boundaries;
    bool initial;

    /// Borrows the first boundary.
    auto begin() const { return boundaries.begin(); }
    /// Borrows the end sentinel.
    auto end() const { return boundaries.end(); }
    /// Returns the state preceding every boundary.
    bool start_selected() const { return initial; }
};

/// Borrows a Boost-compatible boundary range and associates its initial state.
template <class Range>
auto boundary_view(const Range& range, bool initial) {
    return boundary_selection{std::ranges::subrange(boost::begin(range), boost::end(range)),
                              initial};
}

} // namespace selection_algorithm_detail

/// \addtogroup selection_algorithms
/// @{

/// Appends remaining Boolean transitions without comparing their coordinates.
/// The legacy strictly ordered input and non-overlapping output requirements apply; O(B)
/// operations.
template <typename S, typename O, typename P>
[[deprecated("Use stlab::selection_combine with an empty second boundary range")]]
inline O selection_operation_remainder(
    S first, S last, O output, bool this_inside, bool other_inside, P pred) {
    bool previous = std::invoke(pred, this_inside, other_inside);
    for (; first != last; ++first) {
        this_inside = !this_inside;
        const bool current = std::invoke(pred, this_inside, other_inside);
        if (previous != current) {
            *output = *first;
            ++output;
        }
        previous = current;
    }
    return output;
}

/// Returns Boolean exclusive-or. Example: two nonzero integer operands produce false.
template <typename C1, typename C2 = C1>
struct [[deprecated("Use a lambda comparing Boolean values with !=")]] logical_xor {
    /// Returns whether the Boolean values differ.
    bool operator()(const C1& x, const C2& y) const { return bool(x) != bool(y); }
};

/// Appends combined transitions; stlab::selection_combine's contract applies.
template <typename S1, typename S2, typename O, typename P, typename C>
[[deprecated("Use stlab::selection_combine(...).out with selection_state arguments")]]
O selection_operation(S1 first1,
                      S1 last1,
                      S2 first2,
                      S2 last2,
                      O output,
                      bool inside1,
                      bool inside2,
                      P pred,
                      C comp) {
    return stlab::selection_combine(first1, last1, first2, last2, std::move(output),
                                    selection_algorithm_detail::state(inside1),
                                    selection_algorithm_detail::state(inside2), std::move(pred),
                                    std::move(comp))
        .out;
}

/// Appends union transitions; stlab::selection_union's contract applies.
template <typename S1, typename S2, typename O, typename C>
[[deprecated("Use stlab::selection_union")]]
inline O selection_union(S1 first1,
                         S1 last1,
                         S2 first2,
                         S2 last2,
                         O output,
                         C comp,
                         bool inside1 = false,
                         bool inside2 = false) {
    return stlab::selection_union(first1, last1, first2, last2, std::move(output), std::move(comp),
                                  selection_algorithm_detail::state(inside1),
                                  selection_algorithm_detail::state(inside2));
}

/// Appends intersection transitions; stlab::selection_intersection's contract applies.
template <typename S1, typename S2, typename O, typename C>
[[deprecated("Use stlab::selection_intersection")]]
inline O selection_intersection(S1 first1,
                                S1 last1,
                                S2 first2,
                                S2 last2,
                                O output,
                                C comp,
                                bool inside1 = false,
                                bool inside2 = false) {
    return stlab::selection_intersection(
        first1, last1, first2, last2, std::move(output), std::move(comp),
        selection_algorithm_detail::state(inside1), selection_algorithm_detail::state(inside2));
}

/// Appends difference transitions; stlab::selection_difference's contract applies.
template <typename S1, typename S2, typename O, typename C>
[[deprecated("Use stlab::selection_difference")]]
inline O selection_difference(S1 first1,
                              S1 last1,
                              S2 first2,
                              S2 last2,
                              O output,
                              C comp,
                              bool inside1 = false,
                              bool inside2 = false) {
    return stlab::selection_difference(first1, last1, first2, last2, std::move(output),
                                       std::move(comp), selection_algorithm_detail::state(inside1),
                                       selection_algorithm_detail::state(inside2));
}

/// Appends exclusive-or transitions; stlab::selection_symmetric_difference's contract applies.
template <typename S1, typename S2, typename O, typename C>
[[deprecated("Use stlab::selection_symmetric_difference")]]
inline O selection_symmetric_difference(S1 first1,
                                        S1 last1,
                                        S2 first2,
                                        S2 last2,
                                        O output,
                                        C comp,
                                        bool inside1 = false,
                                        bool inside2 = false) {
    return stlab::selection_symmetric_difference(
        first1, last1, first2, last2, std::move(output), std::move(comp),
        selection_algorithm_detail::state(inside1), selection_algorithm_detail::state(inside2));
}

/// Tests interval inclusion; stlab::selection_includes's contract applies.
template <typename S1, typename S2, typename C>
[[deprecated("Use stlab::selection_includes")]]
inline bool selection_includes(
    S1 first1, S1 last1, S2 first2, S2 last2, C comp, bool inside1 = false, bool inside2 = false) {
    return stlab::selection_includes(first1, last1, first2, last2, std::move(comp),
                                     selection_algorithm_detail::state(inside1),
                                     selection_algorithm_detail::state(inside2));
}

/// Returns an independent intersection; stlab::selection_intersection's contract applies.
template <typename Selection1, typename Selection2>
[[deprecated("Use stlab::selection_intersection")]]
Selection1 selection_intersection(const Selection1& x, const Selection2& y) {
    return stlab::selection_intersection(x, y);
}

/// Returns an independent union; stlab::selection_union's contract applies.
template <typename Selection1, typename Selection2>
[[deprecated("Use stlab::selection_union")]]
Selection1 selection_union(const Selection1& x, const Selection2& y) {
    return stlab::selection_union(x, y);
}

/// Returns an independent difference; stlab::selection_difference's contract applies.
template <typename Selection1, typename Selection2>
[[deprecated("Use stlab::selection_difference")]]
Selection1 selection_difference(const Selection1& x, const Selection2& y) {
    return stlab::selection_difference(x, y);
}

/// Returns an independent exclusive-or; stlab::selection_symmetric_difference's contract applies.
template <typename Selection1, typename Selection2>
[[deprecated("Use stlab::selection_symmetric_difference")]]
Selection1 selection_symmetric_difference(const Selection1& x, const Selection2& y) {
    return stlab::selection_symmetric_difference(x, y);
}

/// Tests interval inclusion; stlab::selection_includes's contract applies.
template <typename Selection1, typename Selection2>
[[deprecated("Use stlab::selection_includes")]]
bool selection_includes(const Selection1& x, const Selection2& y) {
    return stlab::selection_includes(
        selection_algorithm_detail::boundary_view(x, x.start_selected()),
        selection_algorithm_detail::boundary_view(y, y.start_selected()));
}

/// Toggles the initial state by calling x.invert(); its member contract applies.
/// Example: invert an initially empty selection to select every position.
template <typename Selection>
[[deprecated("Use selection.invert()")]]
inline void invert(Selection& x) {
    x.invert();
}

/// Returns x.start_selected(); its member contract applies.
/// Example: an inverted empty selection starts selected.
template <typename Selection>
[[deprecated("Use selection.start_selected()")]]
inline bool start_selected(const Selection& x) {
    return x.start_selected();
}

/// Returns the number of boundaries via x.size(); its member contract applies.
/// Example: boundaries {1,3} have size 2.
template <typename Selection>
[[deprecated("Use selection.size()")]]
inline typename boost::range_size<Selection>::type size(const Selection& x) {
    return x.size();
}

/// Counts selected elements; stlab::selection_size's contract applies.
template <typename Selection, typename ForwardRange>
[[deprecated("Use stlab::selection_size")]]
typename boost::range_size<Selection>::type size(const Selection& x, const ForwardRange& range) {
    return static_cast<typename boost::range_size<Selection>::type>(
        stlab::selection_size(selection_algorithm_detail::boundary_view(x, x.start_selected()),
                              std::ranges::subrange(boost::begin(range), boost::end(range))));
}

/// Tests the selected state at index; stlab::selection_contains's contract applies.
template <typename Selection>
[[deprecated("Use stlab::selection_contains")]]
bool is_selected(const Selection& x, typename Selection::value_type index) {
    return stlab::selection_contains(
        selection_algorithm_detail::boundary_view(x, x.start_selected()), index);
}

/// Copies selected elements; stlab::selection_copy's contract applies.
template <typename Selection, typename ForwardRange, typename OutputIterator>
[[deprecated("Use stlab::selection_copy")]]
OutputIterator selection_copy(const Selection& x,
                              const ForwardRange& range,
                              OutputIterator output) {
    return stlab::selection_copy(selection_algorithm_detail::boundary_view(x, x.start_selected()),
                                 std::ranges::subrange(boost::begin(range), boost::end(range)),
                                 std::move(output));
}

/// Copies both subsequences; stlab::selection_partition_copy's contract applies.
template <typename Selection, typename ForwardRange, typename O1, typename O2>
[[deprecated("Use stlab::selection_partition_copy")]]
std::pair<O1, O2> selection_partition_copy(const Selection& selection,
                                           ForwardRange& range,
                                           O1 false_output,
                                           O2 true_output) {
    return stlab::selection_partition_copy(
        selection_algorithm_detail::boundary_view(selection, selection.start_selected()),
        std::ranges::subrange(boost::begin(range), boost::end(range)), std::move(false_output),
        std::move(true_output));
}

/// Returns proc after selected-element visits; stlab::selection_for_each's contract applies.
template <typename Selection, typename ForwardRange, typename UnaryFunction>
[[deprecated("Use stlab::selection_for_each")]]
UnaryFunction selection_foreach(const Selection& x, const ForwardRange& range, UnaryFunction proc) {
    return stlab::selection_for_each(
        selection_algorithm_detail::boundary_view(x, x.start_selected()),
        std::ranges::subrange(boost::begin(range), boost::end(range)), std::move(proc));
}

/// Locates a boundary; stlab::selection_lower_bound's contract applies.
/// The legacy dispatch tag does not change the result.
template <typename Selection>
[[deprecated("Use stlab::selection_lower_bound without a dispatch tag")]]
inline std::pair<typename boost::range_const_iterator<Selection>::type,
                 typename boost::range_size<
                     Selection>::type> selection_find_boundary(const Selection& selection,
                                                               typename Selection::size_type p,
                                                               std::random_access_iterator_tag) {
    auto boundaries = selection_algorithm_detail::boundary_view(selection, false);
    return stlab::selection_lower_bound(boundaries, p);
}

/// Locates a boundary; stlab::selection_lower_bound's contract applies.
/// The legacy dispatch tag does not change the result.
template <typename Selection>
[[deprecated("Use stlab::selection_lower_bound without a dispatch tag")]]
std::pair<typename boost::range_const_iterator<Selection>::type,
          typename boost::range_size<
              Selection>::type> selection_find_boundary(const Selection& selection,
                                                        typename Selection::size_type p,
                                                        std::forward_iterator_tag) {
    auto boundaries = selection_algorithm_detail::boundary_view(selection, false);
    return stlab::selection_lower_bound(boundaries, p);
}

/// Locates a boundary; stlab::selection_lower_bound's contract applies.
template <typename Selection>
[[deprecated("Use stlab::selection_lower_bound")]]
inline std::pair<typename boost::range_const_iterator<Selection>::type,
                 typename boost::range_size<
                     Selection>::type> selection_find_boundary(const Selection& selection,
                                                               typename Selection::size_type p) {
    auto boundaries = selection_algorithm_detail::boundary_view(selection, false);
    return stlab::selection_lower_bound(boundaries, p);
}

/// Stable-partitions a subrange; stlab::selection_stable_partition's iterator contract applies.
template <typename SelectionIterator, typename RangeIterator>
[[deprecated("Use stlab::selection_stable_partition")]]
RangeIterator selection_stable_partition(SelectionIterator selection_first,
                                         SelectionIterator selection_last,
                                         RangeIterator first,
                                         RangeIterator range_first,
                                         RangeIterator range_last,
                                         std::size_t boundary_count = 0) {
    return stlab::selection_stable_partition(selection_first, selection_last, first, range_first,
                                             range_last, boundary_count);
}

/// Stable-partitions unselected-first; stlab::selection_stable_partition's contract applies.
template <typename Selection, typename ForwardRange>
[[deprecated("Use stlab::selection_stable_partition")]]
inline typename boost::range_iterator<ForwardRange>::type selection_stable_partition(
    const Selection& selection, ForwardRange& range) {
    return stlab::selection_stable_partition(
        selection_algorithm_detail::boundary_view(selection, selection.start_selected()),
        std::ranges::subrange(boost::begin(range), boost::end(range)));
}

/// Moves selected elements to p; stlab::selection_gather's contract applies.
/// prior_boundary_count supplies additional toggles before selection.start_selected().
template <typename Selection, typename ForwardRange>
[[deprecated("Use stlab::selection_gather")]]
std::pair<typename boost::range_iterator<ForwardRange>::type,
          typename boost::range_iterator<ForwardRange>::
              type> selection_stable_partition_about(const Selection& selection,
                                                     ForwardRange& range,
                                                     std::size_t p,
                                                     typename boost::range_size<Selection>::type
                                                         prior_boundary_count = 0) {
    return stlab::selection_gather(
        std::ranges::subrange(boost::begin(selection), boost::end(selection)),
        std::ranges::subrange(boost::begin(range), boost::end(range)), p,
        selection_algorithm_detail::state(bool(selection.start_selected()) !=
                                          (prior_boundary_count % 2 != 0)));
}

/// Finds a consecutive run's end and first missing value in O(K) increments.
/// Input values are strictly increasing and successors are representable.
/// Example: {1,2,4} starting at 1 returns the position of 4 and missing value 3.
template <typename I, typename N>
[[deprecated("Use stlab::selection_from_indices when constructing boundaries")]]
std::pair<I, N> find_sequence_end(I first, I last, N n) {
    for (; first != last && *first == n; ++first)
        ++n;
    return {first, n};
}

/// Appends index-set boundaries; stlab::selection_from_indices's iterator contract applies.
/// The legacy overload discards the advanced output iterator.
template <typename I, typename O>
[[deprecated("Use stlab::selection_from_indices")]]
void index_set_to_selection(I first, I last, O output) {
    stlab::selection_from_indices(first, last, std::move(output));
}

/// Returns index-set boundaries in a default-constructed Selection.
/// stlab::selection_from_indices's iterator contract applies; O(N) time/result storage.
/// Unlike the state-bearing stlab range overload, Selection may be an ordinary vector.
template <typename Selection, typename ForwardRange>
[[deprecated("Use stlab::selection_from_indices with an output iterator")]]
Selection index_set_to_selection(const ForwardRange& index_set) {
    Selection result;
    stlab::selection_from_indices(boost::begin(index_set), boost::end(index_set),
                                  std::back_inserter(result));
    return result;
}

/// Appends selected indices; stlab::selection_to_indices's contract applies.
template <typename Selection, typename OutputIterator>
[[deprecated("Use stlab::selection_to_indices")]]
OutputIterator selection_to_index_set(const Selection& selection,
                                      typename boost::range_size<Selection>::type max_index,
                                      OutputIterator output) {
    return stlab::selection_to_indices(
        selection_algorithm_detail::boundary_view(selection, selection.start_selected()), max_index,
        std::move(output));
}

/// @}

} // namespace adobe

#endif
