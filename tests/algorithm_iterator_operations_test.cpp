/*
    Copyright 2026 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/algorithm/binary_search.hpp>
#include <adobe/algorithm/equal_range.hpp>
#include <adobe/algorithm/erase_if.hpp>
#include <adobe/algorithm/find.hpp>
#include <adobe/algorithm/lower_bound.hpp>
#include <adobe/algorithm/selection_algorithms.hpp>
#include <adobe/algorithm/upper_bound.hpp>
#include <adobe/iterator.hpp>
#include <adobe/selection.hpp>

#include <doctest/doctest.h>

#include <forward_list>
#include <functional>
#include <iterator>
#include <list>
#include <utility>
#include <vector>

TEST_CASE("segmented iterator swap transfers its complete traversal position") {
    std::vector<std::vector<int>> left{{1}, {}, {2, 3}};
    std::vector<std::vector<int>> right{{4, 5}, {6}};
    adobe::segmented_iterator x(left.begin(), left.end());
    adobe::segmented_iterator y(right.begin(), right.end());
    ++x;
    ++y;
    using std::swap;
    swap(x, y);
    CHECK(*x == 5);
    CHECK(*y == 2);
    ++x;
    ++y;
    CHECK(*x == 6);
    CHECK(*y == 3);
}

TEST_CASE("forward_iterator_pair_ranges") {
    std::forward_list<int> values{1, 2, 2, 4, 5};
    // Preserve Boost.Range pair compatibility for binary_search, lower_bound, equal_range,
    // upper_bound, and find.
    auto range = std::make_pair(values.begin(), values.end());

    auto found =
        adobe::binary_search(range, 4, std::less<>(), [](int value) -> int { return value; });
    REQUIRE(found != range.second);
    CHECK_EQ(*found, 4);

    auto lower = adobe::lower_bound(range, 2, std::less<>());
    CHECK_EQ(std::distance(range.first, lower), 1);

    auto equal = adobe::equal_range(range, 2, std::less<>());
    CHECK_EQ(std::distance(range.first, equal.first), 1);
    CHECK_EQ(std::distance(equal.first, equal.second), 2);

    auto upper = adobe::fn::upper_bound(range, 2, std::less<>());
    CHECK_EQ(std::distance(range.first, upper), 3);

    CHECK_EQ(*adobe::find(range, 4), 4);
}

TEST_CASE("find_range_with_forward_iterators") {
    // Verify find_range and find_range_if advance correctly with forward-only iterators.
    std::forward_list<int> values{1, 2, 2, 4, 5};

    auto found = adobe::find_range(values.begin(), values.end(), 2);
    CHECK_EQ(std::distance(values.begin(), found.first), 1);
    CHECK_EQ(std::distance(found.first, found.second), 2);

    auto found_if = adobe::find_range_if(values.begin(), values.end(),
                                         [](int value) -> bool { return value == 2; });
    CHECK_EQ(std::distance(values.begin(), found_if.first), 1);
    CHECK_EQ(std::distance(found_if.first, found_if.second), 2);
}

TEST_CASE("erase_pair_range") {
    // Preserve erase support for iterator-pair ranges.
    std::list<int> values{1, 2, 3, 4, 5};
    auto range = std::make_pair(std::next(values.begin()), std::prev(values.end()));
    adobe::erase(values, range);

    REQUIRE_EQ(values.size(), 2u);
    CHECK_EQ(values.front(), 1);
    CHECK_EQ(values.back(), 5);
}

TEST_CASE("erase_if_with_node_container") {
    // Exercise erase_if's node-container path, which finds and erases matching runs.
    std::list<int> values{1, 2, 2, 4, 5};
    adobe::erase_if(values, [](int value) -> bool { return value == 2; });

    REQUIRE_EQ(values.size(), 3u);
    CHECK_EQ(values.front(), 1);
    CHECK_EQ(*std::next(values.begin()), 4);
    CHECK_EQ(values.back(), 5);
}

TEST_CASE("selection_size_with_forward_iterator_range") {
    // Verify selection sizing advances through a forward-only range.
    std::forward_list<int> values{0, 1, 2, 3, 4};
    adobe::selection_t selection;
    selection.push_back(1);
    selection.push_back(4);

    CHECK_EQ(adobe::size(selection, values), 3u);
}

/**************************************************************************************************/
