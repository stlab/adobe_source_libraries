/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/algorithm/clamp.hpp>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include <doctest/doctest.h>

TEST_CASE("clamp_test") {
    using adobe::clamp;
    using adobe::clamp_unordered;

    {
        int a = 1, b = 2, c = 3;
        CHECK_EQ(&clamp(b, a, c), &b);
        CHECK_EQ(&clamp(a, b, c), &b);
        CHECK_EQ(&clamp(c, a, b), &b);
    }
    {
        int a = 1, b = 1, c = 3;
        CHECK_EQ(&clamp(b, a, c), &b);
        CHECK_EQ(&clamp(c, a, b), &b);
    }
    {
        int a = 1, b = 3, c = 3;
        CHECK_EQ(&clamp(b, a, c), &b);
        CHECK_EQ(&clamp(a, b, c), &b);
    }
    {
        int a = 1, b = 1, c = 1;
        CHECK_EQ(&clamp(b, a, c), &b);
    }

    {
        int a = 1, b = 1, c = 1;
        CHECK_EQ(&clamp_unordered(b, a, c), &b);
        /* clamp_unordered fully tested by median. This verifies correct
            order of arguments to median */
    }
}
