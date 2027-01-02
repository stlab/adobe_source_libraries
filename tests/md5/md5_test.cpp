/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/

#include <cstddef>
#include <doctest/doctest.h>

#include <array>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <ios>
#include <sstream>

#include <adobe/md5.hpp>

TEST_CASE("MD5 matches the binary fixture digest") {
    std::ifstream stream(std::filesystem::path(__FILE__).parent_path() / "binary_test",
                         std::ios::binary);
    REQUIRE(stream.is_open());

    adobe::md5_t md5;
    std::array<char, std::size_t{256} * 1024U> buffer;
    while (stream.read(buffer.data(), buffer.size()) || stream.gcount() != 0) {
        md5.update(buffer.data(), static_cast<std::size_t>(stream.gcount()));
    }
    REQUIRE(stream.eof());
    REQUIRE_FALSE(stream.bad());

    std::ostringstream digest;
    for (const auto byte : md5.final()) {
        digest << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(byte);
    }
    CHECK(digest.str() == "aa42bedacf55a7377a2218da00cd8b1b");
}
