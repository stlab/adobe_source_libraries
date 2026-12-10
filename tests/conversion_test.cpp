/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <adobe/conversion.hpp>

/**************************************************************************************************/

namespace {

struct base {
    virtual ~base() {}
};
struct derived : base {};
struct not_derived {};
struct other_derived : base {};

} // namespace


TEST_CASE("conversion_test") {
    using adobe::runtime_cast;

    {
        derived d;
        base* x = &d;
        CHECK(static_cast<bool>(runtime_cast<derived*>(x)));
        CHECK(static_cast<bool>(runtime_cast<const derived*>(x)));
        // CHECK(runtime_cast<not_derived*>(x));

        CHECK((runtime_cast<other_derived*>(x) == nullptr));

        runtime_cast<derived&>(*x) = derived();
    }

    {
        const derived d;
        const base* x = &d;
        // CHECK(runtime_cast<derived*>(x));
        CHECK(static_cast<bool>(runtime_cast<const derived*>(x)));
        derived y = runtime_cast<const derived&>(*x);
    }
}
