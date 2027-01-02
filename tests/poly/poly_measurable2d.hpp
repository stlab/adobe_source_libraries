/*
    Copyright 2007 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#ifndef ANY_MEASURABLE_2D_HPP
#define ANY_MEASURABLE_2D_HPP

#include <adobe/config.hpp>

#include <boost/concept_check.hpp>

#include <adobe/poly.hpp>

#include "measurable_2dconcept.hpp"
#include "poly_measurable.hpp"

namespace adobe_test {

/////////////////////

// This is the "abstract" measurable_2d interface, modeling the Measurable_2dConcept

struct poly_measurable_2d_interface : poly_measurable_interface {
    [[nodiscard]] virtual auto height() const -> double = 0;
};

/**************************************************************************************************/
// This class template implements the abstract measurable_2d interface in terms of a type T that
// Models the Measurable_2dConcept

template <typename T>
struct poly_measurable_2d_instance
    : adobe::optimized_storage_type<T, poly_measurable_2d_interface>::type {
    using base_t = typename adobe::optimized_storage_type<T, poly_measurable_2d_interface>::type;

    BOOST_CLASS_REQUIRE(T, adobe_test, Measurable_2DConcept);

    poly_measurable_2d_instance(const T& x) : base_t(x) {}

    poly_measurable_2d_instance(poly_measurable_2d_instance&& x) noexcept : base_t(std::move(x)) {}

    [[nodiscard]] auto size() const -> double override {
        return Measurable_2DConcept<T>::size(this->get());
    }

    [[nodiscard]] auto height() const -> double override {
        return Measurable_2DConcept<T>::height(this->get());
    }
};

/**************************************************************************************************/
// Another boilerplate class, measurable_2d serves as a template parameter to the poly<> machinery
// tying together the interface and implementation above.

struct measurable_2d : adobe::poly_base<poly_measurable_2d_interface, poly_measurable_2d_instance> {
    using base_t = adobe::poly_base<poly_measurable_2d_interface, poly_measurable_2d_instance>;

    // No delegating constructors (yet), so we call base constructor manually
    template <typename T>
    explicit measurable_2d(const T& s) : base_t(s) {}

    measurable_2d(const measurable_2d& x) = default;
    measurable_2d(measurable_2d&& x) noexcept : base_t(std::move(x)) {}

    auto operator=(const measurable_2d&) -> measurable_2d& = default;
    auto operator=(measurable_2d&& x) noexcept -> measurable_2d& {
        base_t::operator=(std::move(x));
        return *this;
    }

    // No forwarding in C++, so we do it manually
    [[nodiscard]] auto size() const -> double { return interface_ref().size(); }

    // No forwarding in C++, so we do it manually
    [[nodiscard]] auto height() const -> double { return interface_ref().height(); }
};

using poly_measurable2d = adobe::poly<measurable_2d>;

} // namespace adobe_test

#endif
