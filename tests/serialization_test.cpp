/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <sstream>

#include <adobe/array.hpp>
#include <adobe/dictionary.hpp>
#include <adobe/empty.hpp>
#include <adobe/iomanip_asl_cel.hpp>
#include <adobe/iomanip_javascript.hpp>
#include <adobe/iomanip_pdf.hpp>
#include <adobe/iomanip_xml.hpp>
#include <adobe/name.hpp>

struct unknown_type_t {};

bool operator==(const unknown_type_t&, const unknown_type_t&) { return true; }

bool operator!=(const unknown_type_t&, const unknown_type_t&) { return false; }

TEST_CASE("serialization formats retain values and format-specific escaping") {
    using namespace adobe;

    dictionary_t test;
    dictionary_t::value_type one_dict_value("favorite_number"_name, any_regular_t(42));

    test["array_empty"_name] = any_regular_t(array_t());
    test["array_one"_name] = any_regular_t(array_t(1, any_regular_t(42)));
    test["array_many"_name] = any_regular_t(array_t(3, any_regular_t(42)));
    test["bool"_name] = any_regular_t(true);
    test["dictionary_empty"_name] = any_regular_t(dictionary_t());
    test["dictionary_one"_name] =
        any_regular_t(dictionary_t(&one_dict_value, boost::next(&one_dict_value)));
    test["double"_name] = any_regular_t(3.14159265);
    test["empty"_name] = any_regular_t(empty_t());
    test["integer"_name] = any_regular_t(42);
    test["name"_name] = any_regular_t("test_name"_name);
    test["string_safe"_name] = any_regular_t(std::string("Hello, world!"));
    test["string_unsafe"_name] = any_regular_t(std::string("\" ' \n"));
    test["unknown"_name] = any_regular_t(unknown_type_t());

    std::ostringstream stream;
    SUBCASE("ASL CEL") {
        stream << begin_asl_cel << test << end_asl_cel;
        CHECK(stream.str().find("array_many: [ 42, 42, 42 ]") != std::string::npos);
        CHECK(stream.str().find("favorite_number: 42") != std::string::npos);
        CHECK(stream.str().find("name: @test_name") != std::string::npos);
        CHECK(stream.str().find("xml_unescape(\"&quot; &apos; &lf;\")") != std::string::npos);
    }
    SUBCASE("unsafe ASL CEL") {
        stream << begin_asl_cel_unsafe << test << end_asl_cel_unsafe;
        CHECK(stream.str().find("array_many: [ 42, 42, 42 ]") != std::string::npos);
        CHECK(stream.str().find("favorite_number: 42") != std::string::npos);
        CHECK(stream.str().find("string_unsafe: \"\" ' \n\"") != std::string::npos);
    }
    SUBCASE("XML") {
        stream << begin_xml << test << end_xml;
        CHECK(stream.str().find("<key>favorite_number</key>") != std::string::npos);
        CHECK(stream.str().find("<integer>42</integer>") != std::string::npos);
        CHECK(stream.str().find("<ident>test_name</ident>") != std::string::npos);
        CHECK(stream.str().find("<string>&quot; &apos; &lf;</string>") != std::string::npos);
    }
    SUBCASE("PDF") {
        stream << begin_pdf << test << end_pdf;
        CHECK(stream.str().find("/array_many [ 42 42 42 ]") != std::string::npos);
        CHECK(stream.str().find("/favorite_number 42") != std::string::npos);
        CHECK(stream.str().find("/name /test_name") != std::string::npos);
        CHECK(stream.str().find("/string_safe (Hello, world!)") != std::string::npos);
    }
    SUBCASE("JavaScript") {
        stream << begin_javascript << test << end_javascript;
        CHECK(stream.str().find("array_many: [ 42, 42, 42 ]") != std::string::npos);
        CHECK(stream.str().find("favorite_number: 42") != std::string::npos);
        CHECK(stream.str().find("name: new name('test_name')") != std::string::npos);
        CHECK(stream.str().find("string_safe: 'Hello, world!'") != std::string::npos);
    }
    CHECK(stream.str().find("unknown") != std::string::npos);
}
