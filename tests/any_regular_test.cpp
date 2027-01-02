/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <doctest/doctest.h>

#include <adobe/any_regular.hpp>
#include <adobe/dictionary.hpp>
#include <adobe/empty.hpp>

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

TEST_CASE("any_regular holds the stored type") {
    using adobe::any_regular_t;
    using adobe::dictionary_t;
    using adobe::empty_t;

    SUBCASE("local value") {
        any_regular_t x(10.0);
        CHECK(x.holds<double>());
        CHECK_FALSE(x.holds<dictionary_t>());
        CHECK_EQ(x.cast<double>(), 10.0);
    }

    SUBCASE("remote value") {
        const any_regular_t x(dictionary_t{});
        CHECK(x.holds<dictionary_t>());
        CHECK_FALSE(x.holds<double>());
    }

    SUBCASE("empty value") {
        const any_regular_t x;
        CHECK(x.holds<empty_t>());
        CHECK_FALSE(x.holds<double>());
    }

    SUBCASE("promoted value") {
        const any_regular_t x(10);
        CHECK(x.holds<double>());
        CHECK_FALSE(x.holds<int>());
    }
}
