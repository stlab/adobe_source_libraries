/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <doctest/doctest.h>

#include <adobe/any_regular.hpp>
#include <iostream>
#include <ostream>

/**************************************************************************************************/

struct foo_t {
    int x;
};
auto operator==(const foo_t& x, const foo_t& y) -> bool { return x.x == y.x; };
auto operator!=(const foo_t& x, const foo_t& y) -> bool { return !(x == y); }

// foo_t has operator<< defined. As such the following routine will be called
// when foo_t is wrapped in an any_regular_t.
void operator<<(std::ostream& s, const foo_t& x) { s << x.x; }

// bar_t has no operator<< defined. As such it will not be serialized when bar_t
// is wrapped in an any_regular_t.
struct bar_t {};
auto operator==(const bar_t&, const bar_t&) -> bool { return true; };
auto operator!=(const bar_t& x, const bar_t& y) -> bool { return !(x == y); }

TEST_CASE("any_regular_serialization_test") {
    using adobe::any_regular_t;

    std::cout << "foo_t: " << any_regular_t(foo_t{42}) << '\n';
    std::cout << "bar_t: " << any_regular_t(bar_t()) << '\n';
}
