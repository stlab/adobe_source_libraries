/*
    Copyright 2005-2013 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

// identity
#include <adobe/name.hpp>

// stdc++
#include <cstddef>
#include <cstring>
#include <iostream>

// asl
#include <adobe/implementation/string_pool.hpp>

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

constexpr std::size_t empty_hash_s = adobe::detail::name_hash("");

struct str_name_hash {
    auto operator()(const char* str) const -> std::size_t {
        return adobe::detail::name_hash(str, std::strlen(str));
    }
};

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

static_name_t::operator bool() const { return static_cast<bool>(static_cast<name_t>(*this)); }

/**************************************************************************************************/

auto operator<(const static_name_t& x, const static_name_t& y) -> bool {
    return name_t(x) < name_t(y);
}

/**************************************************************************************************/

name_t::operator bool() const { return ptr_m != detail::empty_string_s(); }

/**************************************************************************************************/

auto name_t::map_string(const char* str) -> const char* {
    if (!str || !*str) return map_string(detail::empty_string_s(), empty_hash_s, true);

    // Revisit, fnv1a is in main but not constexpr???

    // Once fnv1a is in main we can make the hash faster
    // with a call to the sentinel variant.
    std::size_t hash(detail::name_hash(str, std::strlen(str)));

    return map_string(str, hash, false);
}

/**************************************************************************************************/

auto name_t::map_string(const char* str, std::size_t hash, bool is_static) -> const char* {
    static adobe::unique_string_pool_t pool_s;
    return pool_s.add(str, hash, is_static);
}

/**************************************************************************************************/

auto operator<<(std::ostream& s, const static_name_t& name) -> std::ostream& {
    return s << name.string_m;
}

/**************************************************************************************************/

auto operator<<(std::ostream& s, const name_t& name) -> std::ostream& { return s << name.ptr_m; }

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/
