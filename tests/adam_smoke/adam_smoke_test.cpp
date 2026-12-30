/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/istream.hpp>
#include <adobe/istream_fwd.hpp>
#include <doctest/doctest.h>

#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>

#include <adobe/adam.hpp>
#include <adobe/adam_evaluate.hpp>
#include <adobe/adam_parser.hpp>
#include <adobe/any_regular.hpp>
#include <adobe/array.hpp>
#include <adobe/dictionary.hpp>
#include <adobe/expression_parser.hpp>
#include <adobe/name.hpp>
#include <adobe/unicode.hpp>
#include <adobe/virtual_machine.hpp>

#include <adobe/iomanip_asl_cel.hpp>
#include <stdexcept>
#include <string>

/**************************************************************************************************/

using namespace std::placeholders;

/**************************************************************************************************/

namespace fs = std::filesystem;

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

auto read_dictionary(const fs::path& filepath) -> adobe::dictionary_t {
    std::ifstream input_file(filepath.native().c_str());
    adobe::expression_parser parser(input_file, adobe::line_position_t("input dictionary"));
    adobe::array_t expression;

    if (!input_file.is_open()) {
        std::cout << "Could not open \"";

        auto path{filepath.native()};
        adobe::copy_utf<char>(begin(path), end(path), std::ostream_iterator<char>(std::cout, ""));

        std::cout << "\"!\n";

        throw std::runtime_error("file error");
    }

    parser.require_expression(expression);

    adobe::virtual_machine_t machine;

    machine.evaluate(expression);

    return machine.back().cast<adobe::dictionary_t>();
}

/**************************************************************************************************/

void read_sheet(const fs::path& filepath, adobe::sheet_t& sheet) {
    std::ifstream input_file(filepath.native().c_str());

    if (!input_file.is_open()) {
        std::cout << "Could not open \"";

        auto path{filepath.native()};
        adobe::copy_utf<char>(begin(path), end(path), std::ostream_iterator<char>(std::cout, ""));

        std::cout << "\"!\n";

        throw std::runtime_error("file error");
    }

    try {
        // set up adam sheet
        auto native_path{filepath.native()};
        std::string path;
        adobe::copy_utf<char>(begin(native_path), end(native_path), std::back_inserter(path));
        adobe::parse(input_file, adobe::line_position_t(path.c_str()), adobe::bind_to_sheet(sheet));
    } catch (const adobe::stream_error_t& error) {
        std::cerr << "adobe:: "
                  << ": " << format_stream_error(error) << "\n";

        throw;
    }
}

/**************************************************************************************************/

auto compare_arrays(const adobe::array_t& a, const adobe::array_t& b) -> bool {
/*
    NOTE (sparent) : If we have precision loss due to serialization I would like to know about
    and fix it - so we simply compare the arrays directly here.
*/
#if 0
    /*
        This is in place to handle precision loss due to serialization --
        serialize both (so the loss is the same, ideally) and see if the
        strings are the same. Consider a more efficient means at some point.
    */

    std::stringstream a_str;
    std::stringstream b_str;

    a_str << adobe::begin_asl_cel << a << adobe::end_asl_cel;
    b_str << adobe::begin_asl_cel << b << adobe::end_asl_cel;

    return a_str.str() == b_str.str();
#endif
    return a == b;
}

/**************************************************************************************************/

auto test_sheet(const fs::path& root) -> bool {
    using namespace adobe::literals;

    bool success(true);
    const fs::path& sheet_path(root);
    fs::path input_path(root.string() + "i");
    adobe::sheet_t sheet;
    adobe::dictionary_t input;
    adobe::dictionary_t contributing;
    adobe::any_regular_t sheet_value;
    adobe::any_regular_t input_value;

    // Connect the virtual machine to the sheet.

    sheet.machine_m.set_variable_lookup([ObjectPtr = &sheet](auto&& PH1) -> auto {
        return ObjectPtr->get(std::forward<decltype(PH1)>(PH1));
    });

    read_sheet(sheet_path, sheet);

    input = read_dictionary(input_path);

    // get contributing cells array
    contributing = get_value(input, "contributing"_name).cast<adobe::dictionary_t>();

    // get expected value array
    input_value = get_value(input, "value"_name);

    sheet.update();

    for (adobe::dictionary_t::const_iterator first(contributing.begin()), last(contributing.end());
         first != last; ++first) {
        adobe::name_t cell(first->first);
        adobe::any_regular_t value(first->second);

        std::cout << "Setting Cell '" << cell.c_str() << "' to " << adobe::begin_asl_cel << value
                  << adobe::end_asl_cel << '\n';

        sheet.set(cell, value);
    }

    sheet.update();

    // get calculated value array
    sheet_value = sheet.inspect(adobe::parse_adam_expression(std::string("result")));

    // compare and show interesting results
    if (compare_arrays(input_value.cast<adobe::array_t>(), sheet_value.cast<adobe::array_t>())) {
        std::cout << "*** PASS *** Expected value calculated!\n";
    } else {
        std::cout << "*** FAIL *** Values are different...\n";
        std::cout << "Expected Value:\n";
        std::cout << '\t' << adobe::begin_asl_cel << input_value << adobe::end_asl_cel;
        std::cout << "Calculated Value:\n";
        std::cout << '\t' << adobe::begin_asl_cel << sheet_value << adobe::end_asl_cel;

        success = false;
    }

    return success;
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

TEST_CASE("Adam sheet computes the expected roundtrip result") {
    CHECK(test_sheet(fs::path(__FILE__).parent_path() / "rtd.adm"));
}
