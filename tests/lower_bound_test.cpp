/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <array>
#include <utility>

#include <doctest/doctest.h>

#include <adobe/algorithm/lower_bound.hpp>
#include <adobe/functional/operator.hpp>
#include <adobe/utility/pair.hpp>
#include <iterator>

TEST_CASE("lower_bound_test") {
    using adobe::aggregate_pair;
    using adobe::less;
    using adobe::lower_bound_n;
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

    CHECK_EQ(lower_bound_n(begin(a), size(a), a[0]), (a.begin() + 0));
    CHECK_EQ(lower_bound_n(begin(a), size(a), a[1], less()), (a.begin() + 1));
    CHECK_EQ(lower_bound_n(begin(a), size(a), 1, less(), &aggregate_pair<int>::first),
             (a.begin() + 2));

    CHECK_EQ(adobe::lower_bound(begin(a), end(a), a[0]), (a.begin() + 0));
    CHECK_EQ(adobe::lower_bound(begin(a), end(a), a[1], less()), (a.begin() + 1));
    CHECK_EQ(adobe::lower_bound(begin(a), end(a), 1, less(), &aggregate_pair<int>::first),
             (a.begin() + 2));

    CHECK_EQ(adobe::lower_bound(a, a[2]), (a.begin() + 2));
    CHECK_EQ(adobe::lower_bound(c, c[3]), (c.begin() + 3));

    CHECK_EQ(adobe::lower_bound(a, a[4], less()), (a.begin() + 4));
    CHECK_EQ(adobe::lower_bound(c, c[5], less()), (c.begin() + 5));

    CHECK_EQ(adobe::lower_bound(a, 1, less(), &aggregate_pair<int>::first), (a.begin() + 2));
    CHECK_EQ(adobe::lower_bound(c, 1, less(), &aggregate_pair<int>::first), (c.begin() + 2));
}
