/*
    Copyright 2008 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN

#include <doctest/doctest.h>

#include <adobe/forest.hpp>
#include <adobe/test/check_traversable.hpp>


namespace adobe {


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
