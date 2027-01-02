/*
    Copyright 2007 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#include <adobe/poly.hpp>
#include <algorithm>
#include <cstdlib>
#include <string>

#include <doctest/doctest.h>

#include <adobe/poly_copyable.hpp>
#include <adobe/poly_regular.hpp>
#include <typeinfo>
#include <utility>

auto adobe_test_size(int x) -> double { return static_cast<double>(std::abs(static_cast<int>(x))); }

#include "measurable_concept.hpp"
#include "poly_measurable.hpp"
#include "poly_measurable2d.hpp"

using namespace adobe_test;

/**************************************************************************************************/

// size for some basic types

// not needed, default: inline double size(const std::string& x) { return x.size(); }

// Compile time polymorphism requiring MeasurableConcept

template <class M1, class M2> // M1 models Measurable, M2 models Measurable
auto max_size(const M1& x, const M2& y) -> double {
    boost::function_requires<MeasurableConcept<M1>>();
    boost::function_requires<MeasurableConcept<M2>>();

    return std::max(MeasurableConcept<M1>::size(x), MeasurableConcept<M2>::size(y));
}

// Compile time test

TEST_CASE("compile_time_poly") {
    // tests compile-time generic max_size function template
    CHECK_EQ(max_size(4, 5), 5.0);
    CHECK_EQ(max_size(4, std::string("hello")), 5.0);
}

/**************************************************************************************************/

// *runtime* generic function
// (not a template)

auto max_amount_poly(const poly_measurable& x, const poly_measurable& y) -> double {
    return std::max(x.size(), y.size());
}

TEST_CASE("run_time_poly") {
    // tests compile-time generic max_size function template
    poly_measurable four(4), five(5);
    poly_measurable y(std::string("hello"));

    CHECK_EQ(max_amount_poly(four, five), 5.0);
    CHECK_EQ(max_amount_poly(four, y), 5.0);
}

/**************************************************************************************************/

struct concrete_measurable2d {
    // Preserve the measurable interface
    // order.
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    concrete_measurable2d(double size, double height) : size_m(size), height_m(height) {}
    concrete_measurable2d() : size_m(0.0), height_m(0.0) {}
    [[nodiscard]] auto size() const -> double { return size_m; }
    [[nodiscard]] auto height() const -> double { return height_m; }

    double size_m;
    double height_m;
};

auto operator==(const concrete_measurable2d& x, const concrete_measurable2d& y) -> bool {
    return x.size() == y.size() && x.height() == y.height();
}

auto operator!=(const concrete_measurable2d& x, const concrete_measurable2d& y) -> bool {
    return !(x == y);
}

inline auto perimeter(const poly_measurable2d& x) -> double { return 2 * (x.size() + x.height()); }

TEST_CASE("refinement") {
    concrete_measurable2d a(2, 3), b(1, 4);

    poly_measurable ma(a), mb(b);
    CHECK_EQ(ma.size(), mb.size() + 1);
    CHECK_THROWS_AS(adobe::poly_cast<poly_measurable2d&>(ma), std::bad_cast);
    CHECK_EQ(adobe::poly_cast<poly_measurable2d*>(&ma) == nullptr, true);
    poly_measurable2d m2a(a), m2b(b);
    CHECK_EQ(ma.size(), m2a.size());
    CHECK_EQ(perimeter(m2a), perimeter(m2b));
    CHECK_EQ(max_amount_poly(adobe::poly_cast<poly_measurable&>(m2a),
                             adobe::poly_cast<poly_measurable&>(m2b)),
             2);
    poly_measurable x(m2a);
    CHECK_EQ(x.size(), m2a.size());
}

TEST_CASE("assign") {
    concrete_measurable2d a(2, 3), b(1, 4);
    poly_measurable ma(a), mb(b);
    poly_measurable2d m2a(a), m2b(b);

    m2b.assign(a);
    CHECK_EQ(m2a.size(), m2b.size());
    CHECK_EQ(m2a.height(), m2b.height());

    int i = 1;

    ma.assign(i);
}

TEST_CASE("move_test") {
    concrete_measurable2d a(2, 3), b(1, 4);
    poly_measurable ma(a), mb(b);
    poly_measurable2d m2a(a), m2b(b);

    poly_measurable mc(std::move(ma));
}

TEST_CASE("poly_copyable") {
    using namespace adobe;
    concrete_measurable2d a(2, 3), b(1, 4);
    {
        poly<copyable> ma(a), mb(b);
        poly<copyable> m2a(a), m2b(b);

        poly<copyable> mc(std::move(ma));
    }
    {
        poly<regular> ma(a), mb(b);
        poly<regular> m2a(a), m2b(b);

        // poly<regular> mc(ma, move_ctor());
        CHECK(true);
        CHECK(ma == m2a);
        CHECK(ma != poly<regular>());
    }
}
