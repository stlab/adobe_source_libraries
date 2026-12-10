/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/algorithm/median.hpp>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include <doctest/doctest.h>

TEST_CASE("median_test") {
    using adobe::median;

    {
        int a = 1, b = 2, c = 3;
        CHECK_EQ(&median(a, b, c), &b);
        CHECK_EQ(&median(a, c, b), &b);
        CHECK_EQ(&median(b, a, c), &b);
        CHECK_EQ(&median(b, c, a), &b);
        CHECK_EQ(&median(c, a, b), &b);
        CHECK_EQ(&median(c, b, a), &b);
    }
    {
        int a = 1, b = 1, c = 3;
        CHECK_EQ(&median(a, b, c), &b);
        CHECK_EQ(&median(a, c, b), &b);
        CHECK_EQ(&median(c, a, b), &b);
    }
    {
        int a = 1, b = 3, c = 3;
        CHECK_EQ(&median(a, b, c), &b);
        CHECK_EQ(&median(b, a, c), &b);
        CHECK_EQ(&median(b, c, a), &b);
    }
    {
        int a = 1, b = 1, c = 1;
        CHECK_EQ(&median(a, b, c), &b);
    }

    {
        int a = 1, c = 3;
        const int b = 2;
        CHECK_EQ(&median(a, b, c), &b);
        CHECK_EQ(&median(a, c, b), &b);
        CHECK_EQ(&median(b, a, c), &b);
        CHECK_EQ(&median(b, c, a), &b);
        CHECK_EQ(&median(c, a, b), &b);
        CHECK_EQ(&median(c, b, a), &b);
    }
}
