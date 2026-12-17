/*
    Copyright 2005-2013 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

// stdc++
#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

// boost
#include <doctest/doctest.h>

// asl
#include <adobe/name.hpp>

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

inline std::ostream& operator""_dump(const char* str, std::size_t n) {
    return std::cout << "dump: {\n"
                     << "   str: '" << str << "'\n"
                     << "     n: " << n << '\n'
                     << "  hash: 0x" << std::hex << adobe::detail::name_hash(str, n) << std::dec
                     << '\n'
                     << "};\n";
}

template <std::size_t N>
void dumpy(const char (&str)[N]) {
    std::cout << &str << '\n'
              << N << '\n'
              << std::hex << adobe::detail::name_hash(str, N - 1) << std::dec << '\n';
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

TEST_CASE("name_smoke") {
    using namespace adobe::literals;

    constexpr auto addr_32 = (sizeof(std::size_t) == 4);

    constexpr std::size_t hello_world_hash = addr_32 ? 0xed90f094 : 0x38d1334144987bf4;
    constexpr std::size_t myhash = adobe::detail::name_hash("Hello, world!");

    CHECK_EQ(myhash, hello_world_hash);

    "Hello, world!"_dump;
    "Red Sox"_dump;
    "Cardinals"_dump;
    ""_dump;

    adobe::static_name_t static_hello_world("Hello, world!"_name);
    adobe::static_name_t static_red_sox("Red Sox"_name);
    adobe::static_name_t static_null(""_name);

    adobe::name_t red_sox("Red Sox");
    adobe::name_t cardinals("Cardinals");
    adobe::name_t nullname(""_name);

    CHECK_EQ(static_hello_world.hash(), hello_world_hash);
    CHECK_EQ(static_red_sox.hash(), addr_32 ? 0xedd547d2 : 0xc5746070bacfea32);
    CHECK_EQ(static_null.hash(), addr_32 ? 0x811c9dc5 : 0xcbf29ce484222325);

    CHECK_EQ(std::hash<adobe::name_t>()(static_red_sox),
                      std::hash<adobe::name_t>()(red_sox));

    CHECK(std::equal_to<adobe::name_t>()(static_red_sox, red_sox));

    CHECK(std::not_equal_to<adobe::name_t>()(static_red_sox, cardinals));

    CHECK(std::not_equal_to<adobe::name_t>()(red_sox, cardinals));

    CHECK(std::less<adobe::name_t>()(cardinals, static_red_sox));

    CHECK(std::less<adobe::name_t>()(cardinals, red_sox));

    CHECK(static_cast<bool>(static_red_sox));

    CHECK(static_cast<bool>(red_sox));

    CHECK(!static_cast<bool>(static_null));

    CHECK(!static_cast<bool>(nullname));

    // Intentionally out of lexicographical order.
    std::vector<adobe::name_t> name_set = {"fig"_name,      "apple"_name, "banana"_name,
                                           "eggplant"_name, "grape"_name, "horseradish"_name,
                                           "daikon"_name,   "carrot"_name};

    CHECK(!is_sorted(begin(name_set), end(name_set)));

    std::sort(begin(name_set), end(name_set));

    CHECK(is_sorted(begin(name_set), end(name_set)));

    CHECK(!is_sorted(begin(name_set), end(name_set), adobe::name_t::fast_compare{}));

    std::sort(begin(name_set), end(name_set), adobe::name_t::fast_compare{});

    CHECK(is_sorted(begin(name_set), end(name_set), adobe::name_t::fast_compare{}));

    dumpy("Hello, world!");
}

/**************************************************************************************************/
