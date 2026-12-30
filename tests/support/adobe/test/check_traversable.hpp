/*
    Copyright 2008 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#include <adobe/config.hpp>

#include <boost/concept_check.hpp>

#include <adobe/implementation/swap.hpp>
#include <adobe/test/check_regular.hpp>
#include <iostream>

namespace adobe {
/*!
\ingroup testing
*/
template <typename T>
void check_traversable(const T& c) {
    // http://www.sgi.com/tech/stl/Container.html

    boost::function_requires<boost::ContainerConcept<T>>();
    check_regular(c);
    {
        // some valid expressions
        // Exercise copy construction.
        // NOLINTNEXTLINE(performance-unnecessary-copy-initialization)
        const T d1(c);
        T d2(c);
        typename T::const_iterator i1 = d1.begin(), i2 = d1.end(), i3 = d2.begin(), i4 = d2.end();
        (void)i1;
        (void)i2;
        (void)i3;
        (void)i4;
        typename T::iterator j1 = d2.begin(), j2 = d2.end();
        (void)j1;
        (void)j2;
    }

    {
        T d(c);
        CHECK_MESSAGE(c.size() == d.size(), "container copy-ctor size");
        typename T::const_iterator i = c.begin(), j = d.begin();
        (void)i;
        (void)j;

        CHECK_MESSAGE(d == c, "container copy-ctor values");
    }

    {
        T d;
        d = c;
        CHECK_MESSAGE(c.size() == d.size(), "container assignment copy-ctor size");

        CHECK_MESSAGE(d == c, "container copy-ctor values");
    }

    {
        T d;
        CHECK_MESSAGE((c.max_size() >= c.size() && 0 <= c.size()), "container maximum size");
        CHECK_MESSAGE((d.max_size() >= d.size() && 0 <= d.size()), "container maximum size");
        CHECK_MESSAGE(c.empty() == (c.size() == 0), "container empty");
        CHECK_MESSAGE(d.empty() == (d.size() == 0), "container empty");
    }

    {
        using std::swap;
        T d1(c);
        // Exercise copy construction.
        // NOLINTNEXTLINE(performance-unnecessary-copy-initialization)
        T d2(c);
        T d3;
        T d4;

        d1.swap(d3);
        swap(d3, d4);
        CHECK_MESSAGE((d1 == d3 && d2 == d4), "container swap");
    }

    {
        typename T::iterator x;
        typename T::const_iterator y;

        y = x; // Make sure mutable iterator can be converted to const.

        (void)(y == x); // Make sure const/mutable iterators can be compared.
        (void)(x == y);
    }
}

} // namespace adobe
