/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/functional.hpp> // file be tested included first
#include <adobe/functional/operator.hpp>

// boost
#include <cstdint>
#include <doctest/doctest.h>
#include <tuple>

/**************************************************************************************************/

using namespace std;
using namespace adobe;

namespace {

/*
    REVISIT(sean-parent) : 2026-07-23. enum-ops don't work within a template argument in VC++. To
    avoid casting we define the values we need directly within the enum.
*/

/// An enumeration of member function qualifiers as bit fields to identify or mask an
/// overload.
enum member_function_qualifiers : std::uint8_t {
    _none = 0,
    _const_lvalue = 1U << 0U,
    _lvalue = 1U << 1U,
    _rvalue = 1U << 2U,
    _all = static_cast<unsigned int>(_const_lvalue) | static_cast<unsigned int>(_lvalue) |
        static_cast<unsigned int>(_rvalue),
    _all_xor_lvalue = _all ^ _lvalue,
    _all_xor_const_lvalue = _all ^ _const_lvalue,
    _all_xor_rvalue = _all ^ _rvalue
};

/// An overload of a binary function that returns a tuple of its arguments and the qualifiers used.
/// Only the members specified by the noexcept_qualifier mask are noexcept.
template <member_function_qualifiers noexcept_qualifier>
struct test_binary_function {
    auto operator()(int x, int y) const& noexcept((noexcept_qualifier & _const_lvalue) != _none) {
        return tuple(x, y, _const_lvalue);
    }
    auto operator()(int x, int y) & noexcept((noexcept_qualifier & _lvalue) != _none) {
        return tuple(x, y, _lvalue);
    }
    auto operator()(int x, int y) && noexcept((noexcept_qualifier & _rvalue) != _none) {
        return tuple(x, y, _rvalue);
    }
};

} // namespace

TEST_CASE("logical_xor compares the truth values of its arguments") {
    const adobe::logical_xor<int, long> exclusive_or;
    CHECK_FALSE(exclusive_or(0, 0));
    CHECK(exclusive_or(0, 2));
    CHECK(exclusive_or(1, 0));
    CHECK_FALSE(exclusive_or(1, 2));
}

TEST_CASE("functional_transpose") {
    // Test that the transpose functional object correctly transposes the arguments of a binary
    // function. It also tests that the correct overload is selected and that the noexcept
    // qualifier is correctly propagated.

    transpose lvalue{test_binary_function<_all_xor_lvalue>{}};
    const transpose const_lvalue{test_binary_function<_all_xor_const_lvalue>{}};
    transpose lvalue_noexcept{test_binary_function<_lvalue>{}};
    const transpose const_lvalue_noexcept{test_binary_function<_const_lvalue>{}};

    CHECK((lvalue(1, 2) == tuple(2, 1, _lvalue)));
    CHECK(!noexcept(lvalue(1, 2)));

    CHECK((const_lvalue(1, 2) == tuple(2, 1, _const_lvalue)));
    CHECK(!noexcept(const_lvalue(1, 2)));

    CHECK((lvalue_noexcept(1, 2) == tuple(2, 1, _lvalue)));
    CHECK(noexcept(lvalue_noexcept(1, 2)));

    CHECK((const_lvalue_noexcept(1, 2) == tuple(2, 1, _const_lvalue)));
    CHECK(noexcept(const_lvalue_noexcept(1, 2)));

    CHECK((transpose(test_binary_function<_all_xor_rvalue>{})(1, 2) == tuple(2, 1, _rvalue)));
    CHECK(!noexcept(transpose(test_binary_function<_all_xor_rvalue>{})(1, 2)));

    CHECK((transpose(test_binary_function<_rvalue>{})(1, 2) == tuple(2, 1, _rvalue)));
    CHECK(noexcept(transpose(test_binary_function<_rvalue>{})(1, 2)));
}
