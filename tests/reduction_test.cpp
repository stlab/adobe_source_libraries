/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/algorithm/copy.hpp>
#include <adobe/algorithm/iota.hpp>
#include <adobe/algorithm/other_of.hpp>
#include <adobe/algorithm/reduce.hpp>
#include <adobe/algorithm/rotate.hpp>
#include <adobe/iterator/value_iterator.hpp>


#include <boost/next_prior.hpp>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <iostream>
#include <utility>
#include <vector>

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

template <typename I> // I models ForwardIterator
struct combine_ranges {
    typedef std::pair<I, I> second_argument_type;
    typedef std::pair<I, I> first_argument_type;
    typedef std::pair<I, I> result_type;

    result_type operator()(const first_argument_type& x, const second_argument_type& y) const {
        std::cout << "merging ( ";
        std::copy(x.first, x.second, std::ostream_iterator<ADOBE_VALUE_TYPE(I)>(std::cout, " "));
        std::cout << ") and ( ";
        std::copy(y.first, y.second, std::ostream_iterator<ADOBE_VALUE_TYPE(I)>(std::cout, " "));
        std::cout << ") yields ( ";

        result_type result(make_pair(
            adobe::other_of(adobe::rotate(x.first, x.second, y.first), x.second), y.second));

        std::copy(result.first, result.second,
                  std::ostream_iterator<ADOBE_VALUE_TYPE(I)>(std::cout, " "));
        std::cout << ")" << std::endl;

        return result;
    }
};

/**************************************************************************************************/

template <typename T>
struct myplus {
    typedef T second_argument_type;
    typedef T first_argument_type;
    typedef T result_type;

    result_type operator()(const first_argument_type& x, const second_argument_type& y) const {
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
    typedef T result_type;

    result_type operator()() const { return T(0); }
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

    partition_trivial(const P& x) : p(x) {}

    std::pair<I, I> operator()(I i) const {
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
I stable_partition_inplace_iterative(I f, I l, P p) {
    typedef partition_trivial<I, P> fun_t;
    typedef typename adobe::value_iterator<I, fun_t> val_iter;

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
    typedef bool result_type;

    bool operator()(const T& x) const { return x & 1; }
};

/**************************************************************************************************/

TEST_CASE("balanced reduction stably partitions odd and even values") {
    std::vector<int> set(20);

    adobe::iota(set.begin(), set.end(), 1);

    adobe::copy(set, std::ostream_iterator<int>(std::cout, " "));
    std::cout << std::endl;

    const auto middle = stable_partition_inplace_iterative(set.begin(), set.end(), is_odd<int>());
    CHECK(std::distance(set.begin(), middle) == 10);
    CHECK(set ==
          std::vector<int>{1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20});

    adobe::copy(set, std::ostream_iterator<int>(std::cout, " "));

    std::cout << std::endl;
}

/**************************************************************************************************/

TEST_CASE("balanced reduction applies standard and custom operations") {
    std::vector<double> set(20);

    adobe::iota(set.begin(), set.end(), 1);

    adobe::copy(set, std::ostream_iterator<double>(std::cout, " "));
    std::cout << std::endl;

    // just to test std::plus
    CHECK(adobe::reduce_balanced(set.begin(), set.end(), std::plus<double>()) == 210);

    // just to test std::multiplies
    CHECK(adobe::reduce_balanced(set.begin(), set.end(), std::multiplies<double>()) ==
          doctest::Approx(2432902008176640000.0));

    // now a more verbose version
    CHECK(adobe::reduce_balanced(set.begin(), set.end(), myplus<double>()) == 210);
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/
