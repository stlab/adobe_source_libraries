/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_EXTENTS_HPP
#define ADOBE_EXTENTS_HPP

#include <adobe/config.hpp>

#include <boost/operators.hpp>

#include <array>
#include <vector>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

template <typename T = int>
struct point_2d : boost::equality_comparable<point_2d<T>> {
    point_2d() : x_m(T()), y_m(T()) {}

    // Standard x/y coordinate ordering.
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    point_2d(const T& x, const T& y) : x_m(x), y_m(y) {}

    T x_m;
    T y_m;

    friend inline void swap(const point_2d& x, const point_2d& y) BOOST_NOEXCEPT {
        swap(x.x_m, y.x_m);
        swap(x.y_m, y.y_m);
    }

    friend inline auto operator==(const point_2d& x, const point_2d& y) -> bool {
        return (x.x_m == y.x_m) && (x.y_m == y.y_m);
    }
};

using pair_long_t = std::pair<int, int>;
using point_2d_t = point_2d<int>;
using guide_set_t = std::vector<int>;

// REVISIT (sparent) : points of interest need to be named entities. This will become:

#if 0
struct guide_set_t
{
    name_t name_m;
    int    offset_m;
};
typedef std::vector<guide_set_t> point_of_interest_set_t;
#endif

// REVISIT (sparent) : Open issue - are there "alignment" attributes on POIs?

struct extents_slices_t {
    // Preserve the public enum ABI.
    // NOLINTNEXTLINE(performance-enum-size)
    enum slice_select_t { horizontal, vertical };
};

/**************************************************************************************************/

struct extents_t :
#if !defined(ADOBE_NO_DOCUMENTATION)
    private extents_slices_t,
    boost::equality_comparable<extents_t>
#endif
{
    struct slice_t : boost::equality_comparable<slice_t> {
        slice_t() = default;

        int length_m{0};
        pair_long_t outset_m;
        pair_long_t frame_m;
        pair_long_t inset_m;
        guide_set_t guide_set_m;

        friend auto operator==(const slice_t& x, const slice_t& y) -> bool;
    };

    std::array<slice_t, 2> slice_m;

    auto vertical() -> slice_t& { return slice_m[extents_slices_t::vertical]; }
    auto horizontal() -> slice_t& { return slice_m[extents_slices_t::horizontal]; }

    [[nodiscard]] auto vertical() const -> const slice_t& {
        return slice_m[extents_slices_t::vertical];
    }
    [[nodiscard]] auto horizontal() const -> const slice_t& {
        return slice_m[extents_slices_t::horizontal];
    }

    auto height() -> int& { return vertical().length_m; }
    auto width() -> int& { return horizontal().length_m; }

    [[nodiscard]] auto height() const -> const int& { return vertical().length_m; }
    [[nodiscard]] auto width() const -> const int& { return horizontal().length_m; }

    friend auto operator==(const extents_t& x, const extents_t& y) -> bool;
};

/**************************************************************************************************/

#ifndef NDEBUG
auto operator<<(std::ostream& s, const extents_t& x) -> std::ostream&;
#endif

#ifndef NDEBUG
auto operator<<(std::ostream& s, const extents_t::slice_t& x) -> std::ostream&;
#endif

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

namespace std {

template <>
inline void swap(adobe::extents_t::slice_t& x, adobe::extents_t::slice_t& y) BOOST_NOEXCEPT {
    swap(x.length_m, y.length_m);
    swap(x.outset_m, y.outset_m);
    swap(x.frame_m, y.frame_m);
    swap(x.inset_m, y.inset_m);
    swap(x.guide_set_m, y.guide_set_m);
}

template <>
inline void swap(adobe::extents_t& x, adobe::extents_t& y) BOOST_NOEXCEPT {
    swap(x.slice_m, y.slice_m);
}

} // namespace std

/**************************************************************************************************/

#endif

/**************************************************************************************************/
