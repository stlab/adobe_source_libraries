/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

// File being tested is included first
#include <adobe/closed_hash.hpp>
#include <adobe/functional/operator.hpp>
#include <array>

#include <cassert>
#include <cstddef>
#include <functional>
#include <iterator>
#include <stdexcept>
#include <type_traits>

#include <doctest/doctest.h>

#include <adobe/test/check_regular.hpp>
#include <utility>
#include <vector>

// Hashes integer keys and injects user-functor copy failures.
struct throwing_copy_hash {
    static inline bool fail = false;
    int salt_m = 0;
    throwing_copy_hash() = default;
    throwing_copy_hash(const throwing_copy_hash& other) : salt_m(other.salt_m) {
        if (fail) throw std::runtime_error("hash copy failed");
    }
    auto operator=(const throwing_copy_hash&) -> throwing_copy_hash& = default;
    auto operator()(int value) const -> std::size_t {
        return std::hash<int>{}(value) + static_cast<std::size_t>(salt_m);
    }
};

TEST_CASE("hash container swaps propagate user-functor copy failures") {
    using set_t = adobe::closed_hash_set<int, adobe::identity<const int>, throwing_copy_hash>;
    using map_t = adobe::closed_hash_map<int, int, throwing_copy_hash>;
    static_assert(!std::is_nothrow_swappable_v<set_t>);
    static_assert(!std::is_nothrow_swappable_v<map_t>);
    set_t left{1};
    set_t right{2};
    map_t left_map;
    map_t right_map;
    left_map.insert({1, 10});
    right_map.insert({2, 20});
    using std::swap;
    throwing_copy_hash::fail = true;
    CHECK_THROWS_AS(swap(left, right), std::runtime_error);
    CHECK_THROWS_AS(swap(left_map, right_map), std::runtime_error);
    throwing_copy_hash::fail = false;
    CHECK(left.count(1) == 1);
    CHECK(right.count(2) == 1);
    CHECK(left_map.find(1)->second == 10);
    CHECK(right_map.find(2)->second == 20);
}

/**************************************************************************************************/

namespace adobe {

/*
    Precondition: x != T(), remote_address(T) is defined.
*/

template <typename T>
void test_movable(const T& x) {
    assert(x != T());
    // assert(is_movable<T>::value);

    adobe::check_regular(x);

    T y = x;
    // move construction (and RVO)
    const void* addr = remote_address(y);
    T z = std::move(y);
#ifndef __clang_analyzer__
    // Use after move
    CHECK(y == T());
#endif
    CHECK(z == x);
    CHECK(remote_address(z) == addr);
    // move assignment
    y = std::move(z);
#ifndef __clang_analyzer__
    // Use after move
    CHECK(z == T());
#endif
    CHECK(y == x);
    CHECK(remote_address(y) == addr);
}

template <typename T>
auto remote_address(const std::vector<T>& x) -> const void* {
    assert(!x.empty());
    return &*x.begin();
}

template <typename T>
auto remote_address(const closed_hash_set<T>& x) -> const void* {
    assert(!x.empty());
    return &*x.begin();
}

template <typename Key, typename Value>
auto remote_address(const closed_hash_map<Key, Value>& x) -> const void* {
    assert(!x.empty());
    return &*x.begin();
}

} // namespace adobe

TEST_CASE("closed_hash") {
    using namespace adobe;

    using hash_set_t = adobe::closed_hash_set<int>;
    using hash_map_t = adobe::closed_hash_map<int, double>;

    using vector_t = std::vector<int>;
    using hash_map_vector_t = adobe::closed_hash_map<int, vector_t>;

    {
        auto a = std::to_array<int>({0, 1, 2, 3, 4, 5});
        adobe::test_movable(hash_set_t(std::begin(a), std::end(a)));
    }
    {
        auto a = std::to_array<std::pair<int, double>>(
            {std::make_pair(0, 0.0), std::make_pair(1, 1.1), std::make_pair(2, 2.2)});
        adobe::test_movable(hash_map_t(std::begin(a), std::end(a)));
    }

    { // empty properties
        hash_set_t x;
        CHECK(x.begin() == x.end());
        CHECK(x.empty());
        CHECK(x.capacity() == 0);
        CHECK(x.size() == 0);
    }

    { // empty properties
        hash_map_t x;
        CHECK(x.begin() == x.end());
        CHECK(x.empty());
        CHECK(x.capacity() == 0);
        CHECK(x.size() == 0);
    }

    { // non-empty properties
        auto a = std::to_array<int>({0, 1, 2});
        hash_set_t x(std::begin(a), std::end(a));
        CHECK(x.begin() != x.end());
        CHECK(!x.empty());
        CHECK(std::next(x.begin(), 3) == x.end());
        CHECK(x.capacity() != 0);
        CHECK(x.size() == 3);
    }

    { // non-empty properties
        auto a = std::to_array<std::pair<int, double>>(
            {std::make_pair(0, 0.0), std::make_pair(1, 1.1), std::make_pair(2, 2.2)});
        hash_map_t x(std::begin(a), std::end(a));
        CHECK(x.begin() != x.end());
        CHECK(!x.empty());
        CHECK(std::next(x.begin(), 3) == x.end());
        CHECK(x.capacity() != 0);
        CHECK(x.size() == 3);
    }

    { // iterators & indexing
        auto a = std::to_array<int>({0, 1, 2});
        const hash_set_t x(std::begin(a), std::end(a));
        hash_set_t y = x;
        CHECK(std::next(x.begin(), 3) == x.end());
        CHECK(std::next(x.rbegin(), 3) == x.rend());
        CHECK(std::next(y.rbegin(), 3) == y.rend());
    }

    { // iterators & indexing
        auto a = std::to_array<std::pair<int, double>>(
            {std::make_pair(0, 0.0), std::make_pair(1, 1.1), std::make_pair(2, 2.2)});
        const hash_map_t x(std::begin(a), std::end(a));
        hash_map_t y = x;
        CHECK(std::next(x.begin(), 3) == x.end());
        CHECK(std::next(x.rbegin(), 3) == x.rend());
        CHECK(std::next(y.rbegin(), 3) == y.rend());
        CHECK(y[1] == 1.1);
        y[1] = 5.5;
        CHECK(y[1] == 5.5);
    }

    { // reserve
        auto a = std::to_array<std::pair<int, vector_t>>({std::make_pair(1, vector_t(1, 1)),
                                                          std::make_pair(2, vector_t(2, 2)),
                                                          std::make_pair(3, vector_t(3, 3))});
        hash_map_vector_t x(std::begin(a), std::end(a));
        // items may still relocate even if capacity is reserved.
        // const void* addr = remote_address(x.find(2)->second);

        std::size_t c = x.capacity();
        x.reserve(2 * x.capacity());
        CHECK(x.capacity() > c);
        CHECK(x.size() == 3);
        // CHECK(addr == remote_address(x.find(2)->second));
    }
}
