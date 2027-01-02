/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/typeinfo.hpp>
#include <typeinfo>

using namespace std;

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

bad_cast::bad_cast() : what_m("bad_cast") {}

bad_cast::bad_cast(const bad_cast&) = default;

/*
REVISIT (sparent) : This is only for debugging, but a reliable way to map a type to a name would
be a useful addition.
*/

bad_cast::bad_cast(const std::type_info& from, const std::type_info& to) :
    what_m(string() + "bad_cast: " + from.name() + " -> " + to.name()) {}

auto bad_cast::operator=(const bad_cast&) -> bad_cast& = default;

bad_cast::~bad_cast() noexcept = default;

auto bad_cast::what() const noexcept -> const char* { return what_m.c_str(); }

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/
