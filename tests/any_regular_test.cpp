/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <adobe/any_regular.hpp>

/**************************************************************************************************/

TEST_CASE("any_regular_test") {
    using adobe::any_regular_t;
    using adobe::runtime_cast;

    {
        any_regular_t x(10.0);
        double y = runtime_cast<double&>(x);
        CHECK_EQ(y, 10.0);
        runtime_cast<double&>(x) = 11.0;
        y = runtime_cast<double&>(x);
        CHECK_EQ(y, 11.0);

        CHECK(runtime_cast(x, y));

        CHECK_EQ(*runtime_cast<double*>(&x), 11.0);
        CHECK(!runtime_cast<char*>(&x));
    }

    {
        const any_regular_t x(10.0);
        double y = runtime_cast<const double&>(x);
        CHECK_EQ(y, 10.0);
    }

    {
        const any_regular_t x;
        const any_regular_t y(10.0);
        CHECK(adobe::empty(x));
        CHECK(!adobe::empty(y));
    }
}
