/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_DICTIONARY_HPP
#define ADOBE_DICTIONARY_HPP

/**************************************************************************************************/

#include <adobe/config.hpp>

#include <adobe/dictionary_fwd.hpp> // IWYU pragma: export

#include <stdexcept>

#include <adobe/any_regular.hpp>
#include <adobe/closed_hash.hpp>
#include <adobe/name.hpp>
#include <adobe/string.hpp>

#ifdef ADOBE_STD_SERIALIZATION
#include <iosfwd>
#endif

/**************************************************************************************************/

namespace adobe::inline version_1 {

/**************************************************************************************************/

template <typename T>
inline auto get_value(const dictionary_t& dict, name_t key, T& value) -> bool {
    dictionary_t::const_iterator i = dict.find(key);
    if (i == dict.end()) return false;
    return i->second.cast(value);
}

inline auto get_value(const dictionary_t& dict, name_t key, any_regular_t& value) -> bool {
    dictionary_t::const_iterator i = dict.find(key);
    if (i == dict.end()) return false;
    value = i->second;
    return true;
}

inline auto get_value(const dictionary_t& dict, name_t key) -> const any_regular_t& {
    dictionary_t::const_iterator i = dict.find(key);
    if (i == dict.end())
        throw std::out_of_range(make_string("dictionary_t: key '", key.c_str(), "' not found"));

    return i->second;
}

/**************************************************************************************************/

#ifdef ADOBE_STD_SERIALIZATION

// NOTE (sparent@adobe.com) : Code for serialization is located in source/any_regular.cpp.
auto operator<<(std::ostream& out, const dictionary_t& x) -> std::ostream&;

#endif

/**************************************************************************************************/

} // namespace adobe::inline version_1

/**************************************************************************************************/

#endif

/**************************************************************************************************/
