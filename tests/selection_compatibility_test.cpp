/*
    Copyright 2026 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/

#include <adobe/algorithm/selection_algorithms.hpp>
#include <adobe/functional/operator.hpp>
#include <adobe/selection.hpp>
#include <stlab/algorithm/selection_algorithms.hpp>

#include <doctest/doctest.h>

#include <array>
#include <cstddef>
#include <forward_list>
#include <functional>
#include <iterator>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace {

/// Accumulates selected values in invocation order.
struct selection_accumulator {
    std::vector<int> values;
    /// Appends a value in amortized constant time.
    void operator()(int value) { values.push_back(value); }
};

/// Counts increments across copies of a forward iterator over boundary values.
struct counted_boundary_iterator {
    using iterator_category = std::forward_iterator_tag;
    using value_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using pointer = const value_type*;
    using reference = const value_type&;

    pointer position{};
    std::size_t* increments{};

    /// Borrows the current boundary.
    auto operator*() const -> reference { return *position; }
    /// Advances one boundary and records that increment.
    auto operator++() -> counted_boundary_iterator& {
        ++position;
        ++*increments;
        return *this;
    }
    /// Advances one boundary and returns the previous iterator.
    auto operator++(int) -> counted_boundary_iterator {
        auto copy = *this;
        ++*this;
        return copy;
    }
    friend auto operator==(const counted_boundary_iterator&, const counted_boundary_iterator&)
        -> bool = default;
};

/// Borrows a boundary sequence as an unsized forward range.
struct counted_boundaries {
    using size_type = std::size_t;
    using iterator = counted_boundary_iterator;
    using const_iterator = iterator;

    const_iterator first;
    const_iterator last;

    /// Returns the first boundary iterator.
    [[nodiscard]] auto begin() const -> const_iterator { return first; }
    /// Returns the end iterator.
    [[nodiscard]] auto end() const -> const_iterator { return last; }
};

/// An initially unselected fixture with two boundary offsets.
template <class Offset>
struct boundary_selection : std::array<Offset, 2> {
    /// Returns the state before the first boundary.
    [[nodiscard]] auto start_selected() const -> bool { return false; }
};

} // namespace

TEST_CASE("selection compatibility advances pointer outputs over Boost pair ranges") {
    std::forward_list<int> values{0, 1, 2, 3, 4, 5};
    auto range = std::make_pair(values.begin(), values.end());
    std::array<std::size_t, 4> boundaries{1, 3, 4, 5};
    adobe::selection_t selected(boundaries.begin(), boundaries.end());
    std::array<int, 6> yes{};
    std::array<int, 6> no{};
    auto [false_end, true_end] =
        adobe::selection_partition_copy(selected, range, no.data(), yes.data());
    CHECK(false_end == no.data() + 3);
    CHECK(true_end == yes.data() + 3);
    CHECK(std::vector<int>(no.data(), no.data() + 3) == std::vector<int>{0, 3, 5});
    CHECK(std::vector<int>(yes.data(), yes.data() + 3) == std::vector<int>{1, 2, 4});
    CHECK(adobe::selection_copy(selected, range, yes.data()) == yes.data() + 3);
    CHECK(adobe::size(selected, range) == 3);
    auto proc = adobe::selection_foreach(selected, range, selection_accumulator{});
    CHECK(proc.values == std::vector<int>{1, 2, 4});
}

TEST_CASE("selection compatibility retains dispatch tags and member adapters") {
    std::array<std::size_t, 2> boundaries{1, 3};
    adobe::selection_t selected(boundaries.begin(), boundaries.end());
    CHECK(adobe::size(selected) == 2);
    CHECK_FALSE(adobe::start_selected(selected));
    CHECK(adobe::is_selected(selected, 1));
    CHECK_FALSE(adobe::is_selected(selected, 3));
    const auto expected = std::make_pair(std::next(selected.begin()), std::size_t{1});
    CHECK(adobe::selection_find_boundary(selected, 3) == expected);
    CHECK(adobe::selection_find_boundary(selected, 3, std::forward_iterator_tag{}) == expected);
    CHECK(adobe::selection_find_boundary(selected, 3, std::random_access_iterator_tag{}) ==
          expected);
    // Boundary lookup does not require the range itself to carry selection state.
    CHECK(adobe::selection_find_boundary(boundaries, 3).first == boundaries.begin() + 1);
    adobe::invert(selected);
    CHECK(adobe::start_selected(selected));
    CHECK_FALSE(adobe::is_selected(selected, 1));
    CHECK(adobe::logical_xor<bool>{}(true, false));
}

TEST_CASE("selection compatibility searches only the needed forward boundary prefix") {
    const std::array<std::size_t, 8> values{1, 3, 4, 7, 9, 11, 13, 15};
    std::size_t increments = 0;
    const counted_boundaries boundaries{
        .first = {.position = values.data(), .increments = &increments},
        .last = {.position = values.data() + values.size(), .increments = &increments}};
    const auto expected = std::pair{
        counted_boundary_iterator{.position = values.data() + 1, .increments = &increments},
        std::size_t{1}};

    CHECK(adobe::selection_find_boundary(boundaries, 3) == expected);
    CHECK(increments == 1);
    increments = 0;
    CHECK(adobe::selection_find_boundary(boundaries, 3, std::forward_iterator_tag{}) == expected);
    CHECK(increments == 1);
    increments = 0;
    CHECK(adobe::selection_find_boundary(boundaries, 3, std::random_access_iterator_tag{}) ==
          expected);
    CHECK(increments == 1);
    CHECK(adobe::selection_find_boundary(boundaries, 16) ==
          std::pair{boundaries.end(), values.size()});
}

TEST_CASE("selection compatibility retains every iterator Boolean operation") {
    std::array a{1, 3};
    std::array b{2, 4};
    std::array<int, 4> result{};
    auto end = adobe::selection_union(a.begin(), a.end(), b.begin(), b.end(), result.begin(),
                                      std::less<int>{});
    CHECK(std::vector<int>(result.begin(), end) == std::vector<int>{1, 4});
    end = adobe::selection_intersection(a.begin(), a.end(), b.begin(), b.end(), result.begin(),
                                        std::less<int>{});
    CHECK(std::vector<int>(result.begin(), end) == std::vector<int>{2, 3});
    end = adobe::selection_difference(a.begin(), a.end(), b.begin(), b.end(), result.begin(),
                                      std::less<int>{});
    CHECK(std::vector<int>(result.begin(), end) == std::vector<int>{1, 2});
    end = adobe::selection_symmetric_difference(a.begin(), a.end(), b.begin(), b.end(),
                                                result.begin(), std::less<int>{});
    CHECK(std::vector<int>(result.begin(), end) == std::vector<int>{1, 2, 3, 4});
    CHECK_FALSE(
        adobe::selection_includes(a.begin(), a.end(), b.begin(), b.end(), std::less<int>{}));
    std::array<int, 0> empty{};
    auto difference = [](bool left, bool right) -> bool { return left && !right; };
    end = adobe::selection_operation(empty.begin(), empty.end(), b.begin(), b.end(), result.begin(),
                                     true, false, difference, std::less<int>{});
    CHECK(std::vector<int>(result.begin(), end) == std::vector<int>{2, 4});
    end = adobe::selection_operation_remainder(b.begin(), b.end(), result.begin(), false, false,
                                               difference);
    CHECK(std::vector<int>(result.begin(), end) == std::vector<int>{2, 4});
}

TEST_CASE("selection remainder supports in-place output without a boundary comparator") {
    struct key {
        int value;
    };
    std::array<key, 2> boundaries{{{2}, {4}}};
    auto end = adobe::selection_operation_remainder(
        boundaries.begin(), boundaries.end(), boundaries.begin(), false, false,
        [](bool left, bool right) -> bool { return left != right; });
    CHECK(end == boundaries.end());
    CHECK(boundaries[0].value == 2);
    CHECK(boundaries[1].value == 4);
}

TEST_CASE("selection compatibility handles empty and universal initial states") {
    adobe::selection_t none;
    adobe::selection_t all(true);
    std::array data{0, 1, 2};
    CHECK_FALSE(adobe::selection_difference(none, all).start_selected());
    CHECK(adobe::selection_union(none, all).start_selected());
    CHECK_FALSE(adobe::selection_intersection(none, all).start_selected());
    CHECK(adobe::selection_symmetric_difference(none, all).start_selected());
    CHECK(adobe::selection_includes(all, none));
    CHECK_FALSE(adobe::selection_includes(none, all));
    CHECK(adobe::size(all, data) == 3);
}

TEST_CASE("selection compatibility partitions Boost pairs with initial state intact") {
    std::array<std::size_t, 3> boundaries{1, 3, 4};
    adobe::selection_t selected(boundaries.begin(), boundaries.end(), true);
    for (std::size_t pivot : {0u, 5u}) {
        std::forward_list<int> values{0, 1, 2, 3, 4};
        auto range = std::make_pair(values.begin(), values.end());
        auto [first, last] = adobe::selection_stable_partition_about(selected, range, pivot);
        CHECK(std::vector<int>(first, last) == std::vector<int>{0, 3});
        CHECK(std::vector<int>(values.begin(), values.end()) ==
              (pivot == 0 ? std::vector<int>{0, 3, 1, 2, 4} : std::vector<int>{1, 2, 4, 0, 3}));
    }
    std::array values{0, 1, 2, 3, 4};
    auto range = std::make_pair(values.begin(), values.end());
    auto middle = adobe::selection_stable_partition(selected, range);
    CHECK(values == std::array{1, 2, 4, 0, 3});
    CHECK(middle == values.begin() + 3);
    values = {0, 1, 2, 3, 4};
    middle = adobe::selection_stable_partition(boundaries.begin(), boundaries.end(), values.begin(),
                                               values.begin(), values.end(), 1);
    CHECK(values == std::array{1, 2, 4, 0, 3});
    CHECK(middle == values.begin() + 3);
}

TEST_CASE_TEMPLATE("selection compatibility constrains partition and gather offsets",
                   Offset,
                   signed char,
                   unsigned char,
                   short,
                   unsigned short,
                   int,
                   unsigned int,
                   long,
                   unsigned long,
                   long long,
                   unsigned long long,
                   bool,
                   char,
                   wchar_t,
                   char8_t,
                   char16_t,
                   char32_t,
                   float,
                   double,
                   std::string) {
    constexpr bool iterator_partition = requires(Offset* boundaries, int* values) {
        adobe::selection_stable_partition(boundaries, boundaries, values, values, values);
    };
    constexpr bool range_partition =
        requires(const boundary_selection<Offset>& selected, std::array<int, 4>& values) {
            adobe::selection_stable_partition(selected, values);
        };
    constexpr bool range_gather =
        requires(const boundary_selection<Offset>& selected, std::array<int, 4>& values) {
            adobe::selection_stable_partition_about(selected, values, 2);
        };
    CHECK(iterator_partition == stlab::selection_index<Offset>);
    CHECK(range_partition == stlab::selection_index<Offset>);
    CHECK(range_gather == stlab::selection_index<Offset>);
}

TEST_CASE_TEMPLATE("selection compatibility partitions with integer offsets",
                   Offset,
                   unsigned char,
                   unsigned short,
                   unsigned int,
                   std::size_t) {
    const boundary_selection<Offset> selected{{1, 3}};
    std::array values{0, 1, 2, 3};
    auto middle = adobe::selection_stable_partition(
        selected.begin(), selected.end(), values.begin(), values.begin() + 1, values.end(), 1);
    CHECK(values == std::array{0, 1, 2, 3});
    CHECK(middle == values.begin() + 3);
    middle = adobe::selection_stable_partition(selected, values);
    CHECK(values == std::array{0, 3, 1, 2});
    CHECK(middle == values.begin() + 2);
}

TEST_CASE_TEMPLATE("selection compatibility gathers at the pivot with integer offsets",
                   Offset,
                   unsigned char,
                   unsigned short,
                   unsigned int,
                   std::size_t) {
    const boundary_selection<Offset> selected{{1, 3}};
    std::array values{0, 1, 2, 3};
    auto [first, last] = adobe::selection_stable_partition_about(selected, values, 2, 1);
    CHECK(values == std::array{1, 0, 3, 2});
    CHECK(first == values.begin() + 1);
    CHECK(last == values.begin() + 3);
}

TEST_CASE("selection compatibility preserves conversion signatures and container results") {
    std::array<unsigned, 4> indices{0, 1, 4, 5};
    std::vector<unsigned> boundaries;
    static_assert(std::is_void_v<decltype(adobe::index_set_to_selection(
                      indices.begin(), indices.end(), std::back_inserter(boundaries)))>);
    adobe::index_set_to_selection(indices.begin(), indices.end(), std::back_inserter(boundaries));
    CHECK(boundaries == std::vector<unsigned>{0, 2, 4, 6});
    auto range = std::make_pair(indices.begin(), indices.end());
    auto vector_result = adobe::index_set_to_selection<std::vector<unsigned>>(range);
    CHECK(vector_result == boundaries);
    auto selected = adobe::index_set_to_selection<adobe::selection_t>(range);
    std::array<std::size_t, 6> output{};
    auto end = adobe::selection_to_index_set(selected, 6, output.data());
    CHECK(std::vector<std::size_t>(output.data(), end) == std::vector<std::size_t>{0, 1, 4, 5});
    auto [first, missing] = adobe::find_sequence_end(indices.begin(), indices.end(), 0u);
    CHECK(first == indices.begin() + 2);
    CHECK(missing == 2);
}

TEST_CASE("selection compatibility retains Boolean flags and constant operations") {
    CHECK_FALSE(adobe::logical_xor<int>{}(2, 4));
    std::array<double, 3> left{4.3, 6.0, 7.35};
    std::array<double, 2> right{5.0, 8.0};
    std::array<double, 5> output{};
    auto end = adobe::selection_operation(
        left.begin(), left.end(), right.begin(), right.end(), output.begin(), true, false,
        [](bool, bool) -> bool { return true; }, std::less<>{});
    CHECK(end == output.begin());
    end = adobe::selection_operation_remainder(left.begin(), left.end(), output.begin(), true,
                                               false, [](bool, bool) -> bool { return false; });
    CHECK(end == output.begin());
    end = adobe::selection_union(left.begin(), left.end(), right.begin(), right.end(),
                                 output.begin(), std::less<>{}, true, false);
    CHECK(std::vector<double>(output.begin(), end) == std::vector<double>{4.3, 5.0, 8.0});
    struct key {
        int value;
    };
    std::array keys{key{1}, key{3}};
    std::array<key, 2> copied{};
    auto copied_end = adobe::selection_operation_remainder(keys.begin(), keys.end(), copied.begin(),
                                                           false, false, std::logical_or<>{});
    CHECK(copied_end == copied.end());
    CHECK(copied[0].value == 1);
    CHECK(copied[1].value == 3);
}

TEST_CASE("selection gather compatibility combines initial state with prior boundary parity") {
    std::array<std::size_t, 3> boundaries{1, 3, 4};
    adobe::selection_t selected(boundaries.begin(), boundaries.end(), true);
    std::array values{0, 1, 2, 3, 4};
    auto range = std::make_pair(values.begin(), values.end());
    auto gathered = adobe::selection_stable_partition_about(selected, range, 2, 1);
    CHECK(values == std::array{0, 1, 2, 4, 3});
    CHECK(gathered == std::pair(values.begin() + 1, values.begin() + 4));
}

TEST_CASE_TEMPLATE("selection compatibility converts consecutive character indices",
                   Index,
                   char,
                   wchar_t) {
    const std::array<Index, 3> indices{1, 2, 4};
    const std::vector<Index> expected{1, 3, 4, 5};
    std::vector<Index> boundaries;
    adobe::index_set_to_selection(indices.begin(), indices.end(), std::back_inserter(boundaries));
    CHECK(boundaries == expected);
    CHECK(adobe::index_set_to_selection<std::vector<Index>>(indices) == expected);
}
