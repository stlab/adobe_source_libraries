/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_XML_LEX_HPP
#define ADOBE_XML_LEX_HPP

/**************************************************************************************************/

#include <adobe/config.hpp>

#include <adobe/implementation/lex_shared.hpp>
#include <adobe/implementation/xml_lex_fwd.hpp>
#include <adobe/implementation/xml_token.hpp>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

class xml_lex_t : lex_base_t<2, xml_lex_token_set_t> {
    using _super = lex_base_t<2, xml_lex_token_set_t>;

public:
    using token_type = _super::token_type;

    xml_lex_t(uchar_ptr_t first, uchar_ptr_t last, const line_position_t& position);

    xml_lex_t(const xml_lex_t& rhs);

    auto get() -> const token_type& { return _super::get_token(); }

    void putback() { _super::putback_token(); }

    auto next_position() -> const line_position_t& { return _super::next_position(); }

    void set_skip_white_space(bool skip) { return _super::set_skip_white_space(skip); }

#if !defined(ADOBE_NO_DOCUMENTATION)
private:
    using pos_type = std::istream::pos_type;

    void parse_token();

    auto is_processing_instruction(token_type& result) -> bool;
    auto is_comment(token_type& result) -> bool;
    auto is_tag_open(token_type& result) -> bool;
    auto is_tag_close(token_type& result) -> bool;
    auto is_name(token_type& result) -> bool;
    auto is_equals(token_type& result) -> bool;
    auto is_att_value(token_type& result) -> bool;
    auto is_char_data(token_type& result) -> bool;
    auto is_reference(token_type& result) -> bool;

    auto is_name_start_char() -> bool;
    auto is_name_char() -> bool;

    bool name_possible_m = false; // names only possible within tags
#endif                            // !defined(ADOBE_NO_DOCUMENTATION)
};

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
