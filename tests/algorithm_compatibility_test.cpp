/*
    Copyright 2026 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
#include <adobe/algorithm/binary_search.hpp>
#include <adobe/algorithm/copy.hpp>
#include <adobe/algorithm/count.hpp>
#include <adobe/algorithm/equal.hpp>
#include <adobe/algorithm/equal_range.hpp>
#include <adobe/algorithm/find.hpp>
#include <adobe/algorithm/find_match.hpp>
#include <adobe/algorithm/lower_bound.hpp>
#include <adobe/algorithm/merge.hpp>
#include <adobe/algorithm/minmax.hpp>
#include <adobe/algorithm/mismatch.hpp>
#include <adobe/algorithm/partition.hpp>
#include <adobe/algorithm/permutation.hpp>
#include <adobe/algorithm/remove.hpp>
#include <adobe/algorithm/search.hpp>
#include <adobe/algorithm/set.hpp>
#include <adobe/algorithm/sort.hpp>
#include <adobe/algorithm/sorted.hpp>
#include <adobe/algorithm/transform.hpp>
#include <adobe/algorithm/unique.hpp>
#include <adobe/algorithm/upper_bound.hpp>
#include <adobe/iterator/value_iterator.hpp>
#include <adobe/mismatch.hpp>
#include <adobe/numeric.hpp>
#include <doctest/doctest.h>

#include <array>
#include <functional>
#include <iterator>
#include <utility>
#include <vector>

namespace {
struct less_only {
    int value;
    friend auto operator<(const less_only& x, const less_only& y) -> bool {
        return x.value < y.value;
    }
};
} // namespace

TEST_CASE("legacy output algorithms return the advanced output iterator") {
    const std::vector<int> input{1, 2, 3};
    std::vector<int> output;
    adobe::remove_copy(input, std::back_inserter(output), 2);
    CHECK(output == std::vector{1, 3});
    output.clear();
    adobe::remove_copy_if(input.begin(), input.end(), std::back_inserter(output),
                          [](int x) -> bool { return x == 2; });
    CHECK(output == std::vector{1, 3});
    std::array<int, 3> buffer{};
    CHECK(adobe::copy(input, buffer.begin()) == buffer.end());
    CHECK(adobe::transform(input, buffer.begin(), [](int x) -> int { return x + 1; }) ==
          buffer.end());
    CHECK(buffer == std::array{2, 3, 4});
    CHECK(adobe::copy_n(input.begin(), 2, buffer.begin()) ==
          std::pair{input.begin() + 2, buffer.begin() + 2});
}

TEST_CASE("legacy sorting and search adapters preserve return shapes") {
    std::vector<int> input{4, 1, 3, 2};
    adobe::sort(input);
    CHECK(input == std::vector{1, 2, 3, 4});
    std::array<int, 2> output{};
    adobe::partial_sort_copy(input, output);
    CHECK(output == std::array{1, 2});
    CHECK(adobe::count(input, input.front()) == 1);
    CHECK(adobe::find(input, 3) == input.begin() + 2);
    CHECK(adobe::binary_search(input, 3) == input.begin() + 2);
    CHECK(adobe::binary_search(input, 5) == input.end());
    CHECK(adobe::equal(input, input.begin()));
    CHECK(adobe::mismatch(input, input.begin()) == std::pair{input.end(), input.end()});
    CHECK(adobe::search(input, output) == input.begin());
    CHECK(adobe::lower_bound_n(input.begin(), 4, 3) == input.begin() + 2);
    CHECK(adobe::upper_bound_n(input.begin(), 4, 3) == input.begin() + 3);
    CHECK(adobe::equal_range_n(input.begin(), 4, 3) ==
          std::pair{input.begin() + 2, input.begin() + 3});
    CHECK(adobe::next_permutation(input));
}

TEST_CASE("legacy range sets and partitions preserve output positions") {
    const std::vector<int> left{1, 3}, right{2, 3};
    std::array<int, 4> output{};
    CHECK(adobe::set_union(left, right, output.begin()) == output.begin() + 3);
    CHECK(output[0] == 1);
    CHECK(output[1] == 2);
    CHECK(output[2] == 3);
    CHECK(adobe::includes(left, std::vector{3}));
    CHECK(adobe::merge(left, right, output.begin()) == output.end());
    std::vector<int> values{1, 2, 3, 4};
    auto middle = adobe::stable_partition(values, [](int x) -> bool { return x % 2 == 0; });
    CHECK(middle == values.begin() + 2);
    CHECK(values == std::vector{2, 4, 1, 3});
    CHECK(adobe::unique(values) == values.end());
}

TEST_CASE("legacy strict sortedness retains its historical overload distinction") {
    const std::vector<int> values{1, 1, 2};
    CHECK(adobe::is_sorted(values));
    CHECK_FALSE(adobe::is_sorted(values.begin(), values.end()));
    CHECK_FALSE(adobe::is_sorted(values, std::less<int>{}));
    CHECK(adobe::sorted(values.begin(), values.end()) == values.begin() + 1);
}

TEST_CASE("legacy bound-value matching supports default and reversed predicates") {
    std::array values{1, 2, 3};
    CHECK(adobe::find_match(values, 2) == values.begin() + 1);
    CHECK(adobe::find_match(values.begin(), values.end(), 4) == values.end());
    CHECK(adobe::find_match(values, 1, std::less<int>{}) == values.begin() + 1);
}

TEST_CASE("value iterators provide consistent const C++20 dereference") {
    auto next = [](int x) -> int { return x + 1; };
    using iterator = adobe::value_iterator<int, decltype(next)>;
    static_assert(std::forward_iterator<iterator>);
    const iterator position{3, next};
    CHECK(*position == 4);
    CHECK(iterator{} == iterator{});
}

TEST_CASE("legacy default comparators require only less-than") {
    std::array values{less_only{2}, less_only{1}};
    adobe::stable_sort(values);
    CHECK(values.front().value == 1);
    CHECK(adobe::min_element(values) == values.begin());
    CHECK(adobe::is_sorted(values));
}

TEST_CASE("legacy numeric and bounded mismatch calls retain their results") {
    std::array values{1, 2, 5};
    std::array other{1, 3};
    CHECK(adobe::max_adjacent_difference(values) == values.begin() + 1);
    CHECK(adobe::accumulate(values, 0) == 8);
    CHECK(adobe::mismatch(values.begin(), values.end(), other.begin(), other.end()) ==
          std::pair{values.begin() + 1, other.begin() + 1});
    CHECK(adobe::mismatch_n(values.begin(), other.begin(), 1) ==
          std::pair{values.begin() + 1, other.begin() + 1});
}
