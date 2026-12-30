/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_ADAM_PARSER_IMPL_HPP
#define ADOBE_ADAM_PARSER_IMPL_HPP

#include <adobe/config.hpp>

#include <adobe/adam.hpp>
#include <adobe/adam_parser.hpp>
#include <adobe/expression_parser.hpp>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

class adam_parser : protected expression_parser {
public:
    adam_parser(std::istream& in, const line_position_t& position, adam_callback_suite_t callbacks);

    adam_parser(std::istream& in, const line_position_t& position);

    using expression_parser::require_expression; // Export is_expression for client

    //  translation_unit = { sheet_specifier }.
    void parse();

    //  sheet_specifier = [lead_comment] "sheet" identifier "{" { qualified_cell_decl } "}"
    // [trail_comment].
    auto is_sheet_specifier(name_t& name) -> bool;

    adam_callback_suite_t adam_callback_suite_m;

private:
    using relation_t = adam_callback_suite_t::relation_t;
    using relation_set_t = std::vector<relation_t>;

    //  qualified_cell_decl     = interface_set_decl | input_set_decl | output_set_decl
    //                              | constant_set_decl | logic_set_decl | invariant_set_decl
    //                              | external_set_decl.
    auto is_qualified_cell_decl() -> bool;

    //  interface_set_decl      = "interface"   ":" { [lead_comment] interface_cell_decl }.
    auto is_interface_set_decl() -> bool;
    //  input_set_decl          = "input"       ":" { [lead_comment] input_cell_decl }.
    auto is_input_set_decl() -> bool;
    //  output_set_decl         = "output"      ":" { [lead_comment] output_cell_decl }.
    auto is_output_set_decl() -> bool;
    //  constant_set_decl       = "constant"    ":" { [lead_comment] constant_cell_decl }.
    auto is_constant_set_decl() -> bool;
    //  logic_set_decl          = "logic"       ":" { [lead_comment] logic_cell_decl }.
    auto is_logic_set_decl() -> bool;
    //  invariant_set_decl      = "invariant"   ":" { [lead_comment] invariant_cell_decl }.
    auto is_invariant_set_decl() -> bool;
    //  external_set_decl       = "external"    ":" { [lead_comment] identifier end_statement }.
    auto is_external_set_decl() -> bool;

    //  interface_cell_decl     = ["unlink"] identifier [initializer] [define_expression]
    // end_statement.
    auto is_interface_cell_decl(const std::string& detailed) -> bool;
    //  input_cell_decl         = identifier [initializer] end_statement.
    auto is_input_cell_decl(const std::string& detailed) -> bool;
    //  output_cell_decl        = named_decl.
    auto is_output_cell_decl(const std::string& detailed) -> bool;
    //  constant_cell_decl      = identifier initializer end_statement.
    auto is_constant_cell_decl(const std::string& detailed) -> bool;
    //  logic_cell_decl         = named_decl | relate_decl.
    auto is_logic_cell_decl(const std::string& detailed) -> bool;
    //  invariant_cell_decl     = named_decl.
    auto is_invariant_cell_decl(const std::string& detailed) -> bool;

    //  relate_decl             = [conditional] "relate" "{" relate_expression relate_expression {
    // relate_expression } "}" [trail_comment].
    auto is_relate_decl(line_position_t& position,
                        array_t& expression,
                        relation_set_t&,
                        std::string&) -> bool;
    //  relate_expression       = [lead_comment] identifier { "," identifier } define_expression
    // end_statement.
    auto is_relate_expression_decl(relation_t&) -> bool;
    //  named_decl              = identifier define_expression end_statement.
    auto is_named_decl(name_t& cell_name,
                       line_position_t& position,
                       array_t& expression,
                       std::string&) -> bool;

    //  initializer             = ":" expression.
    auto is_initializer(line_position_t&, array_t& initializer) -> bool;
    //  conditional             = "when" "(" expression ")".
    auto is_conditional(line_position_t& position, array_t& expression) -> bool;
    //  define_expression       = "<==" expression.
    auto is_define_expression(line_position_t&, array_t&) -> bool;

    //  end_statement           = ";" [trail_comment].
    void require_end_statement(std::string& brief);

    using sheet_add_t = void (sheet_t::*)(name_t, const relation_t&);
    using set_decl_t = bool (adam_parser::*)(const std::string& detailed);

    auto is_logic_or_invariant_cell_decl(sheet_add_t) -> bool;
    auto is_set_decl(name_t, set_decl_t) -> bool;
};

/**************************************************************************************************/

auto adam_keyword_lookup(const name_t& name) -> bool;

/**************************************************************************************************/
} // namespace adobe

/**************************************************************************************************/

#endif
