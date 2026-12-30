/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/functional/operator.hpp>
#include <array>
#include <utility>

#include <doctest/doctest.h>

#include <adobe/algorithm/equal_range.hpp>
#include <adobe/utility/pair.hpp>
#include <iterator>

TEST_CASE("equal_range_test") {
    using adobe::aggregate_pair;
    using adobe::equal_range_n;
    using adobe::less;
    using std::begin;
    using std::end;
    using std::pair;
    using std::size;

    auto a = std::to_array<aggregate_pair<int>>({{.first = 0, .second = 0},
                                                 {.first = 0, .second = 1},
                                                 {.first = 1, .second = 2},
                                                 {.first = 1, .second = 3},
                                                 {.first = 3, .second = 4},
                                                 {.first = 3, .second = 5}});
    const auto c = std::to_array<aggregate_pair<int>>({{.first = 0, .second = 0},
                                                       {.first = 0, .second = 1},
                                                       {.first = 1, .second = 2},
                                                       {.first = 1, .second = 3},
                                                       {.first = 3, .second = 4},
                                                       {.first = 3, .second = 5}});

    CHECK_EQ(equal_range_n(begin(a), size(a), a[0]).first, (a.begin() + 0));
    CHECK_EQ(equal_range_n(begin(a), size(a), a[1], less()).first, (a.begin() + 1));
    CHECK_EQ(equal_range_n(begin(a), size(a), 1, less(), &aggregate_pair<int>::first).first,
             (a.begin() + 2));

    CHECK_EQ(adobe::equal_range(begin(a), end(a), a[0]).first, (a.begin() + 0));
    CHECK_EQ(adobe::equal_range(begin(a), end(a), a[1], less()).first, (a.begin() + 1));
    CHECK_EQ(adobe::equal_range(begin(a), end(a), 1, less(), &aggregate_pair<int>::first).first,
             (a.begin() + 2));

    CHECK_EQ(adobe::equal_range(a, a[2]).first, (a.begin() + 2));
    CHECK_EQ(adobe::equal_range(c, c[3]).first, (c.begin() + 3));

    CHECK_EQ(adobe::equal_range(a, a[4], less()).first, (a.begin() + 4));
    CHECK_EQ(adobe::equal_range(c, c[5], less()).first, (c.begin() + 5));

    CHECK_EQ(adobe::equal_range(a, 1, less(), &aggregate_pair<int>::first).first, (a.begin() + 2));
    CHECK_EQ(adobe::equal_range(c, 1, less(), &aggregate_pair<int>::first).first, (c.begin() + 2));
}
