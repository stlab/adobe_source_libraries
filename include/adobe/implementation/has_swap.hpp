/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

/*
    This file is borrowed from the boost repository with Dave Abrahams permission. Namespaces have
    been changed to protect the innocent.
*/

// Copyright David Abrahams 2004. Distributed under the Boost
// Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
#ifndef ADOBE_IMPLEMENTATION_HAS_SWAP_HPP
#define ADOBE_IMPLEMENTATION_HAS_SWAP_HPP

#include <array>

#include <boost/mpl/bool.hpp>

namespace adobe {

namespace has_swap_ {
// any soaks up implicit conversions and makes the following
// operator++ less-preferred than any other such operator which
// might be found via ADL.
struct anything {
    template <class T>
    anything(T const&);
};
struct no_swap {
    auto operator,(char) -> std::array<char, 2>;
};
auto swap(anything, anything) -> no_swap;

#if defined(BOOST_MSVC)
#pragma warning(push)
#pragma warning(disable : 4675) // function found through argument dependent lookup -- duh!
#endif
template <class T>
struct has_swap_impl {
    static T& x;

    static constexpr bool value = sizeof(decltype((swap(x, x), 'x'))) == 1;

    using type = boost::mpl::bool_<value>;
};
} // namespace has_swap_
template <class T>
struct has_swap : has_swap_::has_swap_impl<T>::type {};
#if defined(BOOST_MSVC)
#pragma warning(pop)
#endif

} // namespace adobe

#endif
