/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_CMATH_HPP
#define ADOBE_CMATH_HPP

#include <adobe/config.hpp>

#include <cmath>
#include <functional>

/**************************************************************************************************/

#define ADOBE_HAS_C99_STD_MATH_H

namespace adobe {

/**************************************************************************************************/

using std::double_t;
using std::float_t;

using std::lround;
using std::round;
using std::trunc;

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

template <typename A, typename R>
struct nearest_cast_fn;

/**************************************************************************************************/

inline auto round_half_up(double x) -> double { return std::floor(x + 0.5); }

inline auto round_half_up(float x) -> float { return std::floor(x + 0.5f); }

inline auto lround_half_up(double x) -> long { return static_cast<long>(std::floor(x + 0.5)); }

inline auto lround_half_up(float x) -> long { return static_cast<long>(std::floor(x + 0.5f)); }

/*
    REVISIT (sparent) : Should complete the rounding modes by providing a round_half_even()
    function.

    Names are borrowed from the EDA rounding modes:

    <http://www.gobosoft.com/eiffel/gobo/math/decimal/>
*/

/**************************************************************************************************/

template <typename R, typename A>
inline auto nearest_cast(const A& x) -> R {
    return nearest_cast_fn<A, R>()(x);
}

/**************************************************************************************************/

template <typename A, typename R>
struct nearest_cast_fn {
    auto operator()(const A& x) const -> R { return static_cast<R>(round_half_up(x)); }
};

template <typename A>
struct nearest_cast_fn<A, float> {
    auto operator()(const A& x) const -> float { return static_cast<float>(x); }
};

template <typename A>
struct nearest_cast_fn<A, double> {
    auto operator()(const A& x) const -> double { return static_cast<double>(x); }
};

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
