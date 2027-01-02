/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/string/to_string.hpp>

#include <cmath>
#include <limits>

#include <array>
#include <charconv>
#include <string>
#include <system_error>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

auto to_string(double x) -> std::string {
    if (std::isnan(x)) return "NaN";
    if (x == std::numeric_limits<double>::infinity()) return "Infinity";
    if (x == -std::numeric_limits<double>::infinity()) return "-Infinity";

    std::array<char, 64> str;
    char* first = &str[0];
    char* last = first + str.size();
    const std::to_chars_result tcr = std::to_chars(first, last, x);

    return tcr.ec == std::errc() ? std::string(first, tcr.ptr - first) :
                                   std::make_error_code(tcr.ec).message();
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/
