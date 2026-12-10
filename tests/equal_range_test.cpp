/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <utility>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <adobe/algorithm/equal_range.hpp>
#include <adobe/utility/pair.hpp>
#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>
#include <boost/range/size.hpp>


TEST_CASE("equal_range_test") {
    using adobe::aggregate_pair;
    using adobe::equal_range;
    using adobe::equal_range_n;
    using adobe::less;
    using boost::begin;
    using boost::end;
    using boost::size;
    using std::pair;

    aggregate_pair<int> a[] = {{0, 0}, {0, 1}, {1, 2}, {1, 3}, {3, 4}, {3, 5}};
    const aggregate_pair<int> c[] = {{0, 0}, {0, 1}, {1, 2}, {1, 3}, {3, 4}, {3, 5}};

    CHECK_EQ(equal_range_n(begin(a), size(a), a[0]).first, &a[0]);
    CHECK_EQ(equal_range_n(begin(a), size(a), a[1], less()).first, &a[1]);
    CHECK_EQ(
        equal_range_n(begin(a), size(a), 1, less(), &aggregate_pair<int>::first).first, &a[2]);

    CHECK_EQ(equal_range(begin(a), end(a), a[0]).first, &a[0]);
    CHECK_EQ(adobe::equal_range(begin(a), end(a), a[1], less()).first, &a[1]);
    CHECK_EQ(equal_range(begin(a), end(a), 1, less(), &aggregate_pair<int>::first).first,
                      &a[2]);

    CHECK_EQ(equal_range(a, a[2]).first, &a[2]);
    CHECK_EQ(equal_range(c, c[3]).first, &c[3]);

    CHECK_EQ(equal_range(a, a[4], less()).first, &a[4]);
    CHECK_EQ(equal_range(c, c[5], less()).first, &c[5]);

    CHECK_EQ(equal_range(a, 1, less(), &aggregate_pair<int>::first).first, &a[2]);
    CHECK_EQ(equal_range(c, 1, less(), &aggregate_pair<int>::first).first, &c[2]);
}
