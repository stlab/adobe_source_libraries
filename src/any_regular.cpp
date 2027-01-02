/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <iostream>
#if defined(ADOBE_STD_SERIALIZATION)

#include <adobe/any_regular.hpp>

#include <cassert>

#include <adobe/dictionary.hpp>
#include <adobe/iomanip.hpp>
#include <adobe/name.hpp>
#include <adobe/table_index.hpp>

#include <ostream>

#ifndef NDEBUG
#include <adobe/iomanip_asl_cel.hpp>
#endif

using namespace std;

/**************************************************************************************************/

namespace {

using namespace adobe;

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

inline namespace version_1 {

auto operator<<(std::ostream& out, const dictionary_t& x) -> std::ostream& {
    using index_type = table_index<const name_t, const dictionary_t::value_type>;

    index_type index(x.begin(), x.end(), &dictionary_t::value_type::first);
    index.sort();

    out << begin_bag("[0]");

    for (index_type::const_iterator first(index.begin()), last(index.end()); first != last;
         ++first) {
        out << begin_sequence;
        out << format(first->first);
        out << first->second; // format will be called by any_regular_t.
        out << end_sequence;
    }

    out << end_bag;

    return out;
}

} // namespace version_1

/**************************************************************************************************/

#ifndef NDEBUG

void print(const any_regular_t& x) {
    ostream out(cout.rdbuf());
    out << begin_asl_cel << x << end_asl_cel << '\n';
}

#endif

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif
