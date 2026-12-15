/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <numbers>
#include <sstream>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <adobe/array.hpp>
#include <adobe/dictionary.hpp>
#include <adobe/empty.hpp>
#include <adobe/name.hpp>
#include <adobe/serializable.hpp>

/**************************************************************************************************/

TEST_CASE("serializable") {
    using namespace adobe;
    using namespace adobe::literals;

    std::ostringstream output;
    output << serializable_t(42) << '\n';
    output << serializable_t(bool()) << '\n';
    output << serializable_t(true) << '\n';
    output << serializable_t(dictionary_t()) << '\n';
    output << serializable_t(std::numbers::pi) << '\n';
    output << serializable_t(empty_t()) << '\n';
    output << serializable_t(name_t()) << '\n';
    output << serializable_t(name_t("name_t")) << '\n';
    output << serializable_t("const char*") << '\n';
    output << serializable_t(std::string("std::string")) << '\n';
    output << serializable_t(array_t()) << '\n';

    dictionary_t dict;

    dict["key"_name].assign("value");

    output << serializable_t(std::cref(dict)) << '\n';

    array_t array;

    push_back(array, "value");

    output << serializable_t(std::cref(array)) << '\n';
    CHECK(output.str().starts_with("42\nfalse\ntrue\n"));
    CHECK(output.str().find("name_t") != std::string::npos);
    CHECK(output.str().find("const char*") != std::string::npos);
    CHECK(output.str().find("std::string") != std::string::npos);
}

/**************************************************************************************************/

/**************************************************************************************************/
