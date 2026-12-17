/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/algorithm/minmax.hpp>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include <doctest/doctest.h>

struct test_t {
    bool before(const test_t&) const { return false; }
};

TEST_CASE("clamp_test") {
    using adobe::max;
    using adobe::min;

    {
        int a = 1, b = 2;
        CHECK_EQ(&min(b, a), &a);
        CHECK_EQ(&min(a, b), &a);
        CHECK_EQ(&max(b, a), &b);
        CHECK_EQ(&max(a, b), &b);
    }
    {
        int a = 1, b = 1;
        CHECK_EQ(&min(a, b), &a);
        CHECK_EQ(&max(a, b), &b);
    }
    {
        int a = 1, b = 1;
        CHECK_EQ(&min(a, b), &a);
        CHECK_EQ(&max(a, b), &b);
    }
    {
        test_t a, b;
        CHECK_EQ(&min(a, b, &test_t::before), &a);
        CHECK_EQ(&max(a, b, &test_t::before), &b);
    }
    {
        int a = 1, b = 2;
        min(a, b) = 0;
        max(a, b) = 3;
        CHECK_EQ(a, 0);
        CHECK_EQ(b, 3);
    }
}
