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

#include <iterator>
#include <type_traits>
#include <utility>
#include <vector>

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

TEST_CASE("qualified Adobe forest comparisons agree with infix comparisons") {
    forest<int> a;
    forest<int> b;
    a.push_back(17);
    b.push_back(17);
    CHECK(adobe::operator==(a, b));
    CHECK(a == b);

    b.push_back(42);
    CHECK(adobe::operator!=(a, b));
    CHECK(a != b);
}

TEST_CASE("Adobe forest helpers retain the Boost range interface") {
    forest<int> f;
    const auto root = f.insert(f.end(), 17);
    const auto leaf = f.insert(adobe::trailing_of(root), 42);
    const auto accept = [](int value) { return value == 17; };

    CHECK(adobe::child_range(leaf).empty());
    auto check_ranges = [&](auto& trees) {
        CHECK(child_range(trees.begin()).front() == 42);
        CHECK(adobe::depth_range(trees).front() == 17);
        CHECK(filter_fullorder_range(trees, accept).front() == 17);
        CHECK(postorder_range(trees).front() == 42);
        CHECK(preorder_range(trees).front() == 17);
        CHECK(reverse_fullorder_range(trees).front() == 17);
    };
    check_ranges(f);
    check_ranges(std::as_const(f));

    preorder_range(f).front() = 23;
    CHECK(*root == 23);
}

namespace {

template <class I>
concept has_adobe_child_range = requires(const I& cursor) {
    adobe::child_range(cursor);
};

static_assert(!has_adobe_child_range<std::vector<int>::const_iterator>);

template <bool Writable>
struct edge_cursor : forest<int>::iterator {
    using base_iterator = forest<int>::iterator;

    decltype(auto) edge() {
        if constexpr (Writable)
            return base_iterator::edge();
        else
            return static_cast<stlab::forest_edge>(base_iterator::edge());
    }
    edge_cursor& operator++() {
        base_iterator::operator++();
        return *this;
    }
    edge_cursor operator++(int) {
        auto prior = *this;
        ++*this;
        return prior;
    }
    edge_cursor& operator--() {
        base_iterator::operator--();
        return *this;
    }
    edge_cursor operator--(int) {
        auto prior = *this;
        --*this;
        return prior;
    }

    friend edge_cursor leading_of(edge_cursor cursor) requires(!Writable) {
        return {stlab::leading_of(static_cast<base_iterator>(cursor))};
    }
    friend edge_cursor trailing_of(edge_cursor cursor) requires(!Writable) {
        return {stlab::trailing_of(static_cast<base_iterator>(cursor))};
    }
    friend void pivot(edge_cursor& cursor) requires(!Writable) {
        stlab::pivot(static_cast<base_iterator&>(cursor));
    }
};

} // namespace

TEST_CASE_TEMPLATE("Adobe child range accepts customized edge access",
                   Cursor,
                   edge_cursor<true>,
                   edge_cursor<false>) {
    static_assert(std::bidirectional_iterator<Cursor>);

    forest<int> f;
    const auto root = f.insert(f.end(), 17);
    f.insert(adobe::trailing_of(root), 42);
    const Cursor cursor{root};
    const auto children = adobe::child_range(cursor);

    REQUIRE_FALSE(children.empty());
    CHECK(children.front() == 42);
    CHECK(++children.begin() == children.end());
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

TEST_CASE("Adobe node linking reorders fullorder siblings in both directions") {
    forest<int> f;
    const auto first = f.insert(f.end(), 11);
    const auto second = f.insert(f.end(), 22);
    const auto first_tail = adobe::trailing_of(first);
    const auto second_tail = adobe::trailing_of(second);
    const auto before = f.root();
    const auto after = f.end();

    adobe::unsafe::set_next(before, second);
    adobe::unsafe::set_next(second_tail, first);
    adobe::unsafe::set_next(first_tail, after);

    CHECK(f.begin() == second);
    CHECK(std::next(second_tail) == first);
    CHECK(std::next(first_tail) == after);
    CHECK(std::prev(second) == before);
    CHECK(std::prev(first) == second_tail);
    CHECK(std::prev(after) == first_tail);

    // Restore with STLab links so a broken Adobe bridge doesn't affect destruction.
    stlab::unsafe::set_next(before, first);
    stlab::unsafe::set_next(first_tail, second);
    stlab::unsafe::set_next(second_tail, after);
}

TEST_CASE("Adobe child linking reorders siblings without detaching descendants") {
    forest<int> f;
    const auto parent = f.insert(f.end(), 11);
    const auto parent_tail = adobe::trailing_of(parent);
    const auto first_node = f.insert(parent_tail, 22);
    const auto first_tail = adobe::trailing_of(first_node);
    const auto nested = f.insert(first_tail, 33);
    const auto second_node = f.insert(parent_tail, 44);
    const auto second_tail = adobe::trailing_of(second_node);
    const forest<int>::child_iterator first(first_node), second(second_node);

    stlab::unsafe::set_next(parent, second_node);
    adobe::unsafe::set_next(second, first);
    stlab::unsafe::set_next(first_tail, parent_tail);

    CHECK(adobe::child_begin(parent) == second);
    CHECK(std::next(second) == first);
    CHECK(std::prev(first) == second);
    CHECK(std::next(first) == adobe::child_end(parent));
    CHECK(adobe::child_begin(first_node).base() == nested);
    CHECK(std::next(adobe::trailing_of(nested)) == first_tail);
    CHECK(std::prev(first_tail) == adobe::trailing_of(nested));

    stlab::unsafe::set_next(second_node, second_tail);
    stlab::unsafe::set_next(parent, first_node);
    stlab::unsafe::set_next(first_tail, second_node);
    stlab::unsafe::set_next(second_tail, parent_tail);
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
