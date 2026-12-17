/*
    Copyright 2008 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <filesystem>
#include <fstream>
#include <sstream>

#include <adobe/istream.hpp>

#include "adam_test_parser.hpp"

TEST_CASE("property-model fixtures satisfy their interaction checks") {
    for (const auto* fixture : {"default.pme", "minmax.pme", "pm_tut.pme"}) {
        CAPTURE(fixture);
        const auto path = std::filesystem::path(__FILE__).parent_path() / fixture;
        std::ifstream input(path);
        REQUIRE(input.is_open());
        std::ostringstream output;
        const bool passed = adobe::parse(input, adobe::line_position_t(fixture), output);
        INFO(output.str());
        CHECK(passed);
    }
}
