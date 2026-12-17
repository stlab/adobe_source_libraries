/*
    Copyright 2016 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/selection.hpp>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <iostream>
#include <iterator>
#include <sstream>
#include <vector>

#include <boost/next_prior.hpp>
#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>

#include <adobe/algorithm/selection_algorithms.hpp>

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

template <typename ForwardRange>
void check_selection(const ForwardRange& range,
                     const adobe::selection_t& selection,
                     const std::vector<typename ForwardRange::value_type>& expected) {
    std::vector<typename ForwardRange::value_type> selected;
    adobe::selection_copy(selection, range, std::back_inserter(selected));
    CHECK(selected == expected);
    CHECK(adobe::size(selection, range) == selected.size());
}

/**************************************************************************************************/

typedef std::vector<std::size_t> set_type;
typedef set_type::iterator iterator;
typedef adobe::selection_t selection_type;
typedef selection_type::const_iterator selection_iterator;

/**************************************************************************************************/
#if 0
template <typename IteratorCategory>
void do_split_selection(const adobe::selection_t& selection, std::size_t p,
                        IteratorCategory iterator_category) {
    std::pair<selection_iterator, adobe::selection_t::difference_type> result =
        adobe::selection_find_boundary(selection, p, iterator_category);

    std::cout << p << " selection boundary " << static_cast<int>(result.second) << "; ";

    if (result.first == boost::end(selection))
        std::cout << "returned selection split is (end)";
    else
        std::cout << "returned selection split is " << *result.first;

    std::cout << std::endl;
}
#endif
/**************************************************************************************************/

TEST_CASE("selection converts all selected positions to indices") {
    selection_type selection(true);
    set_type set;

    selection_to_index_set(selection, 10, std::back_inserter<set_type>(set));

    check_selection(set, selection, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9});
}

/**************************************************************************************************/

TEST_CASE("selection difference handles both representations of all elements") {
    set_type set{1, 2, 3, 4, 5};
    selection_type all_set_1(true);
    selection_type all_set_2;
    selection_type one_set;

    all_set_2.push_back(0);

    one_set.push_back(1);
    one_set.push_back(2);

    check_selection(set, adobe::selection_difference(all_set_1, one_set), {1, 3, 4, 5});
    check_selection(set, adobe::selection_difference(all_set_2, one_set), {1, 3, 4, 5});

    all_set_1.invert();
    all_set_2.invert();
    one_set.invert();

    check_selection(set, adobe::selection_difference(one_set, all_set_1), {1, 3, 4, 5});
    check_selection(set, adobe::selection_difference(one_set, all_set_2), {1, 3, 4, 5});
}

/**************************************************************************************************/

TEST_CASE("selection intersection preserves selected values") {
    set_type set{1, 2, 3, 4, 5};
    selection_type all_set_1(true);
    selection_type all_set_2;
    selection_type one_set;

    all_set_2.push_back(0);

    one_set.push_back(1);
    one_set.push_back(2);

    check_selection(set, adobe::selection_intersection(all_set_1, one_set), {2});
    check_selection(set, adobe::selection_intersection(all_set_2, one_set), {2});

    one_set.invert();

    check_selection(set, adobe::selection_intersection(all_set_1, one_set), {1, 3, 4, 5});
    check_selection(set, adobe::selection_intersection(all_set_2, one_set), {1, 3, 4, 5});
}

/**************************************************************************************************/

TEST_CASE("selection union handles all and empty selections") {
    set_type set{1, 2, 3, 4, 5};
    selection_type all_set_1(true);
    selection_type all_set_2;
    selection_type one_set;

    all_set_2.push_back(0);

    one_set.push_back(1);
    one_set.push_back(2);

    check_selection(set, adobe::selection_union(all_set_1, one_set), {1, 2, 3, 4, 5});
    check_selection(set, adobe::selection_union(all_set_2, one_set), {1, 2, 3, 4, 5});

    all_set_1.invert();
    all_set_2.invert();
    one_set.invert();

    check_selection(set, adobe::selection_union(all_set_1, one_set), {1, 3, 4, 5});
    check_selection(set, adobe::selection_union(all_set_2, one_set), {1, 3, 4, 5});
}

/**************************************************************************************************/

TEST_CASE("selection symmetric difference preserves the complement") {
    set_type set{1, 2, 3, 4, 5};
    selection_type all_set_1(true);
    selection_type all_set_2;
    selection_type one_set;

    all_set_2.push_back(0);

    one_set.push_back(1);
    one_set.push_back(2);

    check_selection(set, adobe::selection_symmetric_difference(all_set_1, one_set), {1, 3, 4, 5});
    check_selection(set, adobe::selection_symmetric_difference(all_set_2, one_set), {1, 3, 4, 5});

    all_set_1.invert();
    all_set_2.invert();
    one_set.invert();

    check_selection(set, adobe::selection_symmetric_difference(all_set_1, one_set), {1, 3, 4, 5});
    check_selection(set, adobe::selection_symmetric_difference(all_set_2, one_set), {1, 3, 4, 5});
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

/**************************************************************************************************/
