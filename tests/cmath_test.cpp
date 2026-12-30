/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <array>
#include <cstddef>
#include <doctest/doctest.h>
#include <iostream>

#include <adobe/cmath.hpp>

#include <adobe/algorithm/equal.hpp>
#include <adobe/algorithm/transform.hpp>

/**************************************************************************************************/

TEST_CASE("cmath rounding") {
    // test that the types are visible:

    std::cout << "adobe::float_t(10.5f) ==" << static_cast<adobe::float_t>(10.5f) << '\n';
    std::cout << "adobe::double_t(10.5) ==" << static_cast<adobe::double_t>(10.5) << '\n';

    // round will round halfway point towards zero.

    const std::size_t test_cases(8);

    const auto table = std::to_array<double>({1.0, 1.2, 1.5, 1.8, -1.0, -1.2, -1.5, -1.8});
    const auto tablef = std::to_array<float>({1.0f, 1.2f, 1.5f, 1.8f, -1.0f, -1.2f, -1.5f, -1.8f});

    REQUIRE(table.size() == test_cases);
    REQUIRE(tablef.size() == test_cases);

    std::array<double, test_cases> result_table;
    std::array<float, test_cases> result_tablef;
    std::array<long, test_cases> result_tablel;

    {
        const auto round_result =
            std::to_array<double>({1.0, 1.0, 2.0, 2.0, -1.0, -1.0, -2.0, -2.0});
        adobe::transform(table, &result_table[0], static_cast<double (*)(double)>(&adobe::round));
        CHECK(adobe::equal(result_table, round_result.begin()));
    }

    {
        const auto round_result = std::to_array<long>({1L, 1L, 2L, 2L, -1L, -1L, -2L, -2L});
        adobe::transform(table, &result_tablel[0], static_cast<long (*)(double)>(&adobe::lround));
        CHECK(adobe::equal(result_tablel, round_result.begin()));
    }

    {
        const auto round_result =
            std::to_array<double>({1.0, 1.0, 1.0, 1.0, -1.0, -1.0, -1.0, -1.0});
        adobe::transform(table, &result_table[0], static_cast<double (*)(double)>(&adobe::trunc));
        CHECK(adobe::equal(result_table, round_result.begin()));
    }

    {
        const auto round_result =
            std::to_array<double>({1.0, 1.0, 2.0, 2.0, -1.0, -1.0, -1.0, -2.0});
        adobe::transform(table, &result_table[0],
                         static_cast<double (*)(double)>(&adobe::round_half_up));
        CHECK(adobe::equal(result_table, round_result.begin()));
    }

    {
        const auto round_result = std::to_array<long>({1L, 1L, 2L, 2L, -1L, -1L, -1L, -2L});
        adobe::transform(table, &result_tablel[0],
                         static_cast<long (*)(double)>(&adobe::lround_half_up));
        CHECK(adobe::equal(result_tablel, round_result.begin()));
    }

    {
        const auto round_result =
            std::to_array<float>({1.0f, 1.0f, 2.0f, 2.0f, -1.0f, -1.0f, -2.0f, -2.0f});
        adobe::transform(tablef, &result_tablef[0], static_cast<float (*)(float)>(&adobe::round));
        CHECK(adobe::equal(result_tablef, round_result.begin()));
    }

    {
        const auto round_result = std::to_array<long>({1L, 1L, 2L, 2L, -1L, -1L, -2L, -2L});
        adobe::transform(tablef, &result_tablel[0], static_cast<long (*)(float)>(&adobe::lround));
        CHECK(adobe::equal(result_tablel, round_result.begin()));
    }

    {
        const auto round_result =
            std::to_array<float>({1.0f, 1.0f, 1.0f, 1.0f, -1.0f, -1.0f, -1.0f, -1.0f});
        adobe::transform(tablef, &result_tablef[0], static_cast<float (*)(float)>(&adobe::trunc));
        CHECK(adobe::equal(result_tablef, round_result.begin()));
    }

    {
        const auto round_result =
            std::to_array<float>({1.0f, 1.0f, 2.0f, 2.0f, -1.0f, -1.0f, -1.0f, -2.0f});
        adobe::transform(tablef, &result_tablef[0],
                         static_cast<float (*)(float)>(&adobe::round_half_up));
        CHECK(adobe::equal(result_tablef, round_result.begin()));
    }

    {
        const auto round_result = std::to_array<long>({1L, 1L, 2L, 2L, -1L, -1L, -1L, -2L});
        adobe::transform(tablef, &result_tablel[0],
                         static_cast<long (*)(float)>(&adobe::lround_half_up));
        CHECK(adobe::equal(result_tablel, round_result.begin()));
    }
}
