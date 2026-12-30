/*
    Copyright 2008 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#include <array>
#include <deque>
#include <list>
#include <map>
#include <set>
#include <vector>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>
#include <doctest/doctest.h>

#include <adobe/algorithm/erase_if.hpp>
#include <adobe/algorithm/find.hpp>
#include <adobe/functional/operator.hpp>

/**************************************************************************************************/

using namespace std::placeholders;

/**************************************************************************************************/

TEST_CASE_TEMPLATE("test_erase_if",
                   Container,
                   std::vector<int>,
                   std::list<int>,
                   std::set<int>,
                   std::deque<int>,
                   std::multiset<int>) {
    using namespace adobe;
    using namespace std;
    {
        const auto a = std::to_array<int>({9, 2, 4, 4, 7, 3, 5});
        Container x(begin(a), end(a));

        erase_if(x, [](auto&& PH1) -> auto {
            return adobe::equal_to()(4, std::forward<decltype(PH1)>(PH1));
        });
        // REVISIT(mmarcus) : BOOST_SIZE_ISSUE replaced boost::size with
        // distance(begin, end) Until figure out how to work around boost
        // 1.35.0 apparently buggy size, begin, end return type calculation
        // metafunction. maybe right solution is to entirely replace
        // begin/end/size, given the as_literal issue (search
        // BOOST_AS_LITERAL_ISSUE)
        CHECK(distance(boost::begin(x), boost::end(x)) == 5);
        CHECK(find(x, 4) == boost::end(x));
    }
}

TEST_CASE_TEMPLATE("test_key_value_erase_if",
                   Container,
                   std::map<int, int>,
                   std::multimap<int, int>) {
    using namespace adobe;
    using namespace std;
    {
        using value_type = typename Container::value_type;

        const auto a = std::to_array<value_type>(
            {value_type(9, 0), value_type(2, 1), value_type(4, 2), value_type(4, 2),
             value_type(7, 4), value_type(3, 5), value_type(5, 6)});
        Container x(begin(a), end(a));

        erase_if(x, [](auto&& PH1) -> auto {
            return adobe::equal_to()(typename Container::value_type(4, 2),
                                     std::forward<decltype(PH1)>(PH1));
        });
        // REVISIT(mmarcus) : BOOST_SIZE_ISSUE replaced boost::size with
        // distance(begin, end) Until figure out how to work around boost
        // 1.35.0 apparently buggy size, begin, end return type calculation
        // metafunction. maybe right solution is to entirely replace
        // begin/end/size, given the as_literal issue (search
        // BOOST_AS_LITERAL_ISSUE)
        CHECK(distance(boost::begin(x), boost::end(x)) == 5);
        CHECK(find(x, typename Container::value_type(4, 2)) == boost::end(x));
    }
}
