/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/algorithm/sort.hpp>
#include <adobe/zuid.hpp>

#include <doctest/doctest.h>

#include <algorithm>
#include <string>
#include <vector>

/**************************************************************************************************/

/**************************************************************************************************/

TEST_CASE("ZUID parsing, comparison, and assignment") {
    const std::string first_text("baadf00d-cafe-1337-d00d-feeddeadbeef");
    const std::string second_text("baadf00d-feed-dead-beef-1337cafed00d");
    const std::string third_text("feeddead-beef-a7da-1337-cafed00d0000");
    const adobe::zuid_t first(first_text);
    const adobe::zuid_t second(second_text.c_str());
    adobe::zuid_t third(third_text);

    CHECK(first.str() == first_text);
    CHECK(second.c_str() == second_text);
    CHECK(first == adobe::zuid_t(first_text.c_str()));
    CHECK(first != second);
    CHECK(third != first);
    CHECK(third != second);

    third = first;
    CHECK(third == first);
    CHECK(third != adobe::zuid_t(third_text));
    CHECK(adobe::zuid_t::null.str() == "00000000-0000-0000-0000-000000000000");
}

TEST_CASE("ZUID name-based identifiers are deterministic and sortable") {
    const adobe::zuid_t domain("baadf00d-cafe-1337-d00d-feeddeadbeef");
    std::vector<adobe::zuid_t> values;
    for (const auto* name :
         {"Ted,", "Something", "is", "definitely", "afoot", "at", "the", "Circle", "K"}) {
        values.emplace_back(domain, name);
    }
    const auto original = values;
    CHECK(values.front() == adobe::zuid_t(domain, "Ted,"));
    CHECK(values.front() != values.back());
    adobe::sort(values);
    CHECK(std::ranges::is_sorted(values));
    CHECK(std::ranges::is_permutation(values, original));
}

TEST_CASE("ZUID generator returns a non-null identifier") {
    const adobe::zuid_t value;
    CHECK(value != adobe::zuid_t::null);
    CHECK(value.str().size() == 36);
}

TEST_CASE("ZUID parsing returns null when fields are missing") {
    for (const char* text : {"", "not-a-uuid", "baadf00d", "baadf00d-cafe-1337",
                             "baadf00d-cafe-1337-d00d-feeddeadbe"}) {
        CHECK(adobe::zuid_t(text) == adobe::zuid_t::null);
        CHECK(adobe::zuid_t(std::string(text)) == adobe::zuid_t::null);
    }
}
