/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/config.hpp>
#include <adobe/implementation/swap.hpp>
#include <doctest/doctest.h>

namespace adobe {
/*!
\addtogroup testing
@{
*/

template <typename T>
auto arbitrary_regular_value() -> T;

template <typename T>
void check_regular(const T& x) {
    using std::swap;

    CHECK(x != T());
    T y = x;
    CHECK_MESSAGE(x == y, "copy-ctor");
    T z = T();
    CHECK_MESSAGE(z != x, "default-ctor");
    z = y;
    CHECK_MESSAGE(x == z, "assignment");
    T w = T();
    swap(y, w);
    CHECK((x == w && x != y && y == T()));
}

/// Checks regular-type laws for a generated value of `T`.
template <typename T>
void check_regulars() {
    check_regular(arbitrary_regular_value<T>());
}

//! @}
} // namespace adobe
