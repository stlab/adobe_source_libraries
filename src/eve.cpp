/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/eve.hpp>
#include <adobe/extents.hpp>
#include <adobe/implementation/algorithm_ranges.hpp>
#include <adobe/layout_attributes.hpp>
#include <adobe/poly.hpp>
#include <adobe/poly_placeable.hpp>
#include <boost/range/begin.hpp>
#include <boost/range/end.hpp>
#include <boost/range/iterator_range_core.hpp>
#include <cstddef>
#include <locale>
#include <stdexcept>
#include <stlab/algorithm/for_each_position.hpp>
#include <stlab/algorithm/numeric.hpp>

#include <algorithm>
#include <array>
#include <functional>
#include <iterator>
#include <utility>

#include <boost/iterator/filter_iterator.hpp>
#include <boost/iterator/transform_iterator.hpp>

#include <adobe/cassert.hpp>
#include <adobe/cmath.hpp>
#include <adobe/forest.hpp>
#include <adobe/functional.hpp>

#ifndef NDEBUG
#include <iostream>
#endif

/**************************************************************************************************/

using namespace std::placeholders;

/**************************************************************************************************/

namespace {

using adobe::eve_t;

struct filter_visible {
    auto operator()(const adobe::implementation::view_proxy_t& x) -> bool;
};

using cursor =
    adobe::filter_fullorder_iterator<adobe::eve_t::proxy_tree_t::iterator, filter_visible>;
using child_iterator = boost::filter_iterator<filter_visible, adobe::child_iterator<cursor>>;
using reverse_child_iterator = std::reverse_iterator<child_iterator>;

inline auto child_begin(cursor c) -> child_iterator {
    return {filter_visible(), adobe::child_begin(c), adobe::child_end(c)};
}

inline auto child_end(cursor c) -> child_iterator {
    return {filter_visible(), adobe::child_end(c), adobe::child_end(c)};
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

/*
    REVISIT (sparent) : namespace adobe::implementation used instead of unnamed to support friend
    in eve_t.
*/

namespace adobe::implementation {

/**************************************************************************************************/

struct view_proxy_t : adobe::extents_slices_t {
    view_proxy_t(layout_attributes_t, poly_placeable_t&);

    poly_placeable_t& placeable_m;

    bool visible_m{true};

    using fr_guide_set_t = std::array<guide_set_t, 2>;

    layout_attributes_t geometry_m; // REVISIT (sparent) : make const
    place_data_t place_m;

    int space_before_m;                    // populated from spacing_m of parent
    std::array<int, 2> container_length_m; // calculated length of container
    std::array<int, 2> measured_length_m;  // length of container children only

    std::array<fr_guide_set_t, 2> container_guide_set_m; // forward/reverse guide set for
    // container

    void calculate();
    void calculate_vertical();
    void place();

    void adjust(::child_iterator, ::child_iterator, slice_select_t);
    void solve_up(::child_iterator, ::child_iterator, slice_select_t slice);
    auto solve_down(::child_iterator, ::child_iterator, slice_select_t slice) -> bool;
    void layout(::child_iterator, ::child_iterator, slice_select_t slice);
    void flatten(::child_iterator,
                 ::child_iterator,
                 slice_select_t slice,
                 adobe::eve_t::evaluate_options_t);

    void adjust_outsets(::child_iterator, ::child_iterator, slice_select_t);
    void adjust_outsets_with(::child_iterator first, ::child_iterator last, slice_select_t slice);
    void adjust_outsets_cross(::child_iterator first, ::child_iterator last, slice_select_t slice);
    void adjust_with(::child_iterator first, ::child_iterator last, slice_select_t slice);
    void adjust_cross(::child_iterator first, ::child_iterator last, slice_select_t slice);
    void solve_up_with(::child_iterator first, ::child_iterator last, slice_select_t slice);
    void solve_up_cross(::child_iterator first, ::child_iterator last, slice_select_t slice);
    auto solve_down_with(::child_iterator first, ::child_iterator last, slice_select_t slice)
        -> bool;
    auto solve_down_cross(::child_iterator first, ::child_iterator last, slice_select_t slice)
        -> bool;
    void layout_with(::child_iterator first, ::child_iterator last, slice_select_t slice);
    void layout_cross(::child_iterator first, ::child_iterator last, slice_select_t slice);
};

/**************************************************************************************************/

} // namespace adobe::implementation

/**************************************************************************************************/
#if !defined(ADOBE_NO_DOCUMENTATION)
namespace {

inline auto filter_visible::operator()(const adobe::implementation::view_proxy_t& x) -> bool {
    return x.visible_m;
}

/**************************************************************************************************/

using slice_select_t = adobe::implementation::view_proxy_t::slice_select_t;
using apply_member_t = void (adobe::implementation::view_proxy_t::*)(::child_iterator,
                                                                     ::child_iterator,
                                                                     ::slice_select_t);

template <typename BeadIterator, ::apply_member_t Apply>
struct apply_to_children {
    using result_type = void;
    explicit apply_to_children(::slice_select_t select) : select_m(select) {}

    void operator()(BeadIterator iter) const {
        ((*iter).*Apply)(::child_begin(iter.base()), ::child_end(iter.base()), select_m);
    }

private:
    ::slice_select_t select_m;
};

/*
    REVISIT (sparent) : This is a quick fix for flatten - I think we could do much of what is
    here more efficiently.
*/

struct apply_flatten_t {
    using result_type = void;

    explicit apply_flatten_t(slice_select_t select, adobe::eve_t::evaluate_options_t options) :
        options_m(options), select_m(select) {}

    template <typename BeadIterator>
    void operator()(BeadIterator iter) {
        iter->flatten(::child_begin(iter.base()), ::child_end(iter.base()), select_m, options_m);
    }

private:
    adobe::eve_t::evaluate_options_t options_m;
    slice_select_t select_m;
};

/**************************************************************************************************/

auto is_with(adobe::eve_t::placement_t placement, adobe::eve_t::slice_select_t select) -> bool {
    return ((placement == adobe::eve_t::place_column) && (select == adobe::eve_t::vertical)) ||
           ((placement == adobe::eve_t::place_row) && (select == adobe::eve_t::horizontal));
}

/**************************************************************************************************/

} // namespace
#endif
/**************************************************************************************************/

// MARK: -

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

void set_margin(layout_attributes_t& container, int x) {
    container.slice_m[eve_t::horizontal].margin_m.first = x;
    container.slice_m[eve_t::horizontal].margin_m.second = x;
    container.slice_m[eve_t::vertical].margin_m.first = x;
    container.slice_m[eve_t::vertical].margin_m.second = x;
}

/**************************************************************************************************/

// MARK: -

/**************************************************************************************************/

class eve_t::implementation_t : private extents_slices_t {
public:
    implementation_t();

    ~implementation_t();

    auto evaluate(evaluate_options_t, int width, int height) -> std::pair<int, int>;
    auto adjust(evaluate_options_t options, int width, int height) -> std::pair<int, int>;
    auto add_placeable(iterator parent,
                       const layout_attributes_t& initial,
                       bool is_container_type,
                       poly_placeable_t& placeable,
                       bool reverse) -> iterator;
    void set_visible(iterator, bool);
    void set_layout_attributes(iterator, const layout_attributes_t&);

    void print_debug(std::ostream& os);

private:
    void solve(slice_select_t select);
    void layout(slice_select_t select, int optional_length);

    using postorder_iterator = edge_iterator<cursor, adobe::forest_trailing_edge>;
    using preorder_iterator = edge_iterator<cursor, adobe::forest_leading_edge>;

    auto postorder_range() -> boost::iterator_range<postorder_iterator> {
        return adobe::postorder_range(filter_fullorder_range(proxies_m, filter_visible()));
    }

    auto preorder_range() -> boost::iterator_range<preorder_iterator> {
        return adobe::preorder_range(filter_fullorder_range(proxies_m, filter_visible()));
    }

    proxy_tree_t proxies_m;
};

/**************************************************************************************************/

#if !defined(ADOBE_NO_DOCUMENTATION)
eve_t::eve_t() : object_m(new implementation_t()) {}

eve_t::~eve_t() { delete object_m; }
#endif

auto eve_t::evaluate(evaluate_options_t options, int width, int height) -> std::pair<int, int> {
    return object_m->evaluate(options, width, height);
}

auto eve_t::adjust(evaluate_options_t options, int width, int height) -> std::pair<int, int> {
    return object_m->adjust(options, width, height);
}

void eve_t::print_debug(std::ostream& os) { object_m->print_debug(os); }

auto eve_t::add_placeable(iterator parent,
                          const layout_attributes_t& initial,
                          bool is_container_type,      // is the element a container?
                          poly_placeable_t& placeable, // signals to call for the element
                          bool reverse) -> eve_t::iterator {
    return object_m->add_placeable(parent, initial, is_container_type, placeable, reverse);
}

void eve_t::set_visible(iterator c, bool visible) { return object_m->set_visible(c, visible); }

void eve_t::set_layout_attributes(iterator c, const layout_attributes_t& geometry) {
    return object_m->set_layout_attributes(c, geometry);
}

/**************************************************************************************************/

// MARK: -

/**************************************************************************************************/

eve_t::implementation_t::implementation_t() = default;

/**************************************************************************************************/

eve_t::implementation_t::~implementation_t() = default;

/**************************************************************************************************/

/*
    REVISIT (sparent) : This logic would be simplified with a root() function wich could be passed
    as the initial parent.
*/

auto eve_t::implementation_t::add_placeable(iterator parent,
                                            const layout_attributes_t& initial,
                                            bool is_container_type,
                                            poly_placeable_t& placeable,
                                            bool reverse) -> eve_t::iterator {
    if (parent == iterator()) parent = proxies_m.end();

    parent = proxies_m.insert(reverse ? std::next(adobe::leading_of(parent)) :
                                        adobe::trailing_of(parent),
                              implementation::view_proxy_t(initial, placeable));

    if (!is_container_type) parent->geometry_m.placement_m = place_leaf;

    return parent;
}

/**************************************************************************************************/

namespace {

constexpr auto to_string(eve_t::placement_t x) -> const char* {
    switch (x) {
        case eve_t::place_leaf:
            return "leaf";
        case eve_t::place_column:
            return "column";
        case eve_t::place_row:
            return "row";
        case eve_t::place_overlay:
            return "overlay";
    }
    // If you get here, it means you somehow have a placement_t whose value is invalid.
    // A static assertion would reject the function instead of checking this runtime path.
    // https://github.com/llvm/llvm-project/issues/23254
    // Remove the suppression when Linux clang-tidy accepts unreachable assertions.
    ADOBE_ASSERT(false); // NOLINT(cert-dcl03-c,misc-static-assert)
    return "invalid";
}

constexpr auto to_string(layout_attributes_alignment_t::alignment_t x) -> const char* {
    switch (x) {
        case layout_attributes_alignment_t::align_forward:
            return "forward";
        case layout_attributes_alignment_t::align_reverse:
            return "reverse";
        case layout_attributes_alignment_t::align_center:
            return "center";
        case layout_attributes_alignment_t::align_proportional:
            return "proportional";
        case layout_attributes_alignment_t::align_forward_fill:
            return "forward_fill";
        case layout_attributes_alignment_t::align_reverse_fill:
            return "reverse_fill";
        case layout_attributes_alignment_t::align_default:
            return "default";
    }
    // If you get here, it means you somehow have an alignment_t whose value is invalid.
    // A static assertion would reject the function instead of checking this runtime path.
    // https://github.com/llvm/llvm-project/issues/23254
    // Remove the suppression when Linux clang-tidy accepts unreachable assertions.
    ADOBE_ASSERT(false); // NOLINT(cert-dcl03-c,misc-static-assert)
    return "invalid";
}

///
/// This routine ensures the `os` is set to a default state such that output
/// to it will be in a consistent format. Restores formatting on normal return;
/// restoration is best-effort while preserving an exception from the operation.
///
/// \param os The stream to be formatted.
/// \param f A function to be called with the formatted stream.
///
template <class F>
void with_default_formatting(std::ostream& os, F&& f) {
    struct state_saver {
        state_saver(std::ostream& os) : _os(os) { _old.copyfmt(_os); }

        ~state_saver() {
            if (!_restored) {
                try {
                    restore();
                } catch (...) { // NOLINT(bugprone-empty-catch): Preserve the original exception.
                }
            }
        }

        void restore() {
            _restored = true;
            _os.copyfmt(_old);
        }

        std::ios _old{nullptr};
        std::ostream& _os;
        bool _restored = false;
    } saver(os);

    os.copyfmt(std::ios{nullptr});
    os.imbue(std::locale::classic());
    f(os);
    saver.restore();
}

} // namespace

/**************************************************************************************************/

void eve_t::implementation_t::set_visible(iterator c, bool visible) { c->visible_m = visible; }

void eve_t::implementation_t::set_layout_attributes(iterator c,
                                                    const layout_attributes_t& geometry) {
    c->geometry_m = geometry;
}

void eve_t::implementation_t::print_debug(std::ostream& output_stream) {
    with_default_formatting(output_stream, [&](std::ostream& os) -> void {
        iterator iter = proxies_m.begin();
        iterator last = proxies_m.end();
        std::size_t depth(0);

        for (; iter != last; ++iter) {
            if (iter.edge() == forest_trailing_edge) {
                --depth;
                if (has_children(iter)) {
                    os << std::string(depth * 4, ' ') << "}\n";
                }
                continue;
            }

            const implementation::view_proxy_t& proxy = *iter;
            const auto& g = proxy.geometry_m;
            const auto& h = proxy.place_m.horizontal();
            const auto& v = proxy.place_m.vertical();

            os << std::string(depth * 4, ' ');
            os << proxy.placeable_m.type_info().name();
            os << "(";
            os << "left: " << h.position_m;
            os << ", ";
            os << "top: " << v.position_m;
            os << ", ";
            os << "width: " << h.length_m;
            os << ", ";
            os << "height: " << v.length_m;
            os << ", ";
            os << "horizontal: " << to_string(g.horizontal().alignment_m);
            os << ", ";
            os << "vertical: " << to_string(g.vertical().alignment_m);
            os << ", ";
            os << "placement: " << to_string(g.placement_m);
            os << ")";

            if (has_children(iter)) {
                os << " {";
            } else {
                os << ";";
            }

            os << "\n";

            ++depth;
        }
    });
}

/**************************************************************************************************/

void eve_t::implementation_t::solve(slice_select_t select) {
    stlab::for_each_position(
        boost::begin(postorder_range()), boost::end(postorder_range()),
        apply_to_children<postorder_iterator, &implementation::view_proxy_t::solve_up>(select));

    // REVISIT (sparent) : HUGE opportunities to optimize this.

    // solve until things settle down.

    bool progress(false);

    /*
        REVISIT (sparent) : This loop should solve it in rougly log N passes
        We know that we are guaranteed to solve one guide completely per iteration
        and most often it should be several. But, I've been known to make a mistake or two
        (which could cause this loop to solve forever!). So we put a limiter on it and
        an assert.

    */
    proxy_tree_t::size_type limiter(proxies_m.size() + 1); // + 1 to account for the empty case

    do {
        --limiter;
        progress = false;

        for (preorder_iterator first(std::begin(preorder_range())),
             last(std::end(preorder_range()));
             first != last; ++first) {
            progress |=
                first->solve_down(::child_begin(first.base()), ::child_end(first.base()), select);
        }

        stlab::for_each_position(
            boost::begin(postorder_range()), boost::end(postorder_range()),
            ::apply_to_children<postorder_iterator, &implementation::view_proxy_t::solve_up>(
                select));

    } while (progress && limiter);

    ADOBE_ASSERT(limiter); // Failing to make forward progress - aborting.
}

/**************************************************************************************************/

void eve_t::implementation_t::layout(slice_select_t select, int optional_length) {
    // FILTER VISIBLE - this assumes a visible root

    if (!proxies_m.empty()) {
        place_data_t::slice_t& pslice(proxies_m.front().place_m.slice_m[select]);

        /*
            REVISIT (sparent) : This allows us to go sub-minimum. May revisit for wrapped
            containers.
        */

        pslice.length_m =
            optional_length ? optional_length : proxies_m.front().container_length_m[select];
    }

    stlab::for_each_position(
        boost::begin(preorder_range()), boost::end(preorder_range()),
        apply_to_children<preorder_iterator, &implementation::view_proxy_t::layout>(select));
}

/**************************************************************************************************/

auto eve_t::implementation_t::evaluate(evaluate_options_t options, int width, int height)
    -> std::pair<int, int> {
    // Calculate

    adobe::implementation::algorithm_ranges::for_each(boost::begin(postorder_range()),
                                                      boost::end(postorder_range()),
                                                      &proxy_tree_t::value_type::calculate);

    // adjust

    return adjust(options, width, height);
}

/**************************************************************************************************/

auto eve_t::implementation_t::adjust(evaluate_options_t options, int width, int height)
    -> std::pair<int, int> {
    // adjust

    stlab::for_each_position(
        boost::begin(postorder_range()), boost::end(postorder_range()),
        apply_to_children<postorder_iterator, &implementation::view_proxy_t::adjust>(horizontal));

    // solve

    solve(horizontal); // Not necessary
    layout(horizontal, width);

    // adjust outsets

    stlab::for_each_position(
        boost::begin(postorder_range()), boost::end(postorder_range()),
        apply_to_children<postorder_iterator, &implementation::view_proxy_t::adjust_outsets>(
            horizontal));

    // flatten

    stlab::for_each_position(boost::begin(preorder_range()), boost::end(preorder_range()),
                             apply_flatten_t(horizontal, options));

    // give the client a crack at adjusting vertical

    adobe::implementation::algorithm_ranges::for_each(
        boost::begin(postorder_range()), boost::end(postorder_range()),
        &proxy_tree_t::value_type::calculate_vertical);

    // adjust

    stlab::for_each_position(
        boost::begin(postorder_range()), boost::end(postorder_range()),
        apply_to_children<postorder_iterator, &implementation::view_proxy_t::adjust>(vertical));

    // solve

    solve(vertical);
    layout(vertical, height);

    // adjust outsets

    stlab::for_each_position(
        boost::begin(postorder_range()), boost::end(postorder_range()),
        apply_to_children<postorder_iterator, &implementation::view_proxy_t::adjust_outsets>(
            vertical));

    // flatten

    stlab::for_each_position(boost::begin(preorder_range()), boost::end(preorder_range()),
                             apply_flatten_t(vertical, options));

    // place

    adobe::implementation::algorithm_ranges::for_each(boost::begin(preorder_range()),
                                                      boost::end(preorder_range()),
                                                      &proxy_tree_t::value_type::place);

    return std::make_pair(proxies_m.front().place_m.horizontal().length_m,
                          proxies_m.front().place_m.vertical().length_m);
}

/**************************************************************************************************/

// MARK: -

/**************************************************************************************************/

namespace implementation {

/**************************************************************************************************/

view_proxy_t::view_proxy_t(adobe::layout_attributes_t d, poly_placeable_t& p) :
    placeable_m(p), geometry_m(std::move(d)) {}

/**************************************************************************************************/

void view_proxy_t::calculate() {
    /*
        REVISIT (sparent) : What we want is for the data from placeable widgets to be preserved
        unless they are explicity dirtied - rather than calling measure for every update.
        For now, there are several bugs caused by the measuring code in widgets assuming that
       the
        initial extents it is handed is a defaulted extents. Without that - some code
       accumulates
        metrics into the extents giving ever increasing growth when a window is resized (as an
        example). This fix is a hack - to just always clear the extents before measuring.
    */
    geometry_m.extents_m = extents_t();

    placeable_m.measure(geometry_m.extents_m);

    extents_t::slice_t& eslice = geometry_m.extents_m.horizontal();

    place_m.horizontal().length_m = eslice.length_m;
    place_m.horizontal().outset_m = eslice.outset_m;

    // Copy the guides over. Only non-surpressed guides will be updated.
    place_m.horizontal().guide_set_m = eslice.guide_set_m;

    /*
        REVISIT (sparent) : It becomes apparent here that we have a number of limitation which
        we should address:

        1. Containers cannot have their own guides to align items in their frame.
        2. Leaf nodes effectively have thier guides surpressed if they are aligned by anything
       other
            than forward or reverse. Should probably allow for fill, but that would make fill
            orthoganal to alignment.
    */

    /*
        REVISIT (sparent) : The vertical data should also be handled here to avoid the
       peformance
        hit in calculate_vertical() during a resize. I'll factor this code later.
    */

    container_length_m[horizontal] = eslice.length_m;
}

/**************************************************************************************************/

void view_proxy_t::calculate_vertical() {
    extents_t::slice_t& eslice = geometry_m.extents_m.vertical();

    if (auto* p = poly_cast<poly_placeable_twopass_t*>(&placeable_m)) {
        // We pass a copy of the geometry so client can't modify horizontal properties.
        extents_t vertical_stuff(geometry_m.extents_m);
        p->measure_vertical(vertical_stuff, place_m);
        eslice = vertical_stuff.vertical();
    }

    place_m.vertical().length_m = eslice.length_m;
    place_m.vertical().outset_m = eslice.outset_m;

    // Copy the guides over. Only non-surpressed guides will be updated.
    place_m.vertical().guide_set_m = eslice.guide_set_m;

    container_length_m[vertical] = eslice.length_m;
}

/**************************************************************************************************/

void view_proxy_t::place() { placeable_m.place(place_m); }

/**************************************************************************************************/

void view_proxy_t::adjust(::child_iterator first, ::child_iterator last, slice_select_t select) {
    if (geometry_m.placement_m == eve_t::place_leaf) return;

    for (::child_iterator iter(first); iter != last; ++iter) {
        layout_attributes_t::alignment_t& child_alignment(
            iter->geometry_m.slice_m[select].alignment_m);

        if (child_alignment == layout_attributes_t::align_default) {
            child_alignment = geometry_m.slice_m[select].child_alignment_m;
        }

        /*
            Now that we know the final alignment - we can copy the guides to the container
           guides.
            This is only done on leaf nodes because the guides will be propogated to the
           containers
            through either adjust_with or _cross.
        */
        if (iter->geometry_m.placement_m == eve_t::place_leaf) {
            switch (child_alignment) {
                case layout_attributes_t::align_forward:
                case layout_attributes_t::align_forward_fill: {
                    iter->container_guide_set_m[select][layout_attributes_t::align_forward] =
                        iter->geometry_m.extents_m.slice_m[select].guide_set_m;
                } break;
                case layout_attributes_t::align_reverse:
                case layout_attributes_t::align_reverse_fill: {
                    guide_set_t& guide_set(
                        iter->container_guide_set_m[select][layout_attributes_t::align_reverse]);

                    guide_set = iter->geometry_m.extents_m.slice_m[select].guide_set_m;

                    adobe::implementation::algorithm_ranges::transform(
                        boost::begin(guide_set), boost::end(guide_set), std::begin(guide_set),
                        [capture0 = iter->geometry_m.extents_m.slice_m[select].length_m](
                            auto&& PH1) -> auto {
                            return std::minus<int>()(capture0, std::forward<decltype(PH1)>(PH1));
                        });
                    adobe::implementation::algorithm_ranges::reverse(boost::begin(guide_set),
                                                                     boost::end(guide_set));
                } break;
                default:
                    break;
            }
        }
    }

    if (is_with(geometry_m.placement_m, select))
        adjust_with(first, last, select);
    else
        adjust_cross(first, last, select);
}

/**************************************************************************************************/

void view_proxy_t::solve_up(::child_iterator first, ::child_iterator last, slice_select_t select) {
    if (geometry_m.placement_m == adobe::eve_t::place_leaf) return;

    if (select == vertical) {
        if (geometry_m.placement_m == adobe::eve_t::place_column)
            solve_up_with(first, last, vertical);
        else
            solve_up_cross(first, last, vertical);
    } else {
        if (geometry_m.placement_m == adobe::eve_t::place_row)
            solve_up_with(first, last, horizontal);
        else
            solve_up_cross(first, last, horizontal);
    }
}

/**************************************************************************************************/

auto view_proxy_t::solve_down(::child_iterator first, ::child_iterator last, slice_select_t select)
    -> bool {
    bool result(false);

    if (geometry_m.placement_m == adobe::eve_t::place_leaf) return result;

    if (select == vertical) {
        if (geometry_m.placement_m == adobe::eve_t::place_column)
            result |= solve_down_with(first, last, vertical);
        else
            result |= solve_down_cross(first, last, vertical);
    } else {
        if (geometry_m.placement_m == adobe::eve_t::place_row)
            result |= solve_down_with(first, last, horizontal);
        else
            result |= solve_down_cross(first, last, horizontal);
    }

    return result;
}

/**************************************************************************************************/

void view_proxy_t::layout(::child_iterator first, ::child_iterator last, slice_select_t select) {
    if (geometry_m.placement_m == adobe::eve_t::place_leaf) return;

    if (select == vertical) {
        if (geometry_m.placement_m == adobe::eve_t::place_column)
            layout_with(first, last, vertical);
        else
            layout_cross(first, last, vertical);
    } else {
        if (geometry_m.placement_m == adobe::eve_t::place_row)
            layout_with(first, last, horizontal);
        else
            layout_cross(first, last, horizontal);
    }
}

/**************************************************************************************************/

void view_proxy_t::flatten(::child_iterator first,
                           ::child_iterator last,
                           slice_select_t select,
                           adobe::eve_t::evaluate_options_t options) {
    // Push the guides into the element being placed.

    guide_set_t& guide_set(place_m.slice_m[select].guide_set_m);

    switch (geometry_m.slice_m[select].alignment_m) {
        case layout_attributes_t::align_forward:
        case layout_attributes_t::align_forward_fill: {
            guide_set = container_guide_set_m[select][layout_attributes_t::align_forward];
        } break;
        case layout_attributes_t::align_reverse:
        case layout_attributes_t::align_reverse_fill: {
            guide_set = container_guide_set_m[select][layout_attributes_t::align_reverse];
            adobe::implementation::algorithm_ranges::transform(
                boost::begin(guide_set), boost::end(guide_set), std::begin(guide_set),
                [capture0 = place_m.slice_m[select].length_m](auto&& PH1) -> auto {
                    return std::minus<int>()(capture0, std::forward<decltype(PH1)>(PH1));
                });
            adobe::implementation::algorithm_ranges::reverse(boost::begin(guide_set),
                                                             boost::end(guide_set));
        } break;
        default:
            break;
    }

    // Flatten the coordinate system if needed for the children.

    if (options == adobe::eve_t::evaluate_nested && geometry_m.create_m) return;

    int position(place_m.slice_m[select].position_m);

    for (; first != last; ++first) {
        first->place_m.slice_m[select].position_m += position;
    }
}

/**************************************************************************************************/

void view_proxy_t::adjust_outsets(::child_iterator first,
                                  ::child_iterator last,
                                  slice_select_t select) {
    if (select == vertical) {
        if (geometry_m.placement_m == adobe::eve_t::place_column)
            adjust_outsets_with(first, last, vertical);
        else
            adjust_outsets_cross(first, last, vertical);
    } else {
        if (geometry_m.placement_m == adobe::eve_t::place_row)
            adjust_outsets_with(first, last, horizontal);
        else
            adjust_outsets_cross(first, last, horizontal);
    }
}

/**************************************************************************************************/

void view_proxy_t::adjust_outsets_with(::child_iterator first,
                                       ::child_iterator last,
                                       slice_select_t select) {
    const extents_t::slice_t& eslice(geometry_m.extents_m.slice_m[select]);
    place_data_t::slice_t& pslice(place_m.slice_m[select]);

    if (first == last) {
        pslice.outset_m = eslice.outset_m;
        return;
    }

    --last;

    adobe::place_data_t::slice_t& leading_pslice(first->place_m.slice_m[select]);
    adobe::place_data_t::slice_t& trailing_pslice(last->place_m.slice_m[select]);

    int leading_outset_position = leading_pslice.position_m - leading_pslice.outset_m.first;

    // trailing_outset_position is measured as distance from edge to inside (like frame)
    int trailing_outset_position =
        pslice.length_m -
        (trailing_pslice.position_m + trailing_pslice.length_m + trailing_pslice.outset_m.second);

// REVISIT (sparent) : We need a warning mechanism to report this issue!
#ifndef NDEBUG
    if (!(!eslice.frame_m.first || (leading_outset_position >= eslice.frame_m.first))) {
        std::cerr << "WARNING (sparent) : outset collision." << '\n';
    }
#endif

    pslice.outset_m.first = std::max(pslice.outset_m.first, -leading_outset_position);

#ifndef NDEBUG
    if (!(!eslice.frame_m.second || (trailing_outset_position >= eslice.frame_m.second))) {
        std::cerr << "WARNING (sparent) : outset collision." << '\n';
    }
#endif

    pslice.outset_m.second = std::max(pslice.outset_m.second, -trailing_outset_position);
}

/**************************************************************************************************/

void view_proxy_t::adjust_outsets_cross(::child_iterator first,
                                        ::child_iterator last,
                                        slice_select_t select) {
    const extents_t::slice_t& eslice(geometry_m.extents_m.slice_m[select]);
    place_data_t::slice_t& pslice(place_m.slice_m[select]);

    if (first == last) {
        pslice.outset_m = eslice.outset_m;
        return;
    }

    // start by assuming enough space for the frame.
    int leading_outset_position = eslice.frame_m.first;
    int trailing_outset_position = eslice.frame_m.second;

    for (::child_iterator iter(first); iter != last; ++iter) {
        place_data_t::slice_t& iter_pslice(iter->place_m.slice_m[select]);

        leading_outset_position =
            std::min(leading_outset_position, iter_pslice.position_m - iter_pslice.outset_m.first);

        // trailing_outset_position is measured as distance from edge to inside (like frame)
        trailing_outset_position =
            std::min(trailing_outset_position,
                     pslice.length_m - (iter_pslice.position_m + iter_pslice.length_m +
                                        iter_pslice.outset_m.second));
    }

// REVISIT (sparent) : We need a warning mechanism to report this issue!
#ifndef NDEBUG
    if (!(!eslice.frame_m.first || (leading_outset_position >= eslice.frame_m.first))) {
        std::cerr << "WARNING (sparent) : outset collision." << '\n';
    }
#endif

    pslice.outset_m.first = std::max(pslice.outset_m.first, -leading_outset_position);

#ifndef NDEBUG
    if (!(!eslice.frame_m.second || (trailing_outset_position >= eslice.frame_m.second))) {
        std::cerr << "WARNING (sparent) : outset collision." << '\n';
    }
#endif

    pslice.outset_m.second = std::max(pslice.outset_m.second, -trailing_outset_position);
}

/**************************************************************************************************/

void view_proxy_t::layout_with(::child_iterator first,
                               ::child_iterator last,
                               slice_select_t select) {
    if (first == last) return;

    const layout_attributes_t::slice_t& gslice(geometry_m.slice_m[select]);
    const extents_t::slice_t& eslice(geometry_m.extents_m.slice_m[select]);
    place_data_t::slice_t& pslice(place_m.slice_m[select]);

    /*
    REVISIT (sparent) : Something to think about. Counting the number of children could be
    expressed as count_if that takes a "within set" as a predicate.
    */

    /*
    REVISIT (sparent) : The extra space should be destributed to the items in blocks - up to the
    first guide, then to the next.
    */

    // count the number of children to distribute any additional space

    int padded_count(0);

    for (::child_iterator iter(first); iter != last; ++iter) {
        switch (iter->geometry_m.slice_m[select].alignment_m) {
            case adobe::layout_attributes_t::align_center:
            case adobe::layout_attributes_t::align_proportional:
            case adobe::layout_attributes_t::align_forward_fill:
            case adobe::layout_attributes_t::align_reverse_fill:
                ++padded_count;
                break;
            default:
                break;
        }
    }

    // calculate the additional per/item space

    int remaining_additional_length(pslice.length_m - measured_length_m[select]);

    int available_length(pslice.length_m - gslice.margin_m.first - gslice.margin_m.second -
                         eslice.frame_m.first - eslice.frame_m.second);

    // place any reverse align items
    int rlength = pslice.length_m - (gslice.margin_m.second + eslice.frame_m.second);

    ::reverse_child_iterator riter(last);
    ::reverse_child_iterator rlast(first);

    auto reverse_guide_iter(
        container_guide_set_m[select][layout_attributes_t::align_reverse].begin());

    for (; riter != rlast; ++riter) {
        const layout_attributes_t::slice_t& iter_gslice(riter->geometry_m.slice_m[select]);

        if (iter_gslice.alignment_m != layout_attributes_t::align_reverse &&
            iter_gslice.alignment_m != layout_attributes_t::align_reverse_fill)
            break;

        place_data_t::slice_t& iter_pslice(riter->place_m.slice_m[select]);
        guide_set_t& reverse_child_guide_set(
            riter->container_guide_set_m[select][layout_attributes_t::align_reverse]);

        iter_pslice.length_m = riter->container_length_m[select];

        // These items are offset by their guides

        if (!iter_gslice.suppress_m && reverse_child_guide_set.size()) {
            if (riter->geometry_m.placement_m == eve_t::place_leaf) {
                rlength -= *reverse_guide_iter - reverse_child_guide_set.front();
            }
            std::advance(reverse_guide_iter,
                         static_cast<guide_set_t::difference_type>(reverse_child_guide_set.size()));
        }

        /*
            REVISIT (sparent) : Filled items fill forward. The space behind is going to
            be dead space... It would be good to allow it to be filled.
        */

        if (iter_gslice.alignment_m == adobe::layout_attributes_t::align_reverse_fill) {
            ADOBE_ASSERT(padded_count &&
                         "align_reverse_fill item not accounted for in padded_count.");
            int additional_length(remaining_additional_length / padded_count);

            --padded_count;
            remaining_additional_length -= additional_length;

            iter_pslice.length_m = riter->container_length_m[select] + additional_length;
        }

        iter_pslice.position_m = rlength - iter_pslice.length_m;

        rlength -= iter_pslice.length_m + riter->space_before_m;
    }

    // place any forward items

    int zero_length = gslice.margin_m.first + eslice.frame_m.first;
    int length = zero_length;

    auto guide_iter(container_guide_set_m[select][layout_attributes_t::align_forward].begin());

    for (::child_iterator iter(first); iter != riter.base(); ++iter) {
        const layout_attributes_t::slice_t& iter_gslice(iter->geometry_m.slice_m[select]);
        place_data_t::slice_t& iter_pslice(iter->place_m.slice_m[select]);

        guide_set_t& forward_child_guide_set(
            iter->container_guide_set_m[select][layout_attributes_t::align_forward]);

        length += iter->space_before_m;

        if (iter_gslice.alignment_m != adobe::layout_attributes_t::align_fill) {
            iter_pslice.length_m = iter->container_length_m[select];
        }

        int additional_length(0);

        switch (iter_gslice.alignment_m) {
            case adobe::layout_attributes_t::align_forward_fill:
            case adobe::layout_attributes_t::align_center:
            case adobe::layout_attributes_t::align_proportional: {
                ADOBE_ASSERT(padded_count && "item not accounted for in padded_count.");
                additional_length = remaining_additional_length / padded_count;
                --padded_count;
                remaining_additional_length -= additional_length;
            } break;
            default:
                break;
        }

        switch (iter_gslice.alignment_m) {
            case layout_attributes_t::align_forward:
            case layout_attributes_t::align_forward_fill: {
                // These items are offset by their guides

                if (!iter_gslice.suppress_m && forward_child_guide_set.size()) {
                    if (iter->geometry_m.placement_m == eve_t::place_leaf) {
                        length = *guide_iter - forward_child_guide_set.front();
                    }
                    std::advance(guide_iter, static_cast<guide_set_t::difference_type>(
                                                 forward_child_guide_set.size()));
                }

                /*
                    REVISIT (sparent) : Filled items fill forward. The space to behind is going to
                    be dead space... It would be good to allow it to be filled.
                */

                if (iter_gslice.alignment_m == adobe::layout_attributes_t::align_forward_fill) {
                    iter_pslice.length_m = iter->container_length_m[select] + additional_length;
                }

                iter_pslice.position_m = length;
            } break;
            case adobe::layout_attributes_t::align_center: {
                int block_length(iter->container_length_m[select] + additional_length);
                iter_pslice.position_m =
                    length + (block_length - iter->container_length_m[select]) / 2;
                length += additional_length;
            } break;
            case adobe::layout_attributes_t::align_proportional: {
                int block_length(iter->container_length_m[select] + additional_length);
                double proportion(static_cast<double>(length - zero_length) /
                                  static_cast<double>(available_length - block_length));
                iter_pslice.position_m =
                    length +
                    static_cast<int>(adobe::lround_half_up(proportion * additional_length));
                length += additional_length;
            } break;
            case adobe::layout_attributes_t::align_reverse:
            case adobe::layout_attributes_t::align_reverse_fill:
                /*
                    REVISIT (sparent) : This is a runtime error and needs to go through the stream
                    error reporting mechanism.
                */
                throw std::logic_error("Right align item before other item.");
            default:
                break;
        }

        length += iter_pslice.length_m;
    }
}

/**************************************************************************************************/

void view_proxy_t::layout_cross(::child_iterator first,
                                ::child_iterator last,
                                slice_select_t select) {
    const layout_attributes_t::slice_t& gslice(geometry_m.slice_m[select]);
    const extents_t::slice_t& eslice(geometry_m.extents_m.slice_m[select]);
    place_data_t::slice_t& pslice(place_m.slice_m[select]);

    // calculate a base for the child position.

    int length = gslice.margin_m.first + eslice.frame_m.first;
    int rlength = pslice.length_m - (gslice.margin_m.second + eslice.frame_m.second);

    for (::child_iterator iter(first); iter != last; ++iter) {
        const layout_attributes_t::slice_t& iter_gslice(iter->geometry_m.slice_m[select]);
        place_data_t::slice_t& iter_pslice(iter->place_m.slice_m[select]);

        guide_set_t& forward_child_guide_set(
            iter->container_guide_set_m[select][layout_attributes_t::align_forward]);
        guide_set_t& reverse_child_guide_set(
            iter->container_guide_set_m[select][layout_attributes_t::align_reverse]);

        if (iter_gslice.alignment_m != adobe::layout_attributes_t::align_fill) {
            iter_pslice.length_m = iter->container_length_m[select];
        }

        int iter_length(length);
        int iter_rlength(rlength);

        switch (iter_gslice.alignment_m) {
            case layout_attributes_t::align_forward:
            case layout_attributes_t::align_forward_fill:
                iter_length += iter->geometry_m.indent_m;
                break;
            case layout_attributes_t::align_reverse:
            case layout_attributes_t::align_reverse_fill:
                iter_rlength -= iter->geometry_m.indent_m;
                break;
            default:
                break;
        }

        switch (iter_gslice.alignment_m) {
            case layout_attributes_t::align_forward:
            case layout_attributes_t::align_forward_fill: {
                if ((iter->geometry_m.placement_m == eve_t::place_leaf) &&
                    !iter_gslice.suppress_m && forward_child_guide_set.size()) {
                    iter_length =
                        container_guide_set_m[select][layout_attributes_t::align_forward].front() -
                        forward_child_guide_set.front();
                }

                if (iter_gslice.alignment_m == layout_attributes_t::align_forward_fill) {
                    iter_pslice.length_m = iter_rlength - iter_length;
                }

                iter_pslice.position_m = iter_length;
            } break;
            case layout_attributes_t::align_reverse:
            case layout_attributes_t::align_reverse_fill: {
                if ((iter->geometry_m.placement_m == eve_t::place_leaf) &&
                    !iter_gslice.suppress_m && reverse_child_guide_set.size()) {
                    iter_rlength =
                        pslice.length_m -
                        (container_guide_set_m[select][layout_attributes_t::align_reverse].front() -
                         reverse_child_guide_set.front());
                }

                if (iter_gslice.alignment_m == layout_attributes_t::align_reverse_fill) {
                    iter_pslice.length_m = iter_rlength - iter_length;
                }

                iter_pslice.position_m = iter_rlength - iter->container_length_m[select];
            } break;
            case layout_attributes_t::align_center:
            case layout_attributes_t::align_proportional:
                iter_pslice.position_m =
                    (iter_rlength + iter_length - iter->container_length_m[select]) / 2;
                break;
            default:
                break;
        }
    }
}

/**************************************************************************************************/

void view_proxy_t::adjust_with(::child_iterator first,
                               ::child_iterator last,
                               slice_select_t select) {
    // set the spacing for each of our children.

    /*
    REVISIT (sparent) : I'm still struggling to write a concise version of this section.

    Things to note:
        1. we need a make_tranform_range().
        2. This function should be passed _range_ instead of first, last.
        3. complain to boost again about bind/mem_fn not dealing with non-const member
    references.

    ----

    typedef adobe::mem_data_t<view_proxy_t, int>            transform_function;
    typedef boost::transform_iterator<transform_function>   tranform_iterator;
    typedef boost::tranform_range<tranform_iterator>        tranform_range;

    tranform_range child_spacing_range(
            adobe::make_tranform_range(range, adobe::mem_data(&view_proxy_t::space_before_m));

    ADOBE_ASSERT(!geometry_m.spacing_m.empty());

    std::fill(
        adobe::copy_bound(geometry.spacing_m, child_spacing_range).second,
        std::end(child_spacing_range), geometry_m.spacing_m.back());
    */

    using difference_type = layout_attributes_t::spacing_t::difference_type;

    const difference_type copy_count(
        std::min(static_cast<difference_type>(geometry_m.spacing_m.size()),
                 static_cast<difference_type>(std::distance(first, last))));

    ADOBE_ASSERT(!geometry_m.spacing_m.empty());

    std::fill(std::copy(geometry_m.spacing_m.begin(), geometry_m.spacing_m.begin() + copy_count,
                        boost::make_transform_iterator(
                            first, adobe::mem_data(&view_proxy_t::space_before_m))),
              boost::make_transform_iterator(last, adobe::mem_data(&view_proxy_t::space_before_m)),
              geometry_m.spacing_m.back());

    // size the container guide set based on the number of guides our children have.

    /*
    REVISIT (sparent) : I'm sure there is oportunity to do less work here but we clear the
    guides
    so we can re-adjust on a size adjust.
    */

    container_guide_set_m[select][layout_attributes_t::align_forward].clear();
    container_guide_set_m[select][layout_attributes_t::align_reverse].clear();

    /*
    REVISIT (sparent) : This is a good candidate for using boost::lambda and accumlate.
    There may also be the notion of an iterator adaptor that adapts iterator to pointer
    to behave as a simple iterator.
    */

    std::size_t forward_guide_count(0);
    std::size_t reverse_guide_count(0);

    for (::child_iterator iter(first); iter != last; ++iter) {
        layout_attributes_t::slice_t& gslice(iter->geometry_m.slice_m[select]);
        if (!gslice.suppress_m) {
            switch (gslice.alignment_m) {
                case layout_attributes_t::align_forward: {
                    forward_guide_count +=
                        iter->container_guide_set_m[select][layout_attributes_t::align_forward]
                            .size();
                } break;
                case layout_attributes_t::align_reverse: {
                    reverse_guide_count +=
                        iter->container_guide_set_m[select][layout_attributes_t::align_reverse]
                            .size();
                } break;
                case layout_attributes_t::align_forward_fill:
                case layout_attributes_t::align_reverse_fill: {
                    forward_guide_count +=
                        iter->container_guide_set_m[select][layout_attributes_t::align_forward]
                            .size();
                    reverse_guide_count +=
                        iter->container_guide_set_m[select][layout_attributes_t::align_reverse]
                            .size();
                } break;
                default:
                    gslice.suppress_m = true;
                    break;
            }
        }
    }

    container_guide_set_m[select][layout_attributes_t::align_forward].resize(forward_guide_count);
    container_guide_set_m[select][layout_attributes_t::align_reverse].resize(reverse_guide_count);
}

/**************************************************************************************************/

void view_proxy_t::adjust_cross(::child_iterator first,
                                ::child_iterator last,
                                slice_select_t select) {
    // size the container guide set based on the number of guides our children have.

    /*
    REVISIT (sparent) : I'm sure there is oportunity to do less work here but we clear the
    guides
    so we can re-adjust on a size adjust.
    */

    container_guide_set_m[select][layout_attributes_t::align_forward].clear();
    container_guide_set_m[select][layout_attributes_t::align_reverse].clear();

    /*
    REVISIT (sparent) : This is a good candidate for using boost::lambda and accumlate.
    There may also be the notion of an iterator adaptor that adapts iterator to pointer
    to behave as a simple iterator.
    */

    std::size_t forward_guide_count(0);
    std::size_t reverse_guide_count(0);

    for (::child_iterator iter(first); iter != last; ++iter) {
        layout_attributes_t::slice_t& gslice(iter->geometry_m.slice_m[select]);

        if (gslice.suppress_m) continue;

        switch (gslice.alignment_m) {
            case layout_attributes_t::align_forward: {
                forward_guide_count = std::max(
                    forward_guide_count,
                    iter->container_guide_set_m[select][layout_attributes_t::align_forward].size());
            } break;
            case layout_attributes_t::align_reverse: {
                reverse_guide_count = std::max(
                    reverse_guide_count,
                    iter->container_guide_set_m[select][layout_attributes_t::align_reverse].size());
            } break;
            case layout_attributes_t::align_forward_fill:
            case layout_attributes_t::align_reverse_fill: {
                forward_guide_count = std::max(
                    forward_guide_count,
                    iter->container_guide_set_m[select][layout_attributes_t::align_forward].size());
                reverse_guide_count = std::max(
                    reverse_guide_count,
                    iter->container_guide_set_m[select][layout_attributes_t::align_reverse].size());
            } break;
            default:
                gslice.suppress_m = true;
                break;
        }
    }

    container_guide_set_m[select][layout_attributes_t::align_forward].resize(forward_guide_count);
    container_guide_set_m[select][layout_attributes_t::align_reverse].resize(reverse_guide_count);
}

/**************************************************************************************************/

void view_proxy_t::solve_up_with(::child_iterator first,
                                 ::child_iterator last,
                                 slice_select_t select) {
    const layout_attributes_t::slice_t& gslice(geometry_m.slice_m[select]);
    const extents_t::slice_t& eslice(geometry_m.extents_m.slice_m[select]);
    int length(eslice.frame_m.first + gslice.margin_m.first);
    int rlength(eslice.frame_m.second + gslice.margin_m.second);

    guide_set_t& forward_guide_set(
        container_guide_set_m[select][layout_attributes_t::align_forward]);
    guide_set_t& reverse_guide_set(
        container_guide_set_m[select][layout_attributes_t::align_reverse]);
    auto forward_guide_iter(forward_guide_set.begin());
    auto reverse_guide_iter(reverse_guide_set.begin());

    int additional_rlength(rlength);

    // accumulate the length and update the position.

    for (::reverse_child_iterator rfirst(last), rlast(first); rfirst != rlast; ++rfirst) {
        switch (rfirst->geometry_m.slice_m[select].alignment_m) {
            case layout_attributes_t::align_reverse:
            case layout_attributes_t::align_reverse_fill:
            case layout_attributes_t::align_forward_fill: {
                if (rfirst->geometry_m.slice_m[select].suppress_m) break;

                auto reverse_first_guide(reverse_guide_iter);
                guide_set_t& reverse_child_guide_set(
                    rfirst->container_guide_set_m[select][layout_attributes_t::align_reverse]);

                for (auto guide(reverse_child_guide_set.begin());
                     guide != reverse_child_guide_set.end(); ++guide, ++reverse_guide_iter) {
                    ADOBE_ASSERT(reverse_guide_iter != reverse_guide_set.end());
                    *reverse_guide_iter = std::max(*reverse_guide_iter, *guide + rlength);
                }

                if ((rfirst->geometry_m.placement_m == adobe::eve_t::place_leaf) &&
                    reverse_child_guide_set.size()) {
                    ADOBE_ASSERT(reverse_first_guide != reverse_guide_set.end());
                    int current_rlength(rlength);
                    rlength = *reverse_first_guide - reverse_child_guide_set.front();
                    additional_rlength += rlength - current_rlength;
                }
            } break;
            default:
                break;
        }

        rlength += rfirst->container_length_m[select] + rfirst->space_before_m;
    }

    for (::child_iterator iter(first); iter != last; ++iter) {
        length += iter->space_before_m;

        switch (iter->geometry_m.slice_m[select].alignment_m) {
            case layout_attributes_t::align_forward:
            case layout_attributes_t::align_forward_fill:
            case layout_attributes_t::align_reverse_fill: {
                if (iter->geometry_m.slice_m[select].suppress_m) break;

                auto forward_first_guide(forward_guide_iter);
                guide_set_t& forward_child_guide_set(
                    iter->container_guide_set_m[select][layout_attributes_t::align_forward]);

                for (auto guide(forward_child_guide_set.begin());
                     guide != forward_child_guide_set.end(); ++guide, ++forward_guide_iter) {
                    ADOBE_ASSERT(forward_guide_iter != forward_guide_set.end());
                    *forward_guide_iter = std::max(*forward_guide_iter, *guide + length);
                }

                if ((iter->geometry_m.placement_m == adobe::eve_t::place_leaf) &&
                    forward_child_guide_set.size()) {
                    ADOBE_ASSERT(forward_first_guide != forward_guide_set.end());
                    length = *forward_first_guide - forward_child_guide_set.front();
                }
            } break;
            default:
                break;
        }

        length += iter->container_length_m[select];
    }

    // balance the guides

    if (gslice.balance_m && forward_guide_set.size() > 2) {
        guide_set_t::iterator iter{stlab::max_adjacent_difference(boost::begin(forward_guide_set),
                                                                  boost::end(forward_guide_set))};

        guide_set_t::value_type accumulate(forward_guide_set.front());

        std::generate(std::next(forward_guide_set.begin()), forward_guide_set.end(),
                      [&, _difference = *std::next(iter) - *iter]() -> guide_set_t::value_type {
                          return accumulate += _difference;
                      });
    }

    length += additional_rlength;

    // update properties on this container.

    measured_length_m[select] = length;
    container_length_m[select] = std::max(length, container_length_m[select]);
}

/**************************************************************************************************/

auto view_proxy_t::solve_down_with(::child_iterator first,
                                   ::child_iterator last,
                                   slice_select_t select) -> bool {
    bool result(false);
    const layout_attributes_t::slice_t& gslice(geometry_m.slice_m[select]);
    const extents_t::slice_t& eslice(geometry_m.extents_m.slice_m[select]);
    int length(eslice.frame_m.first + gslice.margin_m.first);
    int rlength(eslice.frame_m.second + gslice.margin_m.second);
    auto guide_iter(container_guide_set_m[select][layout_attributes_t::align_forward].begin());
    auto reverse_guide_iter(
        container_guide_set_m[select][layout_attributes_t::align_reverse].begin());

    // accumulate the length and update the position.

    /*
        REVISIT (sparent) : After we move the guides on a container we don't know if we need to
        move the guides on subsequent children because the container may (or may not) grow in
        response. If it grows, it will shift the sibling over, which may resolve the guide for
       us.

        Becuase of this, we break out of this loop once we've adjusted one guide on one
       container.
        ... I suspect there is a pathelogical case here that's tending towards N^2. I need to
        revist how we are solving but the actual case where this happens is complex enough
        (requiring 4 levels of nesting with two guides) that I don't think it is a huge problem.
    */

    for (::reverse_child_iterator rfirst(last), rlast(first); rfirst != rlast && !result;
         ++rfirst) {
        switch (rfirst->geometry_m.slice_m[select].alignment_m) {
            case layout_attributes_t::align_reverse:
            case layout_attributes_t::align_reverse_fill:
            case layout_attributes_t::align_forward_fill: {
                if (rfirst->geometry_m.slice_m[select].suppress_m) break;

                guide_set_t& child_guide_set(
                    rfirst->container_guide_set_m[select][layout_attributes_t::align_reverse]);

                auto guide(child_guide_set.begin());
                auto guide_last(child_guide_set.end());

                if ((rfirst->geometry_m.placement_m == eve_t::place_leaf) && guide != guide_last) {
                    // Snap the current postion to the guide.
                    ADOBE_ASSERT(
                        reverse_guide_iter !=
                        container_guide_set_m[select][layout_attributes_t::align_reverse].end());
                    rlength = *reverse_guide_iter++ - *guide++;
                }

                for (; guide != guide_last; ++guide, ++reverse_guide_iter) {
                    ADOBE_ASSERT(
                        reverse_guide_iter !=
                        container_guide_set_m[select][layout_attributes_t::align_reverse].end());
                    int new_guide(*reverse_guide_iter - rlength);

                    if (new_guide != *guide) {
                        result = true;
                        *guide = new_guide;
                    }
                }
            } break;
            default:
                break;
        }

        rlength += rfirst->container_length_m[select] + rfirst->space_before_m;
    }

    if (result) return result;

    for (::child_iterator iter(first); (iter != last) && !result; ++iter) {
        length += iter->space_before_m;

        switch (iter->geometry_m.slice_m[select].alignment_m) {
            case layout_attributes_t::align_forward:
            case layout_attributes_t::align_forward_fill:
            case layout_attributes_t::align_reverse_fill: {
                if (iter->geometry_m.slice_m[select].suppress_m) break;

                guide_set_t& child_guide_set(
                    iter->container_guide_set_m[select][layout_attributes_t::align_forward]);

                auto guide(child_guide_set.begin());
                auto guide_last(child_guide_set.end());

                if ((iter->geometry_m.placement_m == adobe::eve_t::place_leaf) &&
                    guide != guide_last) {
                    // Snap the current postion to the guide.
                    ADOBE_ASSERT(
                        guide_iter !=
                        container_guide_set_m[select][layout_attributes_t::align_forward].end());
                    length = *guide_iter++ - *guide++;
                }

                for (; guide != guide_last; ++guide, ++guide_iter) {
                    ADOBE_ASSERT(
                        guide_iter !=
                        container_guide_set_m[select][layout_attributes_t::align_forward].end());
                    int new_guide(*guide_iter - length);

                    if (new_guide != *guide) {
                        result = true;
                        *guide = new_guide;
                    }
                }
            } break;
            default:
                break;
        }

        length += iter->container_length_m[select];
    }

    return result;
}

/**************************************************************************************************/

void view_proxy_t::solve_up_cross(::child_iterator first,
                                  ::child_iterator last,
                                  slice_select_t select) {
    const layout_attributes_t::slice_t& gslice(geometry_m.slice_m[select]);
    const extents_t::slice_t& eslice(geometry_m.extents_m.slice_m[select]);
    int near_additional(eslice.frame_m.first + gslice.margin_m.first);
    int far_additional(eslice.frame_m.second + gslice.margin_m.second);
    guide_set_t& forward_guide_set(
        container_guide_set_m[select][layout_attributes_t::align_forward]);
    guide_set_t& reverse_guide_set(
        container_guide_set_m[select][layout_attributes_t::align_reverse]);

    // Solve for guides

    for (::child_iterator iter(first); iter != last; ++iter) {
        const layout_attributes_t::slice_t& iter_gslice(iter->geometry_m.slice_m[select]);

        if (iter_gslice.suppress_m) continue;

        int forward_iter_length(near_additional);
        int reverse_iter_length(far_additional);

        switch (iter_gslice.alignment_m) {
            case layout_attributes_t::align_forward:
            case layout_attributes_t::align_forward_fill:
                forward_iter_length += iter->geometry_m.indent_m;
                break;
            case layout_attributes_t::align_reverse:
            case layout_attributes_t::align_reverse_fill:
                reverse_iter_length += iter->geometry_m.indent_m;
                break;
            default:
                break;
        }

        switch (iter_gslice.alignment_m) {
            case layout_attributes_t::align_forward:
            case layout_attributes_t::align_forward_fill:
            case layout_attributes_t::align_reverse_fill: {
                guide_set_t& forward_child_guide_set(
                    iter->container_guide_set_m[select][layout_attributes_t::align_forward]);

                for (auto guide_first(forward_child_guide_set.begin()),
                     guide_last(forward_child_guide_set.end()),
                     base_guide(forward_guide_set.begin());
                     guide_first != guide_last; ++guide_first, ++base_guide) {
                    ADOBE_ASSERT(base_guide != forward_guide_set.end());
                    *base_guide = std::max(*base_guide, *guide_first + forward_iter_length);
                }
            } break;
            default:
                break;
        }

        switch (iter_gslice.alignment_m) {
            case layout_attributes_t::align_reverse:
            case layout_attributes_t::align_reverse_fill:
            case layout_attributes_t::align_forward_fill: {
                guide_set_t& reverse_child_guide_set(
                    iter->container_guide_set_m[select][layout_attributes_t::align_reverse]);

                for (auto guide_first(reverse_child_guide_set.begin()),
                     guide_last(reverse_child_guide_set.end()),
                     base_guide(reverse_guide_set.begin());
                     guide_first != guide_last; ++guide_first, ++base_guide) {
                    ADOBE_ASSERT(base_guide != reverse_guide_set.end());
                    *base_guide = std::max(*base_guide, *guide_first + reverse_iter_length);
                }
            } break;
            default:
                break;
        }
    }

    int length(near_additional + far_additional);

    /*
    Solve for length. For containers the effects of guides needs to be solved down then back up.
    For leaf-nodes we offset them directly.
    */

    for (::child_iterator iter(first); iter != last; ++iter) {
        const layout_attributes_t::slice_t& iter_gslice(iter->geometry_m.slice_m[select]);

        int forward_iter_length(near_additional);
        int reverse_iter_length(far_additional);

        switch (iter_gslice.alignment_m) {
            case layout_attributes_t::align_fill:
            case layout_attributes_t::align_forward:
                forward_iter_length += iter->geometry_m.indent_m;
                break;
            case layout_attributes_t::align_reverse:
            case layout_attributes_t::align_reverse_fill:
                reverse_iter_length += iter->geometry_m.indent_m;
                break;
            default:
                break;
        }

        if (iter->geometry_m.placement_m == eve_t::place_leaf && !iter_gslice.suppress_m) {
            switch (iter_gslice.alignment_m) {
                case layout_attributes_t::align_forward:
                case layout_attributes_t::align_forward_fill:
                case layout_attributes_t::align_reverse_fill: {
                    guide_set_t& forward_child_guide_set(
                        iter->container_guide_set_m[select][layout_attributes_t::align_forward]);

                    if (forward_child_guide_set.size()) {
                        forward_iter_length +=
                            forward_guide_set.front() -
                            (forward_child_guide_set.front() + forward_iter_length);
                    }
                } break;
                default:
                    break;
            }
            switch (iter_gslice.alignment_m) {
                case layout_attributes_t::align_reverse:
                case layout_attributes_t::align_reverse_fill:
                case layout_attributes_t::align_forward_fill: {
                    guide_set_t& reverse_child_guide_set(
                        iter->container_guide_set_m[select][layout_attributes_t::align_reverse]);
                    if (reverse_child_guide_set.size()) {
                        reverse_iter_length +=
                            reverse_guide_set.front() -
                            (reverse_child_guide_set.front() + reverse_iter_length);
                    }
                } break;
                default:
                    break;
            }
        }

        length = std::max(length, iter->container_length_m[select] + forward_iter_length +
                                      reverse_iter_length);
    }

    // update properties on this container.

    measured_length_m[select] = length;
    container_length_m[select] = std::max(length, container_length_m[select]);
}

/**************************************************************************************************/

auto view_proxy_t::solve_down_cross(::child_iterator first,
                                    ::child_iterator last,
                                    slice_select_t select) -> bool {
    bool result(false);
    const layout_attributes_t::slice_t& gslice(geometry_m.slice_m[select]);
    const extents_t::slice_t& eslice(geometry_m.extents_m.slice_m[select]);
    int near_additional(eslice.frame_m.first + gslice.margin_m.first);
    int far_additional(eslice.frame_m.second + gslice.margin_m.second);

    // Impose guide positions on containers.

    for (::child_iterator iter(first); iter != last; ++iter) {
        const layout_attributes_t::slice_t& iter_gslice(iter->geometry_m.slice_m[select]);

        if (iter_gslice.suppress_m) continue;

        auto forward_guide_iter(
            container_guide_set_m[select][layout_attributes_t::align_forward].begin());
        auto reverse_guide_iter(
            container_guide_set_m[select][layout_attributes_t::align_reverse].begin());

        // Leaf nodes are offset to the first guide.

        int length(near_additional);
        int rlength(far_additional);

        switch (iter_gslice.alignment_m) {
            case layout_attributes_t::align_fill:
            case layout_attributes_t::align_forward:
                length += iter->geometry_m.indent_m;
                break;
            case layout_attributes_t::align_reverse:
            case layout_attributes_t::align_reverse_fill:
                rlength += iter->geometry_m.indent_m;
                break;
            default:
                break;
        }

        switch (iter_gslice.alignment_m) {
            case layout_attributes_t::align_forward:
            case layout_attributes_t::align_forward_fill:
            case layout_attributes_t::align_reverse_fill: {
                guide_set_t& forward_child_guide_set(
                    iter->container_guide_set_m[select][layout_attributes_t::align_forward]);

                auto forward_guide_first(forward_child_guide_set.begin());
                auto forward_guide_last(forward_child_guide_set.end());

                if (iter->geometry_m.placement_m == adobe::eve_t::place_leaf) {
                    if (forward_guide_first != forward_guide_last)
                        length = *forward_guide_iter++ - *forward_guide_first++;
                }

                for (; forward_guide_first != forward_guide_last;
                     ++forward_guide_first, ++forward_guide_iter) {
                    int new_guide(*forward_guide_iter - length);
                    if (new_guide != *forward_guide_first) {
                        result = true;
                        *forward_guide_first = new_guide;
                    }
                }
            } break;
            default:
                break;
        }
        switch (iter_gslice.alignment_m) {
            case layout_attributes_t::align_reverse:
            case layout_attributes_t::align_reverse_fill:
            case layout_attributes_t::align_forward_fill: {
                guide_set_t& reverse_child_guide_set(
                    iter->container_guide_set_m[select][layout_attributes_t::align_reverse]);

                auto reverse_guide_first(reverse_child_guide_set.begin());
                auto reverse_guide_last(reverse_child_guide_set.end());

                if (iter->geometry_m.placement_m == adobe::eve_t::place_leaf) {
                    if (reverse_guide_first != reverse_guide_last)
                        rlength = *reverse_guide_iter++ - *reverse_guide_first++;
                }

                for (; reverse_guide_first != reverse_guide_last;
                     ++reverse_guide_first, ++reverse_guide_iter) {
                    int new_guide(*reverse_guide_iter - rlength);
                    if (new_guide != *reverse_guide_first) {
                        result = true;
                        *reverse_guide_first = new_guide;
                    }
                }
            } break;
            default:
                break;
        }
    }
    return result;
}

/**************************************************************************************************/

} // namespace implementation

/**************************************************************************************************/

// MARK: -

/**************************************************************************************************/

#if !defined(ADOBE_NO_DOCUMENTATION)

place_data_t::slice_t::slice_t() = default;

#endif

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/
