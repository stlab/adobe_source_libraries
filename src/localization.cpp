/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/localization.hpp>

#include <stdexcept>
#include <string>

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

auto localization_proc() -> adobe::localization_lookup_proc_t& {
    static adobe::localization_lookup_proc_t localization_lookup_proc_s;

    return localization_lookup_proc_s;
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

void localization_register(const localization_lookup_proc_t& proc) { localization_proc() = proc; }

auto localization_invoke(const std::string& source) -> std::string {
    if (!localization_proc())
        throw std::runtime_error("Attempting to call an unregistered localization routine.");

    return localization_proc()(source);
}

auto localization_ready() -> bool { return static_cast<bool>(localization_proc()); }

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/
