/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/selection.hpp>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <algorithm>
#include <iostream>
#include <iterator>
#include <sstream>
#include <utility>
#include <vector>

#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>

#include <adobe/algorithm/iota.hpp>
#include <adobe/algorithm/selection_algorithms.hpp>

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

template <typename ForwardRange>
void print_selection(const ForwardRange& range, const adobe::selection_t& selection) {
    typedef typename ForwardRange::const_iterator set_const_iterator;
    typedef typename adobe::selection_t::const_iterator selection_const_iterator;

    set_const_iterator iter(boost::begin(range));
    set_const_iterator last(boost::end(range));
    selection_const_iterator s_iter(boost::begin(selection));
    selection_const_iterator s_last(boost::end(selection));
    bool inside(selection.start_selected());
    std::stringstream selection_output;

    while (iter != last) {
        if (s_iter != s_last && iter == boost::next(boost::begin(range), *s_iter)) {
            inside = !inside;

            ++s_iter;
        }

        std::stringstream foo;

        foo << *iter << ' ';

        selection_output.fill(inside ? '*' : ' ');
        selection_output.width(static_cast<std::streamsize>(foo.str().size()));
        selection_output << (inside ? '*' : ' ');

        std::cout << foo.str().c_str();

        ++iter;
    }

    std::cout << std::endl << selection_output.str().c_str() << std::endl;

    std::cout << adobe::size(selection) << " boundaries, " << adobe::size(selection, range)
              << " items: [ ";

    selection_copy(selection, range,
                   std::ostream_iterator<typename ForwardRange::value_type>(std::cout, " "));

    std::cout << ']' << std::endl;
}

/**************************************************************************************************/

typedef std::vector<int> set_type;
typedef set_type::iterator iterator;
typedef adobe::selection_t selection_type;
typedef selection_type::const_iterator selection_iterator;

/**************************************************************************************************/

template <typename IteratorCategory>
void do_split_selection(const adobe::selection_t& selection, std::size_t p,
                        IteratorCategory iterator_category) {
    std::pair<selection_iterator, adobe::selection_t::difference_type> result =
        adobe::selection_find_boundary(selection, p, iterator_category);
    const auto expected = std::lower_bound(selection.begin(), selection.end(), p);
    CHECK(result.first == expected);
    CHECK(result.second == std::distance(selection.begin(), expected));

    std::cout << p << " selection boundary " << static_cast<int>(result.second) << "; ";

    if (result.first == boost::end(selection))
        std::cout << "returned selection split is (end)";
    else
        std::cout << "returned selection split is " << *result.first;

    std::cout << std::endl;
}

/**************************************************************************************************/

TEST_CASE("selection boundaries agree for forward and random-access iterators") {
    set_type set(20);

    adobe::iota(set.begin(), set.end(), 0);

    selection_type selection;

    selection.push_back(2);
    selection.push_back(5);
    selection.push_back(9);
    selection.push_back(12);
    selection.push_back(14);
    selection.push_back(17);

    print_selection(set, selection);
    std::cout << std::endl;

    std::cout << "forward case:" << std::endl;
    for (std::size_t p(0), last(set.size()); p != last; ++p)
        do_split_selection(selection, p, std::forward_iterator_tag());

    std::cout << "random_access case:" << std::endl;
    for (std::size_t p(0), last(set.size()); p != last; ++p)
        do_split_selection(selection, p, std::random_access_iterator_tag());
}

/**************************************************************************************************/

TEST_CASE("selection stable partition retains both groups in order") {
    set_type set(20);

    adobe::iota(set.begin(), set.end(), 0);

    selection_type selection;

    selection.push_back(2);
    selection.push_back(5);
    selection.push_back(9);
    selection.push_back(12);
    selection.push_back(14);
    selection.push_back(17);

    print_selection(set, selection);
    std::cout << std::endl;

    set_type::iterator middle(selection_stable_partition(selection, set));
    CHECK(std::distance(set.begin(), middle) == 11);
    CHECK(set == set_type{0, 1, 5, 6, 7, 8, 12, 13, 17, 18, 19, 2, 3, 4, 9, 10, 11, 14, 15, 16});

    selection_type selection2;

    selection2.push_back(
        static_cast<selection_type::size_type>(std::distance(set.begin(), middle)));

    print_selection(set, selection2);
    std::cout << std::endl;
}

/**************************************************************************************************/

TEST_CASE("selection stable partition about each position preserves selected values") {
    const set_type selected{2, 3, 4, 9, 10, 11, 14, 15, 16};
    const set_type unselected{0, 1, 5, 6, 7, 8, 12, 13, 17, 18, 19};
    for (int i(0); i != 21; ++i) {
        CAPTURE(i);
        set_type set(20);

        adobe::iota(set.begin(), set.end(), 0);

        selection_type selection;

        selection.push_back(2);
        selection.push_back(5);
        selection.push_back(9);
        selection.push_back(12);
        selection.push_back(14);
        selection.push_back(17);

        std::pair<iterator, iterator> p_range =
            adobe::selection_stable_partition_about(selection, set, i);
        const auto split = std::lower_bound(unselected.begin(), unselected.end(), i);
        set_type expected(unselected.begin(), split);
        expected.insert(expected.end(), selected.begin(), selected.end());
        expected.insert(expected.end(), split, unselected.end());
        CHECK(set == expected);
        CHECK(set_type(p_range.first, p_range.second) == selected);
        CHECK(std::distance(set.begin(), p_range.first) ==
              std::distance(unselected.begin(), split));

        selection_type new_selection;

        new_selection.push_back(std::distance(set.begin(), p_range.first));
        new_selection.push_back(std::distance(set.begin(), p_range.second));

        print_selection(set, new_selection);
        std::cout << std::endl;
    }
}

/**************************************************************************************************/

TEST_CASE("selection partition copy separates selected and unselected values") {
    set_type set(20);

    adobe::iota(set.begin(), set.end(), 0);

    selection_type selection;

    selection.push_back(2);
    selection.push_back(5);
    selection.push_back(9);
    selection.push_back(12);
    selection.push_back(14);
    selection.push_back(17);

    set_type unselected;
    set_type selected;
    adobe::selection_partition_copy(selection, set, std::back_inserter(unselected),
                                    std::back_inserter(selected));
    CHECK(unselected == set_type{0, 1, 5, 6, 7, 8, 12, 13, 17, 18, 19});
    CHECK(selected == set_type{2, 3, 4, 9, 10, 11, 14, 15, 16});
    CHECK(set == set_type{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19});

    std::cout << std::endl;
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

/**************************************************************************************************/
