/*
    Copyright 2005-2013 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

// stdc++
#include <adobe/any_regular.hpp>
#include <adobe/array_fwd.hpp>
#include <array>
#include <iostream>
#include <iterator>
#include <numbers>
#include <vector>

// boost
#include <doctest/doctest.h>

// asl
#include <adobe/json_helper.hpp>
#include <json_percentage_tolerance.hpp>

/**************************************************************************************************/

TEST_CASE("asl_json_floating_point_parsing") {
    struct test_t {
        const char* str;
        double expected;
    };

    auto tests = std::to_array<test_t>({
        {.str = "[42]", .expected = 42},
        {.str = "[12.536]", .expected = 12.536},
        {.str = "[-20.5]", .expected = -20.5},
        {.str = "[-1.375e+112]", .expected = -1.375e+112},
        {.str = "[3.1415926535897932384626433832795028841971693993751058209]",
         .expected = std::numbers::pi},
    });

    for (const auto& test : tests) {
        adobe::any_regular_t x = adobe::json_parse(test.str);
        double d = x.cast<adobe::array_t>()[0].cast<double>();
        CHECK(close_percent(d, test.expected, 0.000001));
    }
}

/**************************************************************************************************/

TEST_CASE("asl_json_helper_smoke") {
    std::cout << "-=-=- asl_json_helper_smoke -=-=-\n";
    adobe::any_regular_t x = adobe::json_parse(reinterpret_cast<const char*>(u8R"raw(
        [
            42,
            12.536,
            -20.5,
            -1.375e+112,
            3.1415926535897932384626433832795028841971693993751058209,
            null,
            {
                "Country": "US",
                "State": "CA",
                "Address": "",
                "Longitude": -122.3959,
                "Zip": "94107",
                "City": "SAN FRANCISCO",
                "Latitude": 37.7668,
                "precision": "zip"
            },
            {
                "precision": "zip",
                "Latitude": 37.371991,
                "City": "SUNNYVALE",
                "Zip": "94085",
                "Longitude": -122.02602,
                "Address": "",
                "State": "CA",
                "Country": "US"
            }
        ]
    )raw"));

    adobe::json_generate(x, std::ostream_iterator<char>(std::cout));
}

/**************************************************************************************************/
