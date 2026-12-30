/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/algorithm/copy.hpp>
#include <adobe/algorithm/identity_element.hpp>
#include <adobe/algorithm/iota.hpp>
#include <adobe/algorithm/other_of.hpp>
#include <adobe/algorithm/reduce.hpp>
#include <adobe/algorithm/rotate.hpp>
#include <adobe/iterator/type_functions.hpp>
#include <adobe/iterator/value_iterator.hpp>

#include <boost/next_prior.hpp>

#include <doctest/doctest.h>

#include <functional>
#include <iostream>
#include <iterator>
#include <utility>
#include <vector>

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

template <typename I> // I models ForwardIterator
struct combine_ranges {
    using second_argument_type = std::pair<I, I>;
    using first_argument_type = std::pair<I, I>;
    using result_type = std::pair<I, I>;

    auto operator()(const first_argument_type& x, const second_argument_type& y) const
        -> result_type {
        std::cout << "merging ( ";
        std::copy(x.first, x.second, std::ostream_iterator<ADOBE_VALUE_TYPE(I)>(std::cout, " "));
        std::cout << ") and ( ";
        std::copy(y.first, y.second, std::ostream_iterator<ADOBE_VALUE_TYPE(I)>(std::cout, " "));
        std::cout << ") yields ( ";

        result_type result(make_pair(
            adobe::other_of(adobe::rotate(x.first, x.second, y.first), x.second), y.second));

        std::copy(result.first, result.second,
                  std::ostream_iterator<ADOBE_VALUE_TYPE(I)>(std::cout, " "));
        std::cout << ")" << '\n';

        return result;
    }
};

/**************************************************************************************************/

template <typename T>
struct myplus {
    using second_argument_type = T;
    using first_argument_type = T;
    using result_type = T;

    auto operator()(const first_argument_type& x, const second_argument_type& y) const
        -> result_type {
        result_type result(x + y);

        std::cout << x << " + " << y << " = " << result << std::endl;

        return result;
    }
};

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

template <typename T>
struct identity_element<myplus<T>> {
    using result_type = T;

    auto operator()() const -> result_type { return T(0); }
};

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

template <typename I, // I models ForwardIterator
          typename P> // P models UnaryPredicate
struct partition_trivial {
    P p;

    partition_trivial() = default;
    partition_trivial(const P& x) : p(x) {}

    auto operator()(const I& i) const -> std::pair<I, I> {
        if (p(*i))
            return std::make_pair(i, i);
        else
            return std::make_pair(i, boost::next(i));
    }
};

/**************************************************************************************************/

template <typename I, // I models ForwardIterator
          typename P>
// P models UnaryPredicate
// Standard [first, last) ordering.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
auto stable_partition_inplace_iterative(const I& f, const I& l, P p) -> I {
    using fun_t = partition_trivial<I, P>;
    using val_iter = typename adobe::value_iterator<I, fun_t>;

    fun_t fun(p);

    std::pair<I, I> z(l, l);

    combine_ranges<I> op;

    val_iter f1(f, fun);

    val_iter l1(l, fun);

    std::pair<I, I> result(adobe::reduce_balanced(f1, l1, op, z));

    return result.first;
}

/**************************************************************************************************/

template <typename T>
struct is_odd {
    using result_type = bool;

    auto operator()(const T& x) const -> bool { return x % 2 != 0; }
};

/**************************************************************************************************/

TEST_CASE("balanced reduction stably partitions odd and even values") {
    std::vector<int> set(20);

    adobe::iota(set.begin(), set.end(), 1);

    adobe::copy(set, std::ostream_iterator<int>(std::cout, " "));
    std::cout << '\n';

    const auto middle = stable_partition_inplace_iterative(set.begin(), set.end(), is_odd<int>());
    CHECK(std::distance(set.begin(), middle) == 10);
    CHECK(set ==
          std::vector<int>{1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20});

    adobe::copy(set, std::ostream_iterator<int>(std::cout, " "));

    std::cout << '\n';
}

/**************************************************************************************************/

TEST_CASE("balanced reduction applies standard and custom operations") {
    std::vector<double> set(20);

    adobe::iota(set.begin(), set.end(), 1);

    adobe::copy(set, std::ostream_iterator<double>(std::cout, " "));
    std::cout << '\n';

    // just to test std::plus
    // Identity deduction requires a typed
    // functor.
    // NOLINTNEXTLINE(modernize-use-transparent-functors)
    CHECK(adobe::reduce_balanced(set.begin(), set.end(), std::plus<double>()) == 210);

    // just to test std::multiplies
    // Identity deduction requires a typed
    // functor.
    // NOLINTNEXTLINE(modernize-use-transparent-functors)
    CHECK(adobe::reduce_balanced(set.begin(), set.end(), std::multiplies<double>()) ==
          doctest::Approx(2432902008176640000.0));

    // now a more verbose version
    CHECK(adobe::reduce_balanced(set.begin(), set.end(), myplus<double>()) == 210);
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/
