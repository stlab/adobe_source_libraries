/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_LAYOUT_ATTRIBUTES_HPP
#define ADOBE_LAYOUT_ATTRIBUTES_HPP

#include <adobe/config.hpp>
#include <adobe/extents.hpp>

#include <array>

/*!
\defgroup layout_attributes Layout Attributes
\ingroup layout_library
*/

namespace adobe {

/**************************************************************************************************/

/*!
\ingroup layout_attributes
*/
struct layout_attributes_alignment_t {
    // Preserve the public enum ABI.
    // NOLINTNEXTLINE(performance-enum-size)
    enum alignment_t {
        align_forward = 0, // Used as index for guide array.
        align_reverse = 1, // Used as index for guide array.
        align_center = 2,
        align_proportional = 3,
        align_forward_fill = 4,
        align_reverse_fill = 5,
        align_default = 6,
        align_fill = align_forward_fill,
        align_left_fill = align_forward_fill,
        align_right_fill = align_reverse_fill,
        align_top_fill = align_forward_fill,
        align_bottom_fill = align_reverse_fill,
        align_left = align_forward,
        align_right = align_reverse,
        align_top = align_forward,
        align_bottom = align_reverse
    };
};

/*!
\ingroup layout_attributes
*/
struct layout_attributes_placement_t {
    // Preserve the public enum ABI.
    // NOLINTNEXTLINE(performance-enum-size)
    enum placement_t { place_leaf, place_column, place_row, place_overlay };
};

/*!
\ingroup layout_attributes
*/
struct layout_attributes_t
#if !defined(ADOBE_NO_DOCUMENTATION)
    : public extents_slices_t,
      public layout_attributes_alignment_t,
      public layout_attributes_placement_t
#endif
{
    layout_attributes_t() : spacing_m(2, 0) {
        spacing_m[1] = 10; /* REVISIT FIXED VALUE container_spacing */
    }

    using spacing_t = std::vector<int>;

    struct slice_t {
        slice_t()

            = default;

        alignment_t alignment_m{align_default};
        bool suppress_m{false};
        bool balance_m{false};

        // containers only
        pair_long_t margin_m;
        alignment_t child_alignment_m{align_forward};
    };

    extents_t extents_m;
    int indent_m{0};
    bool create_m{true};
    spacing_t spacing_m;
    std::array<slice_t, 2> slice_m;

    // containers only
    placement_t placement_m{place_leaf};

    auto vertical() -> slice_t& { return slice_m[extents_slices_t::vertical]; }
    auto horizontal() -> slice_t& { return slice_m[extents_slices_t::horizontal]; }

    [[nodiscard]] auto vertical() const -> const slice_t& {
        return slice_m[extents_slices_t::vertical];
    }
    [[nodiscard]] auto horizontal() const -> const slice_t& {
        return slice_m[extents_slices_t::horizontal];
    }

    auto height() -> int& { return extents_m.height(); }
    auto width() -> int& { return extents_m.width(); }

    [[nodiscard]] auto height() const -> const int& { return extents_m.height(); }
    [[nodiscard]] auto width() const -> const int& { return extents_m.width(); }
};

/**************************************************************************************************/

/*!
\ingroup layout_attributes
*/
struct place_data_t
#if !defined(ADOBE_NO_DOCUMENTATION)
    : extents_slices_t
#endif
{
    struct slice_t {
#if !defined(ADOBE_NO_DOCUMENTATION)
        slice_t();
#endif

        int length_m = 0;
        int position_m = 0;
        pair_long_t outset_m;
        guide_set_t guide_set_m;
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
};

/*!
\ingroup layout_attributes
*/
inline auto top(const place_data_t& place_data) -> int { return place_data.vertical().position_m; }

/*!
\ingroup layout_attributes
*/
inline auto left(const place_data_t& place_data) -> int {
    return place_data.horizontal().position_m;
}

/*!
\ingroup layout_attributes
*/
inline auto top(place_data_t& place_data) -> int& { return place_data.vertical().position_m; }

/*!
\ingroup layout_attributes
*/
inline auto left(place_data_t& place_data) -> int& { return place_data.horizontal().position_m; }

/*!
\ingroup layout_attributes
*/
inline auto height(const place_data_t& place_data) -> int { return place_data.vertical().length_m; }

/*!
\ingroup layout_attributes
*/
inline auto width(const place_data_t& place_data) -> int {
    return place_data.horizontal().length_m;
}

/*!
\ingroup layout_attributes
*/
inline auto height(place_data_t& place_data) -> int& { return place_data.vertical().length_m; }

/*!
\ingroup layout_attributes
*/
inline auto width(place_data_t& place_data) -> int& { return place_data.horizontal().length_m; }

/*!
\ingroup layout_attributes
*/
inline auto bottom(const place_data_t& place_data) -> int {
    return top(place_data) + height(place_data);
}

/*!
\ingroup layout_attributes
*/
inline auto right(const place_data_t& place_data) -> int {
    return left(place_data) + width(place_data);
}

/**************************************************************************************************/
} // namespace adobe

#endif
