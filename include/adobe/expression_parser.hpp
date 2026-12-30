/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_EXPRESSION_PARSER_HPP
#define ADOBE_EXPRESSION_PARSER_HPP

#include <adobe/config.hpp>

#include <adobe/array_fwd.hpp>
#include <adobe/dictionary_fwd.hpp>
#include <adobe/implementation/lex_stream_fwd.hpp>
#include <adobe/istream.hpp>

#include <boost/noncopyable.hpp>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

/*! \defgroup expression_language Expression grammar

Underlying the language for Adam and Eve is a common, simple, expression language. The language
supports

\code

expression                  = or_expression ["?" expression ":" expression].

or_expression               = and_expression { "||" and_expression }.
and_expression              = bitwise_or_expression { "&&" bitwise_or_expression }.
bitwise_or_expression       = bitwise_xor_expression { "|" bitwise_xor_expression }.
bitwise_xor_expression      = bitwise_and_expression { "^" bitwise_and_expression }.
bitwise_and_expression      = equality_expression { "&" equality_expression }.
equality_expression         = relational_expression { ("==" | "!=") relational_expression }.
relational_expression       = bitshift_expression { ("<" | ">" | "<=" | ">=") bitshift_expression }.
bitshift_expression         = additive_expression { ("<<" | ">>") additive_expression }.
additive_expression         = multiplicative_expression { ("+" | "-") multiplicative_expression }.
multiplicative_expression   = unary_expression { ("*" | "/" | "%") unary_expression }.

unary_expression            = postfix_expression | (unary_operator unary_expression).
unary_operator              = "+" | "-" | "!" | "~".

postfix_expression          = primary_expression { ("[" expression "]") | ("." identifier) }.

primary_expression          = name | number | boolean | string | "empty" | array | dictionary
                                | variable_or_fuction | ( "(" expression ")" ).

variable_or_function        = identifier ["(" [argument_expression_list] ")"].

array                       = "[" [argument_list] "]".
dictionary                  = "{" [named_argument_list] "}".

argument_expression_list    = named_argument_list | argument_list.

argument_list               = expression { "," expression }.
named_argument_list         = named_argument { "," named_argument }.
named_argument              = identifier ":" expression.

name                        = "@" (identifier | keyword).
boolean                     = "true" | "false".

\endcode

*/

/**************************************************************************************************/

class expression_parser : public boost::noncopyable {
public:
    expression_parser(std::istream& in, const line_position_t& position);

    ~expression_parser();

    auto next_position() -> const line_position_t&;

    void set_keyword_extension_lookup(const keyword_extension_lookup_proc_t& proc);

    void set_comment_bypass(bool bypass);

    //  expression = or_expression ["?" expression ":" expression].
    auto is_expression(array_t&) -> bool;
    void require_expression(array_t&);

    //  or_expression = and_expression { "||" and_expression }.
    auto is_or_expression(array_t&) -> bool;

    //  and_expression = bitwise_or_expression { "&&" bitwise_or_expression }.
    auto is_and_expression(array_t&) -> bool;

    //  bitwise_or_expression = bitwise_xor_expression { "|" bitwise_xor_expression }.
    auto is_bitwise_or_expression(array_t&) -> bool;

    //  bitwise_xor_expression = bitwise_and_expression { "^" bitwise_and_expression }.
    auto is_bitwise_xor_expression(array_t&) -> bool;

    //  bitwise_and_expression = equality_expression { "&" equality_expression }.
    auto is_bitwise_and_expression(array_t&) -> bool;

    //  equality_expression = relational_expression { ("==" | "!=") relational_expression }.
    auto is_equality_expression(array_t&) -> bool;

    //  relational_expression = bitshift_expression { ("<" | ">" | "<=" | ">=") bitshift_expression
    //  }.
    auto is_relational_expression(array_t&) -> bool;

    //  bitshift_expression = additive_expression { ("<<" | ">>") additive_expression }.
    auto is_bitshift_expression(array_t&) -> bool;

    //  additive_expression = multiplicative_expression { ("+" | "-") multiplicative_expression }.
    auto is_additive_expression(array_t&) -> bool;

    //  multiplicative_expression = unary_expression { ("*" | "/" | "%" | "div") unary_expression }.
    auto is_multiplicative_expression(array_t&) -> bool;

    //  unary_expression = postfix_expression | (unary_operator unary_expression).
    auto is_unary_expression(array_t&) -> bool;

    //  unary_operator = "+" | "-" | "!" | "~".
    auto is_unary_operator(name_t&) -> bool;

    //  postfix_expression = primary_expression { ("[" expression "]") | ("." identifier) }.
    auto is_postfix_expression(array_t&) -> bool;

    //  primary_expression = name | number | boolean | string | "empty" | array | dictionary
    //      | variable_or_function | ( "(" expression ")" ).
    auto is_primary_expression(array_t&) -> bool;

    //  variable_or_function = identifier ["(" [argument_expression_list] ")"].
    auto is_variable_or_function(array_t&) -> bool;

    //  argument_expression_list = named_argument_list | argument_list.
    auto is_argument_expression_list(array_t&) -> bool;

    //  array = "[" [argument_list] "]".
    auto is_array(array_t&) -> bool;

    //  dictionary = "{" [named_argument_list] "}".
    auto is_dictionary(array_t&) -> bool;

    //  argument_list = expression { "," expression }.
    auto is_argument_list(array_t&) -> bool;

    //  named_argument_list = named_argument { "," named_argument }.
    auto is_named_argument_list(array_t&) -> bool;

    //  named_argument = ident ":" expression.
    auto is_named_argument(array_t&) -> bool;

    //  name = "@" (identifier | keyword).
    auto is_name(any_regular_t&) -> bool;

    //  boolean = "true" | "false".
    auto is_boolean(any_regular_t&) -> bool;

    //  lexical tokens:

    auto is_identifier(name_t&) -> bool;
    auto is_lead_comment(std::string&) -> bool;
    auto is_trail_comment(std::string&) -> bool;

    /*
        REVISIT (sparent) : We should provide a protected call to get the token stream and allow
        subclasses to access it directly - but for now we'll stick with the law of Demiter.
    */

    void throw_exception(const char* errorString);
    void throw_exception(const name_t& found, const name_t& expected);
    auto is_token(name_t tokenName) -> bool;

protected:
    auto get_token() -> const stream_lex_token_t&;
    void putback();

    auto is_token(name_t tokenName, any_regular_t& tokenValue) -> bool;
    void require_token(name_t tokenName, any_regular_t& tokenValue);
    void require_token(name_t tokenName);
    auto is_keyword(name_t keywordName) -> bool;
    void require_keyword(name_t keywordName);

private:
    class implementation;
    implementation* object;
};

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
