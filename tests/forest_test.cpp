/*
    Copyright 2008 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#include <doctest/doctest.h>

#include <adobe/forest.hpp>
#include <adobe/test/check_traversable.hpp>
#include <stlab/forest.hpp>

#include <type_traits>

namespace adobe {

TEST_CASE("forest compatibility names use the STLab container") {
    CHECK((std::is_same_v<forest<int>, stlab::forest<int>>));
}

TEST_CASE("forest copy self-assignment preserves its value") {
    forest<int> f;
    f.push_back(1);
    auto* alias = &f;
    f = *alias;
    CHECK(f.size() == 1);
    CHECK(f.front() == 1);
}

TEST_CASE("Adobe transform_forest preserves a projected subtree") {
    forest<int> source;
    auto root = source.insert(source.end(), 1);
    source.insert(adobe::trailing_of(root), 2);

    forest<int> destination;
    adobe::transform_forest(source.begin(), source.end(), destination, [](int x) { return x * 2; });
    CHECK(destination.size() == 2);
    CHECK(destination.begin().edge() == adobe::forest_leading_edge);
    CHECK(*destination.begin() == 2);
    CHECK(*adobe::child_begin(destination.begin()) == 4);
}

TEST_CASE("Adobe node linking accepts forest iterators") {
    forest<int> f;
    f.push_back(1);
    auto first = f.begin();
    auto next = std::next(first);
    adobe::unsafe::set_next(first, next);
    CHECK(std::next(first) == next);
    CHECK(f.size() == 1);
}

TEST_CASE("Adobe node linking accepts child iterators") {
    forest<int> f;
    f.push_back(1);
    f.push_back(2);
    forest<int>::child_iterator first(f.begin());
    auto next = std::next(first);
    adobe::unsafe::set_next(first, next);
    CHECK(std::next(first) == next);
    CHECK(f.size() == 2);
}

TEST_CASE("forest_int_traversable_test") {
    forest<int> f;
    f.push_back(1);
    f.push_back(2);
    f.push_back(3);
    f.push_back(42);

    check_traversable(f);
}

TEST_CASE("forest_int_iterator_test") {
    forest<int> f;
    f.push_back(1);
    f.push_back(2);
    f.push_back(3);
    f.push_back(42);
    forest<int>::iterator begin = f.begin(), end = f.end();
    (void)begin;
    (void)end;
    boost::function_requires<boost::BidirectionalIteratorConcept<forest<int>::iterator>>();
    boost::function_requires<boost::BidirectionalIteratorConcept<forest<int>::const_iterator>>();
    boost::function_requires<boost::BidirectionalIteratorConcept<forest<int>::preorder_iterator>>();
    boost::function_requires<
        boost::BidirectionalIteratorConcept<forest<int>::const_preorder_iterator>>();
    boost::function_requires<
        boost::BidirectionalIteratorConcept<forest<int>::postorder_iterator>>();
    boost::function_requires<
        boost::BidirectionalIteratorConcept<forest<int>::const_postorder_iterator>>();
    boost::function_requires<boost::BidirectionalIteratorConcept<forest<int>::child_iterator>>();
    boost::function_requires<
        boost::BidirectionalIteratorConcept<forest<int>::const_child_iterator>>();
    boost::function_requires<
        boost::BidirectionalIteratorConcept<forest<int>::reverse_child_iterator>>();
    boost::function_requires<boost::BidirectionalIteratorConcept<forest<int>::reverse_iterator>>();
    boost::function_requires<
        boost::BidirectionalIteratorConcept<forest<int>::const_reverse_iterator>>();
}
} // namespace adobe
