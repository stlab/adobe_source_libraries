/*
    Copyright 2006-2007 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
 */

/**************************************************************************************************/

#include <adobe/functional.hpp>
#include <adobe/implementation/lex_shared_fwd.hpp>
#include <adobe/istream.hpp>
#include <adobe/xml_parser.hpp>
#include <adobe/xstring.hpp>

#include <boost/lexical_cast.hpp>

#include <doctest/doctest.h>

#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

/**************************************************************************************************/

using namespace std::placeholders;

TEST_CASE("nested xstring contexts restore handlers without copying") {
    static_assert(std::is_nothrow_move_assignable_v<adobe::implementation::context_frame_t>);
    static_assert(std::is_nothrow_move_assignable_v<adobe::line_position_t>);
    static_assert(std::is_nothrow_move_assignable_v<adobe::attribute_set_t>);
    static_assert(
        std::is_nothrow_move_assignable_v<adobe::implementation::context_frame_t::store_t>);
    struct handler_t {
        explicit handler_t(bool& fail) : fail_m(&fail) {}
        handler_t(const handler_t& other) : fail_m(other.fail_m) {
            if (*fail_m) throw std::runtime_error("handler copy failed");
        }
        auto operator()(const adobe::token_range_t& entire,
                        const adobe::token_range_t&,
                        const adobe::attribute_set_t&,
                        const adobe::token_range_t&) const -> adobe::token_range_t {
            return entire;
        }
        bool* fail_m;
    };
    bool fail = false;
    const std::string markup = "<keep>value</keep>";
    const adobe::attribute_set_t attributes;
    adobe::xstring_context_t outer(attributes.begin(), attributes.end());
    outer.set_preorder_predicate([](const adobe::token_range_t&) -> bool { return true; });
    outer.set_element_handler(handler_t(fail));
    {
        adobe::xstring_context_t inner(attributes.begin(), attributes.end());
        inner.set_element_handler(adobe::xml_element_strip);
        // Enable the fault only a copying restoration would trigger.
        // NOLINTNEXTLINE(clang-analyzer-deadcode.DeadStores)
        fail = true;
    }
    CHECK(adobe::xstring(markup) == markup);
}

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

struct math_test_t {
    math_test_t() = default;

    long observed_m{0};
    long expected_m{0};
};

/**************************************************************************************************/

const char* const test_document_1 = "<math-test>\n"
                                    "	<expression>\n"
                                    "		<operand value=\"15\"/>\n"
                                    "		<operand value=\"10\"/>\n"
                                    "		<add/>\n"
                                    "	</expression>\n"
                                    "	<result value=\"25\"/>\n"
                                    "</math-test>";

const char* const test_document_2 = "<math-test>/n"
                                    "	<expression>/n"
                                    "		<operand value=\"3\"/>/n"
                                    "		<operand value=\"5\"/>/n"
                                    "		<multiply/>/n"
                                    "	</expression>/n"
                                    "	<result value=\"15\"/>/n"
                                    "</math-test>/n";

const char* const test_document_3 = "<?xml version=\"1.0\" encoding=\"utf8\" ?>\n"
                                    "<math-test>\n"
                                    "	<expression>\n"
                                    "		<operand value=\"2\"/>\n"
                                    "		<operand value=\"3\"/>\n"
                                    "		<expression>\n"
                                    "			<operand value=\"4\"/>\n"
                                    "			<operand value=\"5\"/>\n"
                                    "			<multiply/>\n"
                                    "		</expression>\n"
                                    "		<add/>\n"
                                    "		<multiply/>\n"
                                    "	</expression>\n"
                                    "	<result value=\"46\"/>\n"
                                    "</math-test>\n";

/**************************************************************************************************/

auto to_long(const adobe::token_range_t& value) -> long;

auto calculate_expression(const adobe::token_range_t& content) -> long;

auto document_content(const adobe::token_range_t& entire_element_range,
                      const adobe::token_range_t& name,
                      const adobe::attribute_set_t& attribute_set,
                      const adobe::token_range_t& value,
                      bool& passed) -> adobe::token_range_t;

auto test_content(const adobe::token_range_t& entire_element_range,
                  const adobe::token_range_t& name,
                  const adobe::attribute_set_t& attribute_set,
                  const adobe::token_range_t& value,
                  math_test_t& test) -> adobe::token_range_t;

auto expression_content(const adobe::token_range_t& entire_element_range,
                        const adobe::token_range_t& name,
                        const adobe::attribute_set_t& attribute_set,
                        const adobe::token_range_t& value,
                        std::vector<long>& stack) -> adobe::token_range_t;

auto run_test(const adobe::token_range_t& document, const adobe::line_position_t& line_position)
    -> bool;

/**************************************************************************************************/

} // anonymous namespace

TEST_CASE("XML parser evaluates addition") {
    CHECK(run_test(adobe::static_token_range(test_document_1),
                   adobe::line_position_t("test document 1")));
}

TEST_CASE("XML parser evaluates multiplication") {
    CHECK(run_test(adobe::static_token_range(test_document_2),
                   adobe::line_position_t("test document 2")));
}

TEST_CASE("XML parser evaluates nested expressions") {
    CHECK(run_test(adobe::static_token_range(test_document_3),
                   adobe::line_position_t("test document 3")));
}

namespace {

/**************************************************************************************************/

auto to_long(const adobe::token_range_t& value) -> long {
    const std::string value_string(value.first, value.second);

    return boost::lexical_cast<long>(value_string);
}

auto calculate_expression(const adobe::token_range_t& content) -> long {
    std::vector<long> value_stack;

    adobe::make_xml_parser(
        content.first, content.second, adobe::line_position_t("expression"),
        adobe::always_true<adobe::token_range_t>(),
        [&value_stack](auto&& PH1, auto&& PH2, auto&& PH3, auto&& PH4) -> auto {
            return expression_content(
                std::forward<decltype(PH1)>(PH1), std::forward<decltype(PH2)>(PH2),
                std::forward<decltype(PH3)>(PH3), std::forward<decltype(PH4)>(PH4), value_stack);
        },
        adobe::implementation::null_output_t())
        .parse_content();

    return value_stack.back();
}

auto document_content(const adobe::token_range_t& /*entire_element_range*/,
                      const adobe::token_range_t& name,
                      const adobe::attribute_set_t& /*attribute_set*/,
                      const adobe::token_range_t& value,
                      bool& passed) -> adobe::token_range_t {
    static const adobe::token_range_t math_test_token_k(adobe::static_token_range("math-test"));

    passed = false;

    if (adobe::token_range_equal(name, math_test_token_k)) {
        math_test_t test;

        adobe::make_xml_parser(
            value.first, value.second, adobe::line_position_t("math-test"),
            adobe::always_true<adobe::token_range_t>(),
            [&test](auto&& PH1, auto&& PH2, auto&& PH3, auto&& PH4) -> auto {
                return test_content(
                    std::forward<decltype(PH1)>(PH1), std::forward<decltype(PH2)>(PH2),
                    std::forward<decltype(PH3)>(PH3), std::forward<decltype(PH4)>(PH4), test);
            },
            adobe::implementation::null_output_t())
            .parse_content();

        if (test.observed_m == test.expected_m) passed = true;
    }

    return {};
}

auto test_content(const adobe::token_range_t& /*entire_element_range*/,
                  const adobe::token_range_t& name,
                  const adobe::attribute_set_t& attribute_set,
                  const adobe::token_range_t& value,
                  math_test_t& test) -> adobe::token_range_t {
    static const adobe::token_range_t expression_token_k(adobe::static_token_range("expression"));
    static const adobe::token_range_t result_token_k(adobe::static_token_range("result"));
    static const adobe::token_range_t value_attr_k(adobe::static_token_range("value"));

    if (adobe::token_range_equal(name, expression_token_k)) {
        test.observed_m = calculate_expression(value);
    } else if (adobe::token_range_equal(name, result_token_k)) {
        const adobe::token_range_t value_attr(attribute_set[value_attr_k]);

        if (0 == adobe::token_range_size(value_attr)) {
            throw std::runtime_error("result element is missing value attribute");
        }

        test.expected_m = to_long(value_attr);
    } else {
        throw std::runtime_error("unexpected element encountered in math-test");
    }

    return {};
}

auto expression_content(const adobe::token_range_t& /*entire_element_range*/,
                        const adobe::token_range_t& name,
                        const adobe::attribute_set_t& attribute_set,
                        const adobe::token_range_t& value,
                        std::vector<long>& stack) -> adobe::token_range_t {
    static const adobe::token_range_t expression_token_k(adobe::static_token_range("expression"));
    static const adobe::token_range_t operand_token_k(adobe::static_token_range("operand"));
    static const adobe::token_range_t add_token_k(adobe::static_token_range("add"));
    static const adobe::token_range_t multiply_token_k(adobe::static_token_range("multiply"));
    static const adobe::token_range_t value_attr_k(adobe::static_token_range("value"));

    if (adobe::token_range_equal(name, expression_token_k)) {
        stack.push_back(calculate_expression(value));
    } else if (adobe::token_range_equal(name, operand_token_k)) {
        const adobe::token_range_t value_attr(attribute_set[value_attr_k]);

        if (0 == adobe::token_range_size(value_attr)) {
            throw std::runtime_error("result element is missing value attribute");
        }

        stack.push_back(to_long(value_attr));
    } else if (adobe::token_range_equal(name, add_token_k)) {
        const long operand_a = stack.back();
        stack.pop_back();

        const long operand_b = stack.back();
        stack.pop_back();

        stack.push_back(operand_a + operand_b);
    } else if (adobe::token_range_equal(name, multiply_token_k)) {
        const long operand_a = stack.back();
        stack.pop_back();

        const long operand_b = stack.back();
        stack.pop_back();

        stack.push_back(operand_a * operand_b);
    } else {
        throw std::runtime_error("unexpected element encountered in expression");
    }

    return {};
}

auto run_test(const adobe::token_range_t& document, const adobe::line_position_t& line_position)
    -> bool {
    bool passed = false;

    adobe::make_xml_parser(
        document.first, document.second, line_position, adobe::always_true<adobe::token_range_t>(),
        [&passed](auto&& PH1, auto&& PH2, auto&& PH3, auto&& PH4) -> auto {
            return document_content(
                std::forward<decltype(PH1)>(PH1), std::forward<decltype(PH2)>(PH2),
                std::forward<decltype(PH3)>(PH3), std::forward<decltype(PH4)>(PH4), passed);
        },
        adobe::implementation::null_output_t())
        .parse_document();

    return passed;
}

/**************************************************************************************************/

} // anonymous namespace
