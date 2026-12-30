/*
    Copyright 2005-2013 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/******************************************************************************/

// stdc++
#include <array>
#include <cerrno>
#include <cfloat>
#include <charconv>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <iterator>
#include <limits>
#include <sstream>
#include <string>
#include <system_error>
#include <utility>

// boost
#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wunneeded-internal-declaration"
#endif
#include <doctest/doctest.h>
#ifdef __clang__
#pragma clang diagnostic pop
#endif

// asl
#include <adobe/any_regular.hpp>
#include <adobe/string/to_string.hpp>

/******************************************************************************/

using namespace std;

/******************************************************************************/

TEST_CASE("to_string_smoke") {
    static_assert(DBL_MAX == 1.7976931348623157e+308, "Unexpected DBL_MAX");

    {
        std::array<char, 32> buf = {0};
        adobe::to_string(0.1, &buf[0], false);
        CHECK_EQ(strcmp(&buf[0], "0.1"), 0);
    }

    {
        std::array<char, 32> buf = {0};
        adobe::to_string(DBL_MAX, &buf[0], false);
        char* end = nullptr;
        errno = 0;
        const double parsed = std::strtod(buf.data(), &end);
        REQUIRE(end != buf.data());
        CHECK(*end == '\0');
        CHECK((errno == 0 || errno == ERANGE));
        CHECK(parsed != DBL_MAX);
    }

    {
        std::array<char, 32> buf = {0};
        adobe::to_string(0.1, &buf[0], true);
        CHECK(strcmp(&buf[0], "0.1") != 0);
    }

    {
        std::array<char, 32> buf = {0};
        adobe::to_string(DBL_MAX, &buf[0], true);
        char* end = nullptr;
        errno = 0;
        const double parsed = std::strtod(buf.data(), &end);
        REQUIRE(end != buf.data());
        CHECK(*end == '\0');
        CHECK(errno == 0);
        CHECK_EQ(parsed, DBL_MAX);
    }
}

/******************************************************************************/

struct test_t {
    double value_m;
    const char* dconv_str_m;
};

/******************************************************************************/
/*
    I have updated the `tag_m` in this structure to `dconv_str_m`, and changed its values to be
    what `EcmaScriptConverter` would output for each value. This way we have some guidance on just
    how far off each serialization option is from the previous known-good implementation.
*/
constexpr auto suite_g = std::to_array<test_t>({
    {.value_m = 1e-314, .dconv_str_m = "1e-314"},
    {.value_m = 0.1, .dconv_str_m = "0.1"},
    {.value_m = 1.1, .dconv_str_m = "1.1"},
    {.value_m = 0.000001, .dconv_str_m = "0.000001"},
    {.value_m = 0.0000001, .dconv_str_m = "1e-7"},
    {.value_m = 111111111111111111111.0, .dconv_str_m = "111111111111111110000"},
    {.value_m = 100000000000000000000.0, .dconv_str_m = "100000000000000000000"},
    {.value_m = 1111111111111111111111.0, .dconv_str_m = "1.1111111111111111e+21"},
    {.value_m = std::numeric_limits<double>::min(), .dconv_str_m = "2.2250738585072014e-308"},
    {.value_m = std::numeric_limits<double>::max(), .dconv_str_m = "1.7976931348623157e+308"},
    {.value_m = std::numeric_limits<double>::denorm_min(), .dconv_str_m = "5e-324"},
    {.value_m = std::numeric_limits<double>::infinity(), .dconv_str_m = "Infinity"},
    {.value_m = -std::numeric_limits<double>::infinity(), .dconv_str_m = "-Infinity"},
    {.value_m = std::numeric_limits<double>::quiet_NaN(), .dconv_str_m = "NaN"},
    {.value_m = std::numeric_limits<double>::signaling_NaN(), .dconv_str_m = "NaN"},
});

/******************************************************************************/

template <bool Precise>
auto asl_to_string_v1(const test_t& test) -> std::string {
    if (!std::isfinite(test.value_m)) {
        return "<unsupported>";
    }

    std::string result;
    adobe::to_string(test.value_m, std::back_inserter(result), Precise);
    return result;
}

auto asl_to_string(const test_t& test) -> std::string { return adobe::to_string(test.value_m); }

auto std_to_chars(const test_t& test) -> std::string {
    std::array<char, 64> str;
    if (auto [ptr, ec] = std::to_chars(str.data(), str.data() + str.size(), test.value_m);
        ec == std::errc()) {
        const auto sz = static_cast<std::size_t>(ptr - str.data());
        return {str.data(), sz};
    } else {
        return std::make_error_code(ec).message();
    }
}

auto any_regular_serialization(const test_t& test) -> std::string {
    std::stringstream ss;
    ss << adobe::any_regular_t(test.value_m);
    return std::move(ss).str();
}

/******************************************************************************/

auto test_suite(std::string (*convert)(const test_t& test), const char* label) -> std::size_t {
    std::size_t match_count = 0;
    std::cout << '\n';
    std::cout << label << ":\n";
    for (const auto& test : suite_g) {
        const auto converted = convert(test);
        const bool match = converted == test.dconv_str_m;
        match_count += match;
        std::cout << (match ? "  MATCH `" : "  DIFFR `") << test.dconv_str_m << '`';
        if (!match) {
            std::cout << "; got `" << converted << '`';
        }
        std::cout << '\n';
    }
    std::cout << "  MATCH_COUNT: " << match_count << "\n";
    return match_count;
}

/******************************************************************************/

TEST_CASE("serialization_test_suite") {
    std::cout << "INFO: `to_chars` is available\n";

    constexpr std::size_t to_string_match_count_k = 10;
    constexpr std::size_t to_chars_match_count_k = 6;

    CHECK_EQ(test_suite(&asl_to_string_v1<true>, "adobe::to_string (precise)"), 3u);

    CHECK_EQ(test_suite(&asl_to_string_v1<false>, "adobe::to_string (short)"), 2u);

    CHECK_EQ(test_suite(&asl_to_string, "adobe::to_string (v2)"), to_string_match_count_k);

    CHECK_EQ(test_suite(&std_to_chars, "std::to_chars"), to_chars_match_count_k);

    CHECK_EQ(test_suite(&any_regular_serialization, "adobe::any_regular_t"),
             to_string_match_count_k);
}

/******************************************************************************/
