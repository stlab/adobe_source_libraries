/*
    Copyright 2006-2007 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)

    Author(s): Mat Marcus
*/

/**************************************************************************************************/
#ifndef ADOBE_POLY_PLACEABLE_HPP
#define ADOBE_POLY_PLACEABLE_HPP

#include <boost/ref.hpp>

#include <adobe/config.hpp>
#include <adobe/layout_attributes.hpp>
#include <adobe/placeable_concept.hpp>
#include <adobe/poly.hpp>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/
/*!
\defgroup poly_placeable poly_placeable
\ingroup layout_library
 */
/*!

\brief Pure virtual interface for the poly<placeable> modeling
\ref adobe::PlaceableConcept
\ingroup poly_placeable
*/

struct poly_placeable_interface : poly_copyable_interface {
    virtual void measure(extents_t& result) = 0;
    virtual void place(const place_data_t& place_data) = 0;
};

/**************************************************************************************************/

/*!

\brief Implementation of virtual interface for the poly<placeable> modeling
\ref adobe::PlaceableConcept
\ingroup poly_placeable
*/

template <typename T>
struct poly_placeable_instance : optimized_storage_type<T, poly_placeable_interface>::type {
    using base_t = typename optimized_storage_type<T, poly_placeable_interface>::type;

    BOOST_CLASS_REQUIRE(T, adobe, PlaceableConcept);

    poly_placeable_instance(const T& x) : base_t(x) {}
    poly_placeable_instance(poly_placeable_instance&& x) noexcept(
        std::is_nothrow_move_constructible_v<base_t>) : base_t(std::move(x)) {}

    void measure(extents_t& result) override { PlaceableConcept<T>::measure(this->get(), result); }

    void place(const place_data_t& place_data) override {
        PlaceableConcept<T>::place(this->get(), place_data);
    }
};

/**************************************************************************************************/

/*!

\brief Representative of \ref adobe::PlaceableConcept so that placeable
models \ref adobe::PlaceableConcept when T does.
\ingroup poly_placeable
*/

struct placeable : public poly_base<poly_placeable_interface, poly_placeable_instance> {
    using base_t = poly_base<poly_placeable_interface, poly_placeable_instance>;

    template <typename T>
    explicit placeable(const T& x) : base_t(x) {}

    // The erased value can have a throwing move.
    // NOLINTNEXTLINE(bugprone-unsafe-to-allow-exceptions,performance-noexcept-move-constructor)
    placeable(placeable&& x) noexcept(false) : base_t(std::move(x)) {}

    void measure(extents_t& result) { interface_ref().measure(result); }

    void place(const place_data_t& place_data) { interface_ref().place(place_data); }
};

/**************************************************************************************************/

/*!

\ingroup poly_placeable

\brief convenience typedef. \sa adobe::PlaceableConcept .


*/
using poly_placeable_t = poly<placeable>;

/**************************************************************************************************/

/*!

\brief Pure virtual interface for poly<placeable_twopass> modeling
\ref adobe::PlaceableTwoPassConcept
\ingroup poly_placeable
*/
struct poly_placeable_twopass_interface : public poly_placeable_interface {
    virtual void measure_vertical(extents_t& in_out_attrs,
                                  const place_data_t& placed_horizontal) = 0;
};

/**************************************************************************************************/

/*!
\brief Implementation of virtual interface for the poly<placeable_twopass> modeling
\ref adobe::PlaceableTwoPassConcept
\ingroup poly_placeable
*/
template <typename T>
struct poly_placeable_twopass_instance
    : optimized_storage_type<T, poly_placeable_twopass_interface>::type {
    using base_t = typename optimized_storage_type<T, poly_placeable_twopass_interface>::type;

    BOOST_CLASS_REQUIRE(T, adobe, PlaceableTwoPassConcept);

    poly_placeable_twopass_instance(const T& x) : base_t(x) {}
    poly_placeable_twopass_instance(poly_placeable_twopass_instance&& x) noexcept(
        std::is_nothrow_move_constructible_v<base_t>) : base_t(std::move(x)) {}

    void measure(extents_t& result) { PlaceableTwoPassConcept<T>::measure(this->get(), result); }

    void measure_vertical(extents_t& calculated_horizontal, const place_data_t& placed_horizontal) {
        PlaceableTwoPassConcept<T>::measure_vertical(this->get(), calculated_horizontal,
                                                     placed_horizontal);
    }

    void place(const place_data_t& place_data) {
        PlaceableTwoPassConcept<T>::place(this->get(), place_data);
    }
};

/**************************************************************************************************/

/*!
\ingroup poly_placeable
*/
struct placeable_twopass
    : public poly_base<poly_placeable_twopass_interface, poly_placeable_twopass_instance> {
    using base_t = poly_base<poly_placeable_twopass_interface, poly_placeable_twopass_instance>;

    template <typename T>
    explicit placeable_twopass(const T& x) : base_t(x) {}

    // The erased value can have a throwing move.
    // NOLINTNEXTLINE(bugprone-unsafe-to-allow-exceptions,performance-noexcept-move-constructor)
    placeable_twopass(placeable_twopass&& x) noexcept(false) : base_t(std::move(x)) {}

    void measure(extents_t& result) { interface_ref().measure(result); }

    void measure_vertical(extents_t& calculated_horizontal, const place_data_t& placed_horizontal) {
        interface_ref().measure_vertical(calculated_horizontal, placed_horizontal);
    }

    void place(const place_data_t& place_data) { interface_ref().place(place_data); }
};

/**************************************************************************************************/

/*!

\ingroup poly_placeable

\brief convenience typedef. \sa adobe::PlaceableTwoPassConcept .


*/

using poly_placeable_twopass_t = poly<placeable_twopass>;

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif
