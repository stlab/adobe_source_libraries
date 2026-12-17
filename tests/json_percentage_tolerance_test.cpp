#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include "json_percentage_tolerance.hpp"

TEST_CASE("percentage tolerance accepts the boundary and rejects values beyond it") {
    CHECK(close_percent(101.0, 100.0, 1.0));
    CHECK_FALSE(close_percent(101.01, 100.0, 1.0));
    CHECK(close_percent(-101.0, -100.0, 1.0));
    CHECK_FALSE(close_percent(-101.01, -100.0, 1.0));
}
