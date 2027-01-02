/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/eve_parser.hpp>
#include <adobe/istream.hpp>
#include <array>
#include <exception>
#include <istream>
#include <stlab/algorithm/binary_search.hpp>

#include <algorithm>
#include <boost/range/end.hpp>

#include <adobe/array.hpp>
#include <adobe/cassert.hpp>
#include <adobe/dictionary.hpp>
#include <adobe/functional/operator.hpp>
#include <adobe/implementation/token.hpp>
#include <adobe/name.hpp>
#include <functional>
#include <string>

#include <adobe/expression_parser.hpp>
#include <utility>
#include <vector>

/**************************************************************************************************/

using namespace std;
using namespace std::placeholders;

/**************************************************************************************************/

namespace {

using namespace adobe;

/**************************************************************************************************/

constexpr static_name_t constant_k = "constant"_name;
constexpr static_name_t interface_k = "interface"_name;
constexpr static_name_t layout_k = "layout"_name;
constexpr static_name_t logic_k = "logic"_name;
constexpr static_name_t relate_k = "relate"_name;
constexpr static_name_t unlink_k = "unlink"_name;
constexpr static_name_t view_k = "view"_name;
constexpr static_name_t when_k = "when"_name;

constexpr auto keyword_table = std::to_array<static_name_t>(
    {constant_k, interface_k, layout_k, logic_k, relate_k, unlink_k, view_k, when_k});

/**************************************************************************************************/

auto keyword_lookup(const name_t& name) -> bool {
    using namespace adobe;

#ifndef NDEBUG
    static bool inited = false;
    if (!inited) {
        ADOBE_ASSERT(std::ranges::is_sorted(keyword_table, std::less<>{}));
        inited = true;
    }
#endif

    return stlab::binary_find(keyword_table, name, adobe::less(), constructor<name_t>()) !=
           boost::end(keyword_table);
}

/**************************************************************************************************/

class eve_parser : public expression_parser {
public:
    using position_t = eve_callback_suite_t::position_t;

    eve_parser(eve_callback_suite_t assembler, std::istream& in, const line_position_t& position) :
        expression_parser(in, position), assembler_m(std::move(assembler)) {
        set_keyword_extension_lookup(
            [](auto&& PH1) -> auto { return keyword_lookup(std::forward<decltype(PH1)>(PH1)); });

        ADOBE_ASSERT(assembler_m.add_view_proc_m);
        //  ADOBE_ASSERT(assembler_m.add_cell_proc_m); Only required if you have a sheet state.
    }

    void parse(const position_t&);

private:
    using relation_t = eve_callback_suite_t::relation_t;
    using relation_set_t = std::vector<relation_t>;

    auto is_layout_specifier(const position_t&) -> bool;
    auto is_qualified_cell_decl() -> bool;

    auto is_interface_set_decl() -> bool;
    auto is_constant_set_decl() -> bool;
    auto is_logic_set_decl() -> bool;

    auto is_interface_cell_decl(const string& detailed) -> bool;
    auto is_constant_cell_decl(const string& detailed) -> bool;
    auto is_logic_cell_decl(const string& detailed) -> bool;

    auto is_relate_decl(line_position_t& position, array_t& expression, relation_set_t&, string&)
        -> bool;
    auto is_relate_expression_decl(relation_t&) -> bool;
    auto is_named_decl(name_t& cell_name, line_position_t& position, array_t& expression, string&)
        -> bool;

    // bool is_cell_decl(eve_callback_suite_t::cell_type_t);
    auto is_initializer(line_position_t& position, array_t& expression) -> bool;
    auto is_conditional(line_position_t& position, array_t& expression) -> bool;

    auto is_define_expression(line_position_t&, array_t&) -> bool;

    void require_end_statement(string&);
    auto is_view_definition(const position_t&) -> bool;
    auto is_view_statement_sequence(const position_t&) -> bool;
    auto is_view_class_decl(name_t& class_name, array_t& arguments) -> bool;
    void require_view_statement_list(const position_t&);

    using set_decl_t = bool (eve_parser::*)(const string& detailed);
    auto is_set_decl(name_t, set_decl_t) -> bool;

    eve_callback_suite_t assembler_m;
};

/**************************************************************************************************/

void eve_parser::parse(const position_t& position) {
    if (!is_layout_specifier(position)) throw_exception("layout specifier required");
}

/**************************************************************************************************/

auto eve_parser::is_layout_specifier(const position_t& position) -> bool {
    /* REVISIT (sparent) : Top level block is ignored. */

    using namespace adobe;

    is_token(lead_comment_k);

    if (!is_keyword(layout_k)) return false;

    require_token(identifier_k);
    require_token(open_brace_k);

    while (is_qualified_cell_decl()) {
    };

    if (assembler_m.finalize_sheet_proc_m) assembler_m.finalize_sheet_proc_m();

    require_keyword(view_k);
    if (!is_view_definition(position)) throw_exception("view definition required");
    require_token(close_brace_k);
    is_token(trail_comment_k);
    return true;
}

/**************************************************************************************************/

auto eve_parser::is_qualified_cell_decl() -> bool {
    return is_interface_set_decl() || is_constant_set_decl() || is_logic_set_decl();
}

/**************************************************************************************************/

auto eve_parser::is_set_decl(name_t token, set_decl_t set_decl) -> bool {
    if (!is_keyword(token)) return false;

    require_token(colon_k);

    while (true) {
        string detailed;
        (void)is_lead_comment(detailed);
        if (!(this->*set_decl)(detailed)) break;
    }

    return true;
}

/**************************************************************************************************/

//  output_set_decl         = "output"      ":" { [lead_comment] output_cell_decl }.
auto eve_parser::is_interface_set_decl() -> bool {
    return is_set_decl(interface_k, &eve_parser::is_interface_cell_decl);
}

/**************************************************************************************************/

//  constant_set_decl       = "constant"    ":" { [lead_comment] constant_cell_decl }.
auto eve_parser::is_constant_set_decl() -> bool {
    return is_set_decl(constant_k, &eve_parser::is_constant_cell_decl);
}

/**************************************************************************************************/

//  logic_set_decl          = "logic"       ":" { [lead_comment] logic_cell_decl }.
auto eve_parser::is_logic_set_decl() -> bool {
    return is_set_decl(logic_k, &eve_parser::is_logic_cell_decl);
}

/**************************************************************************************************/

//  interface_cell_decl     = ["unlink"] identifier [initializer] [define_expression] end_statement.
auto eve_parser::is_interface_cell_decl(const string& detailed) -> bool {
    name_t cell_name;
    array_t initializer, expression;
    line_position_t initializer_position, expression_position;
    string brief;

    bool linked(!is_keyword(unlink_k));

    if (!is_identifier(cell_name)) return false;

    (void)is_initializer(initializer_position, initializer);

    (void)is_define_expression(expression_position, expression);

    require_end_statement(brief);

    assembler_m.add_interface_proc_m(cell_name, linked, initializer_position, initializer,
                                     expression_position, expression, brief, detailed);

    return true;
}

/**************************************************************************************************/

//  constant_cell_decl      = identifier initializer end_statement.
auto eve_parser::is_constant_cell_decl(const string& detailed) -> bool {
    name_t cell_name;
    line_position_t position;
    array_t initializer;
    string brief;

    if (!is_identifier(cell_name)) return false;
    if (!is_initializer(position, initializer)) throw_exception("initializer required");
    require_end_statement(brief);

    assembler_m.add_cell_proc_m(eve_callback_suite_t::constant_k, cell_name, position, initializer,
                                brief, detailed);

    return true;
}

/**************************************************************************************************/

#if 0
// cell_decl                = [lead_comment] identifier initializer end_statement.
bool eve_parser::is_cell_decl(eve_callback_suite_t::cell_type_t type)
{
    using namespace adobe;

    std::string     detailed;
    std::string     brief;
    name_t          cell_name;
    line_position_t position;
    array_t         initializer;

    (void)is_lead_comment(detailed);
    if (!is_identifier(cell_name)) return false;
    if (!is_initializer(position, initializer)) throw_exception("initializer required");
    require_end_statement(brief);
    
    assembler_m.add_cell_proc_m(type, cell_name, position, initializer, brief, detailed);

    return true;
}
#endif

/**************************************************************************************************/

//  logic_cell_decl         = named_decl | relate_decl.
auto eve_parser::is_logic_cell_decl(const string& detailed) -> bool {
    name_t cell_name;
    line_position_t position;
    array_t expression;
    string brief;

    relation_set_t relations;

    if (is_named_decl(cell_name, position, expression, brief)) {
        assembler_m.add_cell_proc_m(eve_callback_suite_t::logic_k, cell_name, position, expression,
                                    brief, detailed);
        return true;
    } else if (is_relate_decl(position, expression, relations, brief)) {
        assembler_m.add_relation_proc_m(position, expression, &relations.front(),
                                        &relations.front() + relations.size(), brief, detailed);
        return true;
    }
    return false;
}

/**************************************************************************************************/

//  relate_decl             = [conditional] "relate" "{" relate_expression relate_expression {
// relate_expression } "}" [trail_comment]
auto eve_parser::is_relate_decl(line_position_t& position,
                                array_t& expression,
                                relation_set_t& relation_set,
                                string& brief) -> bool {
    /*
     REVISIT (sparent) : A relation_set_t needs a position independent of the continitional
     expression in order to report overconstraints. Here we "fudge" and reuse the conditional
     expression for this purpose.
     */
    bool conditional(is_conditional(position, expression));

    if (!is_keyword(relate_k)) {
        if (conditional) throw_exception("relate required");
        return false;
    }

    if (!conditional) position = next_position();

    require_token(open_brace_k);

    relation_t relation_1;
    relation_t relation_2;

    if (!is_relate_expression_decl(relation_1) || !is_relate_expression_decl(relation_2)) {
        throw_exception("minimum two relate_expression required");
    }

    relation_set.push_back(relation_1);
    relation_set.push_back(relation_2);

    relation_1.expression_m.clear();
    while (is_relate_expression_decl(relation_1)) {
        relation_set.push_back(relation_1);
        relation_1.expression_m.clear();
    }

    require_token(close_brace_k);

    (void)is_trail_comment(brief);

    return true;
}

/**************************************************************************************************/

//  relate_expression       = [lead_comment] identifier { "," identifier } define_expression
//                              end_statement.
auto eve_parser::is_relate_expression_decl(relation_t& relation) -> bool {
    (void)is_lead_comment(relation.detailed_m);

    name_t cell_name;
    if (!is_identifier(cell_name)) return false;
    relation.name_set_m.push_back(cell_name);

    while (is_token(comma_k)) {
        if (!is_identifier(cell_name)) throw_exception("identifier required");
        relation.name_set_m.push_back(cell_name);
    }

    if (!is_define_expression(relation.position_m, relation.expression_m))
        throw_exception("define_expression required");
    require_end_statement(relation.brief_m);
    return true;
}

/**************************************************************************************************/

//  named_decl              = identifier define_expression end_statement.
auto eve_parser::is_named_decl(name_t& cell_name,
                               line_position_t& position,
                               array_t& expression,
                               string& brief) -> bool {
    if (!is_identifier(cell_name)) return false;
    if (!is_define_expression(position, expression)) throw_exception("define_expression required");
    require_end_statement(brief);
    return true;
}

/**************************************************************************************************/

// initializer              = ":" expression.
auto eve_parser::is_initializer(line_position_t& position, array_t& expression) -> bool {
    using namespace adobe;

    if (!is_token(colon_k)) return false;

    position = next_position();
    require_expression(expression);

    return true;
}

/**************************************************************************************************/

//  define_expression       = "<==" expression.
auto eve_parser::is_define_expression(line_position_t& position, array_t& expression) -> bool {
    if (!is_token(is_k)) return false;

    position = next_position();
    require_expression(expression);
    return true;
}

/**************************************************************************************************/

//  conditional = "when" "(" expression ")".

auto eve_parser::is_conditional(line_position_t& position, array_t& expression) -> bool {
    if (!is_keyword(when_k)) return false;

    require_token(open_parenthesis_k);

    position = next_position();

    require_expression(expression);
    require_token(close_parenthesis_k);

    return true;
}

/**************************************************************************************************/

// end_statement            = ";" [trail_comment].
void eve_parser::require_end_statement(string& brief) {
    require_token(semicolon_k);
    (void)is_trail_comment(brief);
}

/**************************************************************************************************/

auto eve_parser::is_view_definition(const position_t& location) -> bool {
    using namespace adobe;

    string detailed;
    string brief;
    name_t class_name;
    array_t arguments;

    (void)is_lead_comment(detailed);

    // Report any errors in calling the client at the start of the class decl.
    line_position_t line_position = next_position();

    if (!is_view_class_decl(class_name, arguments)) return false;

    bool leaf(is_token(semicolon_k));

    (void)is_trail_comment(brief);

    position_t node_location;

    try {
        node_location = assembler_m.add_view_proc_m(location, line_position, class_name, arguments,
                                                    brief, detailed);
    } catch (const std::exception& error) {
        throw stream_error_t(error, line_position);
    }

    if (!leaf) {
        require_view_statement_list(node_location);
    }

    return true;
}

/**************************************************************************************************/

auto eve_parser::is_view_statement_sequence(const position_t& location) -> bool {
    while (is_view_definition(location)) {
    }
    return true;
}

/**************************************************************************************************/

auto eve_parser::is_view_class_decl(name_t& class_name, array_t& arguments) -> bool {
    using namespace adobe;

    if (!is_identifier(class_name)) return false;

    require_token(open_parenthesis_k);
    if (!is_named_argument_list(arguments)) push_back(arguments, dictionary_t());
    require_token(close_parenthesis_k);

    return true;
}

/**************************************************************************************************/

void eve_parser::require_view_statement_list(const position_t& location) {
    using namespace adobe;

    require_token(open_brace_k);
    is_view_statement_sequence(location);
    require_token(close_brace_k);
}

/**************************************************************************************************/

} // namespace

namespace adobe {

/**************************************************************************************************/

auto parse(std::istream& in,
           const line_position_t& line_position,
           const eve_callback_suite_t::position_t& position,
           const eve_callback_suite_t& assembler) -> line_position_t {
    eve_parser parser(assembler, in, line_position);
    try {
        parser.parse(position);
    } catch (const stream_error_t&) {
        throw;
    } catch (const exception& error) {
        throw stream_error_t(error, parser.next_position());
    }
    return parser.next_position();
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/
