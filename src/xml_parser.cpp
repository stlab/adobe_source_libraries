/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/implementation/expression_filter.hpp>
#include <adobe/implementation/lex_shared_fwd.hpp>
#include <adobe/name.hpp>
#include <adobe/xml_parser.hpp>

#include <adobe/unicode.hpp>
#include <boost/next_prior.hpp>
#include <cstdint>
#include <iterator>
#include <string>

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

auto to_token_range(std::uint32_t code) -> adobe::token_range_t {
    // REVISIT (fbrereto) : Allocation in this function needs to go

    if (code == 0) return {};

    std::string utf8;

    utf8.reserve(8);

    adobe::copy_utf<char>(&code, &code + 1, std::back_inserter(utf8));

    adobe::name_t utf8_name(utf8.c_str());

    auto name_ptr(reinterpret_cast<adobe::uchar_ptr_t>(utf8_name.c_str()));

    return {name_ptr, name_ptr + utf8.size()};
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

/**************************************************************************************************/

namespace adobe::implementation {

/**************************************************************************************************/

auto transform_reference(const adobe::token_range_t& reference) -> adobe::token_range_t try {
    return reference.first && *reference.first == '&' ?
               to_token_range(adobe::entity_map_find(
                   std::string(boost::next(reference.first), boost::prior(reference.second)))) :
               adobe::token_range_t();
} catch (...) {
    // A throw here means the entity could not be found. Return an empty token
    // range in line with the previous implementation.
    return {};
}

/**************************************************************************************************/

} // namespace adobe::implementation

/**************************************************************************************************/

/**************************************************************************************************/
