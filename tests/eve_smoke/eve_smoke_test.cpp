/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <adobe/dictionary.hpp>
#include <adobe/eve.hpp>
#include <adobe/eve_evaluate.hpp>
#include <adobe/eve_parser.hpp>
#include <adobe/iomanip_asl_cel.hpp>
#include <adobe/name.hpp>
#include <adobe/unicode.hpp>

/**************************************************************************************************/

using namespace std::placeholders;

/**************************************************************************************************/

namespace {

/**************************************************************************************************/
//
// position_t assemble( ... )
//
/// This function dumps the output of the eve parser to std::cout. It probably
/// should create all of the widgets demanded by the Eve file, but we're not
/// doing that for now.
///
/// \param      name            the name of the thing to make.
/// \param      parameters      the parameters for the thing to make.
///
/// \return     an any containing the created widget.
//
adobe::eve_callback_suite_t::position_t assemble(adobe::name_t name,
                                                 const adobe::dictionary_t& parameters,
                                                 std::vector<adobe::name_t>& views) {
    views.push_back(name);
#if defined(ADOBE_STD_SERIALIZATION)
    std::cout << adobe::begin_asl_cel << name << ' ' << parameters << adobe::end_asl_cel;
#endif

    return adobe::eve_callback_suite_t::position_t();
}

/**************************************************************************************************/
//
/// Ensure eve_t::print_debug() behaves as expected.
//
void test_print_debug() {
    std::stringstream result;
    const auto fail_test = [&result]() {
        std::cerr << "test_print_debug() failed\n" << result.str() << "\n";
        throw std::runtime_error("test_print_debug() failed");
    };

    adobe::eve_t eve;
    eve.print_debug(result);
    if (!result.str().empty()) {
        fail_test();
    }

    struct my_leaf {
        void measure(adobe::extents_t&) {}
        void place(const adobe::place_data_t&) {}
    };

    adobe::poly_placeable_t placeable_leaf{my_leaf()};

    eve.add_placeable(adobe::eve_t::iterator(), adobe::layout_attributes_t(), false, placeable_leaf,
                      false);

    eve.print_debug(result);

    // The exact string cannot be checked for because the name of the type
    // will vary from compiler to compiler. Even so, we can ensure the attribute
    // value are correct and in the right order.
    if (result.str().find("(left: 0, top: 0, width: 0, height: 0, horizontal: default, vertical: "
                          "default, placement: leaf);") == std::string::npos) {
        fail_test();
    }
}

/**************************************************************************************************/

//
// void testParse( std::string fileName )
//
/// Try to parse the given filename and see what the parser throws up.
///
/// \param      fileName        the name of the file to parse.
//
std::vector<adobe::name_t> testParse(const std::filesystem::path& fileName) {
    //
    // Open our input stream.
    //
    std::ifstream stream(fileName);

    if (!stream.is_open()) {
        std::stringstream err;

        err << "Could not open file: ";
        adobe::copy_utf<char>(fileName.native().begin(), fileName.native().end(),
                              std::ostream_iterator<char>(err));

        throw std::runtime_error(err.str());
    }

    //
    // Call the Eve parser.
    //

    adobe::sheet_t layout_sheet;

    const auto& native_path{fileName.native()};
    std::string path;
    adobe::copy_utf<char>(native_path.begin(), native_path.end(), std::back_inserter(path));

    std::vector<adobe::name_t> views;
    adobe::parse(stream, adobe::line_position_t(path.c_str()),
                 adobe::eve_callback_suite_t::position_t(),
                 adobe::bind_layout(std::bind(&assemble, _2, _3, std::ref(views)), layout_sheet,
                                    layout_sheet.machine_m));
    return views;
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

TEST_CASE("EVE parser assembles all views in the fixture") {
    using namespace adobe::literals;
    CHECK(testParse(std::filesystem::path(__FILE__).parent_path() / "default.eve") ==
          std::vector<adobe::name_t>{"dialog"_name, "row"_name, "button"_name, "column"_name,
                                     "button"_name});
}

TEST_CASE("EVE debug output describes empty and populated layouts") { test_print_debug(); }
