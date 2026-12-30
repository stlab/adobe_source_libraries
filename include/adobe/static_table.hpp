/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_STATIC_TABLE_HPP
#define ADOBE_STATIC_TABLE_HPP

/**************************************************************************************************/

#include <adobe/config.hpp>
#include <adobe/implementation/algorithm_ranges.hpp>
#include <boost/range.hpp>

#include <functional>
#include <stdexcept>
#include <utility>

#include <adobe/algorithm/lower_bound.hpp>
#include <adobe/algorithm/sort.hpp>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

//***************************************************************************//
//***************************************************************************//
//***************************************************************************//

/*!
\class adobe::static_table
\ingroup other_container

\brief A simple lookup table of fixed size. [under review]

static_table is intended to encapsulate the code used to initialize, sort, and perform lookups on
lookup tables of static size. They are intended to be initialized without runtime code, though they
must be sorted at runtime before any lookups can occur. Performing a lookup before the table is
sorted will have undefined results.

\example
\code
    using table_t = adobe::static_table<adobe::name_t, std::function<void (int)>, 4>;

    static table_t some_table_s =
    {{
        table_t::entry_type("foo"_name,   &do_foo),
        table_t::entry_type("bar"_name,   &do_bar),
        table_t::entry_type("baz"_name,   &do_baz),
        table_t::entry_type("snafu"_name, &do_snafu)
    }};

    some_table_s.sort();

    some_table_s("baz"_name)(42); // calls do_baz
\endcode
*/

/*!
\typedef adobe::static_table::traits_type

The static_table_traits used to extend this static_table's functionality.
*/

/*!
\typedef adobe::static_table::key_type

The type used for lookups in the table.
*/

/*!
\typedef adobe::static_table::value_type

The resultant type from a table lookup.
*/

/*!
\typedef adobe::static_table::entry_type

A pair comprised of a key_type and a value_type.
*/

/*!
\var adobe::static_table::table_m

The static lookup table contents. <i>This variable is not intended to be manipulated directly.</i>
It is publicly available to support static table initialization by the C++ compiler.
*/

/*!
\fn const value_type& adobe::static_table::operator()(const key_type& key) const

\param key The key whose stored value we are searching for.

\exception std::logic_error Thrown if the key does not exist in the table.

\return a reference to the value found associated with <code>key</code>.

\note Calling this function before calling sort() yields undefined results.
*/

/*!
\fn bool adobe::static_table::operator()(const key_type& key, value_type& result) const

\param key The key whose stored value we are searching for.
\param result Set to the value associated with the key if <code>key</code> is found.

\exception None Guaranteed not to throw.

\return <code>true</code> if <code>key</code> was found and result's assignment did not throw.
<code>false</code> otherwise.

\note Calling this function before calling sort() yields undefined results.
*/

/*!
\fn void adobe::static_table::sort()

Sorts the contents of the table according to the static_table_traits type.
*/

//***************************************************************************//
//***************************************************************************//
//***************************************************************************//

/*!
\class adobe::static_table_traits
\ingroup other_container

\brief A traits class for use with adobe::static_table.

static_table_traits provides functionality lifted out of the static_table class so clients can add
their own traits should their key types require custom comparison and equality functionality. An
example key type that would require a customized static_table_traits class would be
<code>std::reference_wrapper<const std::type_info></code>, as the default-supplied functionality
is not compatible.
*/

/*!
\typedef adobe::static_table_traits::result_type

The result type retured by operator() in this function object. Must always be <code>bool</code>.
*/

/*!
\typedef adobe::static_table_traits::key_type

The type used for lookups in the table.
*/

/*!
\typedef adobe::static_table_traits::value_type

The resultant type from a table lookup.
*/

/*!
\typedef adobe::static_table_traits::entry_type

A pair comprised of a key_type and a value_type.
*/

/*!
\fn result_type adobe::static_table_traits::operator()(const entry_type& x, const key_type& y) const

\param x The table entry
\param y An arbitrary key

\return
    <code>true</code> if <code>x</code>'s key &lt; <code>y</code>; <code>false</code> otherwise.
*/

/*!
\fn result_type adobe::static_table_traits::equal(const key_type& x, const key_type& y) const

\param x The first key
\param y The second key

\return
    <code>true</code> if <code>x</code> == <code>y</code>; <code>false</code> otherwise.
*/

template <typename KeyType, typename ValueType>
struct static_table_traits {
    using result_type = bool;
    using key_type = KeyType;
    using value_type = ValueType;
    using entry_type = std::pair<key_type, value_type>;

    /*!
    \return <code>true</code> if <code>x</code>'s key &lt; <code>y</code>'s key; <code>false</code>
    otherwise.
    */
    auto operator()(const entry_type& x, const entry_type& y) const -> result_type {
        return (*this)(x, y.first);
    }

    // revisit: MM. For debugging purposes, VC 8 requires the definition of
    // this (unnecessary overload) in debug versions.
    auto operator()(const key_type& x, const entry_type& y) const -> result_type {
        return x < y.first;
    }

    auto operator()(const entry_type& x, const key_type& y) const -> result_type {
        return x.first < y;
    }

    [[nodiscard]] auto equal(const key_type& x, const key_type& y) const -> result_type {
        return x == y;
    }
};

/**************************************************************************************************/

template <typename KeyType,
          typename ValueType,
          std::size_t Size,
          typename Traits = static_table_traits<KeyType, ValueType>>
struct static_table {
    using traits_type = Traits;
    using key_type = typename traits_type::key_type;
    using value_type = typename traits_type::value_type;
    using entry_type = typename traits_type::entry_type;

    auto operator()(const key_type& key) const -> const value_type& {
        const entry_type* iter(adobe::implementation::algorithm_ranges::lower_bound(
            boost::begin(table_m), boost::end(table_m), key, traits_type()));

        if (iter == boost::end(table_m) || !traits_type().equal(iter->first, key))
            throw std::logic_error("static_table key not found");

        return iter->second;
    }

    auto operator()(const key_type& key, value_type& result) const -> bool {
        const entry_type* iter(adobe::implementation::algorithm_ranges::lower_bound(
            boost::begin(table_m), boost::end(table_m), key, traits_type()));

        if (iter == boost::end(table_m) || !traits_type().equal(iter->first, key)) return false;

        result = iter->second;

        return true;
    }

    void sort() {
        adobe::implementation::algorithm_ranges::sort(boost::begin(table_m), boost::end(table_m),
                                                      traits_type());
    }

public:
    // Preserve the public aggregate's array interface.
    // NOLINTNEXTLINE(modernize-avoid-c-arrays)
    entry_type table_m[Size];
};

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif // ADOBE_STATIC_TABLE_HPP

/**************************************************************************************************/
