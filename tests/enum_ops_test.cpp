/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <type_traits>
#define DOCTEST_CONFIG_USE_STD_HEADERS
#include <doctest/doctest.h>

#include <stlab/enum_ops.hpp>

// Exercise the default enum representation.
// NOLINTNEXTLINE(performance-enum-size)
enum Number {
    num_neg_one = -1,
    num_0 = 0,
    num_1 = 1,
    num_2 = 2,
    num_3 = 3,
    num_4 = 4,
    num_5 = 5,
    num_6 = 6,
    num_7 = 7
};

// Exercise int-backed bitmask enums.
// NOLINTNEXTLINE(performance-enum-size)
enum class Views : int { None = 0, Text = 1U << 0U, Icon = 1U << 1U, Preview = 1U << 2U };

// Exercise int-backed scoped enums.
// NOLINTNEXTLINE(performance-enum-size)
enum class Num : int {
    num_0 = 0,
    num_1 = 1,
    num_2 = 2,
    num_3 = 3,
    num_4 = 4,
    num_5 = 5,
    num_6 = 6,
    num_7 = 7
};

auto stlab_enable_bitmask_enum(Views) -> std::true_type;

auto stlab_enable_bitmask_enum(Number) -> std::true_type;

TEST_CASE("enum_bitset_ops") {
    Number x;

    // or
    x = num_1 | num_2;
    CHECK(x == 3);

    // and
    x = num_3 & num_1;
    CHECK(x == 1);

    // xor
    x = num_2 ^ num_3;
    CHECK(x == 1);

    // not
    x = num_7 & (~num_5);
    CHECK(x == 2);

    // or=
    x = num_1;
    x |= num_2;
    CHECK(x == 3);

    // and=
    x = num_3;
    x &= num_1;
    CHECK(x == 1);

    // xor
    x = num_2;
    x ^= num_3;
    CHECK(x == 1);
}

TEST_CASE("enumclass_bitset_ops") {
    // the above proves our general cases
    // this just sanity checks enum classes
    Views x;
    x = Views::Text | Views::Icon;
    CHECK((x & Views::Text) == Views::Text);
    CHECK((x & Views::Preview) != Views::Preview);
}

auto stlab_enable_arithmetic_enum(Number) -> std::true_type;
auto stlab_enable_arithmetic_enum(Num) -> std::true_type;

TEST_CASE("enum_arith_ops") {
    Number x;

    // +
    x = num_1 + num_2;
    CHECK(x == 3);

    // -
    x = num_3 - num_1;
    CHECK(x == 2);

    // - (unary)
    x = -num_neg_one;
    CHECK(x == 1);

    // *
    x = num_2 * 3;
    CHECK(x == 6);

    // /
    x = num_5 / num_2;
    CHECK(x == 2);

    // %
    x = num_5 % num_2;
    CHECK(x == 1);

    // +=
    x = num_1;
    x += num_2;
    CHECK(x == 3);

    // -=
    x = num_3;
    x -= num_1;
    CHECK(x == 2);

    // *=
    x = num_2;
    x *= 3;
    CHECK(x == 6);

    // /=
    x = num_5;
    x /= num_2;
    CHECK(x == 2);

    // %=
    x = num_5;
    x %= num_2;
    CHECK(x == 1);
}

TEST_CASE("enumclass_arith_ops") {
    // the above proves our general cases
    // this just sanity checks enum classes
    Num x;
    x = Num::num_1;
    CHECK((x + Num::num_3) == Num::num_4);
}
