/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_POLY_HPP
#define ADOBE_POLY_HPP

#include <adobe/config.hpp>
#include <array>

#include <string>
#include <type_traits>
#include <typeinfo>
#include <utility>

#include <boost/mpl/bool.hpp>
#include <boost/mpl/if.hpp>
#include <boost/mpl/or.hpp>
#include <boost/utility/enable_if.hpp>

#include <adobe/implementation/swap.hpp>
#include <adobe/typeinfo.hpp>

/**************************************************************************************************/

namespace adobe {

/*!
\defgroup runtime_concepts Runtime Concepts
\ingroup utility
*/

/*!
\defgroup poly_related Poly Library
\ingroup runtime_concepts
\ingroup layout_library\

\brief Support for creating Regular, runtime-polymorphic objects with value semantics
@{
*/

#if !defined(ADOBE_NO_DOCUMENTATION)

template <typename T, typename U>
struct is_base_derived_or_same
    : boost::mpl::or_<std::is_base_of<T, U>, std::is_base_of<U, T>, std::is_same<T, U>> {};
#endif
// !defined(ADOBE_NO_DOCUMENTATION)

/**************************************************************************************************/

/*!
\ingroup poly_related
\brief Abstract interface providing signatures needed to implement "handle" objects modeling a
Value (Copyable/Movable) concept. Authors of \ref adobe::poly classes must derive their interfaces
from
this. See \ref adobe::poly_placeable_interface for an example.
*/

struct poly_copyable_interface {
    virtual auto clone(void*) const -> poly_copyable_interface* = 0;
    virtual auto move_clone(void*) -> poly_copyable_interface* = 0;
    virtual auto cast() -> void* = 0;
    [[nodiscard]] virtual auto cast() const -> const void* = 0;
    [[nodiscard]] virtual auto type_info() const -> const std::type_info& = 0;

    // Precondition of assignment: this->type_info() == x.type_info()
    virtual void assign(const poly_copyable_interface& x) = 0;

    // Precondition of exchange: this->type_info() == x.type_info()
    virtual void exchange(poly_copyable_interface& x) = 0;

    virtual ~poly_copyable_interface() = default;
};

/**************************************************************************************************/

#if !defined(ADOBE_NO_DOCUMENTATION)

/**************************************************************************************************/

namespace implementation {

/**************************************************************************************************/

template <typename ConcreteType, typename Interface>
struct poly_state_remote : Interface {
    using value_type = ConcreteType;
    using interface_type = Interface;

    [[nodiscard]] auto get() const -> const value_type& { return *value_ptr_m; }
    auto get() -> value_type& { return *value_ptr_m; }

    poly_state_remote(poly_state_remote&& x) noexcept : value_ptr_m(x.value_ptr_m) {
        x.value_ptr_m = nullptr;
    }

    explicit poly_state_remote(value_type x) : value_ptr_m(::new value_type(std::move(x))) {}

    ~poly_state_remote() override { delete value_ptr_m; }

    // Precondition : this->type_info() == x.type_info()
    void assign(const poly_copyable_interface& x) override {
        *value_ptr_m = *static_cast<const poly_state_remote&>(x).value_ptr_m;
    }

    [[nodiscard]] auto type_info() const -> const std::type_info& override {
        return typeid(value_type);
    }
    [[nodiscard]] auto cast() const -> const void* override { return value_ptr_m; }
    auto cast() -> void* override { return value_ptr_m; }

    // Precondition : this->type_info() == x.type_info()
    void exchange(poly_copyable_interface& x) override {
        return std::swap(value_ptr_m, static_cast<poly_state_remote&>(x).value_ptr_m);
    }

    // Precondition : x.type_info() == y.type_info()
    friend auto operator==(const poly_state_remote& x, const poly_state_remote& y) -> bool {
        return *x.value_ptr_m == *y.value_ptr_m;
    }

    value_type* value_ptr_m;
};

/**************************************************************************************************/

template <typename ConcreteType, typename Interface>
struct poly_state_local : Interface {
    using value_type = ConcreteType;
    using interface_type = Interface;

    [[nodiscard]] auto get() const -> const value_type& { return value_m; }
    auto get() -> value_type& { return value_m; }

    poly_state_local(poly_state_local&& x) noexcept : value_m(std::move(x.value_m)) {}

    explicit poly_state_local(value_type x) : value_m(std::move(x)) {}

    // Precondition : this->type_info() == x.type_info()
    void assign(const poly_copyable_interface& x) override {
        value_m = static_cast<const poly_state_local&>(x).value_m;
    }

    [[nodiscard]] auto type_info() const -> const std::type_info& override {
        return typeid(value_type);
    }
    [[nodiscard]] auto cast() const -> const void* override { return &value_m; }
    auto cast() -> void* override { return &value_m; }

    // Precondition : this->type_info() == x.type_info()
    void exchange(poly_copyable_interface& x) override {
        return std::swap(value_m, static_cast<poly_state_local&>(x).value_m);
    }

    // Precondition : x.type_info() == y.type_info()
    friend auto operator==(const poly_state_local& x, const poly_state_local& y) -> bool {
        return x.value_m == y.value_m;
    }

    value_type value_m;
};

/**************************************************************************************************/

using storage_t = std::array<double, 2>;

template <typename T, int N = sizeof(storage_t)>
struct is_small {
    static constexpr bool value =
        sizeof(T) <= N && (std::is_nothrow_constructible_v<typename T::value_type> ||
                           std::is_same_v<std::string, typename T::value_type>);
};

/**************************************************************************************************/

template <typename F>
struct poly_instance : F {
    using value_type = typename F::value_type;
    using interface_type = typename F::interface_type;

    poly_instance(const value_type& x) : F(x) {}
    poly_instance(poly_instance&& x) noexcept(std::is_nothrow_move_constructible_v<F>) :
        F(std::move(x)) {}

    auto clone(void* storage) const -> poly_copyable_interface* override {
        return ::new (storage) poly_instance(this->get());
    }

    auto move_clone(void* storage) -> poly_copyable_interface* override {
        return ::new (storage) poly_instance(std::move(*this));
    }
};

/**************************************************************************************************/

template <typename T>
class has_equals {
    using E = bool (T::*)(const T&) const;
    // NOLINTBEGIN(modernize-avoid-c-arrays): SFINAE distinguishes these array extents.
    using no_type = char (&)[1];
    using yes_type = char (&)[2];
    // NOLINTEND(modernize-avoid-c-arrays)
    template <E e>
    struct sfinae {
        using type = yes_type;
    };
    template <class U>
    static auto test(int) -> typename sfinae<&U::equals>::type;
    template <class U>
    static auto test(...) -> no_type;

public:
    static constexpr bool value = sizeof(test<T>(1)) == sizeof(yes_type);
};

/**************************************************************************************************/

} // namespace implementation

/**************************************************************************************************/

#endif
//  !defined(ADOBE_NO_DOCUMENTATION)

/**************************************************************************************************/

/*!
  \ingroup poly_related
  \brief Authors of \ref adobe::poly concept representatives must derive their instance class from
  this.
  See of \ref adobe::poly_placeable_instance, for example. This metafunction is used in the
  implementation
  of the small storage optimization.
*/

template <typename ConcreteType, typename Interface>
struct optimized_storage_type
    : boost::mpl::if_<
          implementation::is_small<implementation::poly_state_local<ConcreteType, Interface>>,
          implementation::poly_state_local<ConcreteType, Interface>,
          implementation::poly_state_remote<ConcreteType, Interface>> {};

/**************************************************************************************************/

/*!
\brief Authors of a Concept representative F, intended as a template
parameter to \ref adobe::poly, will inherit from \ref adobe::poly_base.  The first
template parameter for \ref adobe::poly_base provides the virtual interface
for the concept representative.  The second template parameter for
\ref adobe::poly_base must inherit from the
Concept interface representative.  The author's third duty is to
provide forwarding functions in a their Concept representative. See
the \ref placeable_concept.hpp header file for details.
*/

template <typename I, template <typename> class Instance>
struct poly_base {
    template <typename T, template <typename> class U>
    friend struct poly_base;

    using interface_type = I;

    // Construct from value type

    template <typename T>
    // Preserve by-value type deduction.
    // NOLINTNEXTLINE(performance-unnecessary-value-param)
    explicit poly_base(T x,
                       typename boost::disable_if<std::is_base_of<poly_base, T>>::type* = nullptr) {
        ::new (storage()) implementation::poly_instance<Instance<T>>(std::move(x));
    }

    // Construct from related interface (might throw on downcast)
    template <typename J, template <typename> class K>
    explicit poly_base(const poly_base<J, K>& x,
                       typename boost::enable_if<is_base_derived_or_same<I, J>>::type* = 0) {
        if (std::is_base_of_v<J, I>)
            dynamic_cast<const I&>(static_cast<const poly_copyable_interface&>(x.interface_ref()));
        x.interface_ref().clone(storage());
    }

    poly_base(const poly_base& x) { x.interface_ref().clone(storage()); }

    // A held value's move can throw.
    // NOLINTNEXTLINE(bugprone-unsafe-to-allow-exceptions)
    poly_base(poly_base&& x) noexcept(false) { x.interface_ref().move_clone(storage()); }

    // Symmetric swap can invoke a throwing held-value operation.
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters,bugprone-unsafe-to-allow-exceptions)
    friend inline void swap(poly_base& x, poly_base& y) noexcept(false) {
        interface_type& a(x.interface_ref());
        interface_type& b(y.interface_ref());

        if (a.type_info() == b.type_info()) {
            a.exchange(b);
            return;
        }

        // x->tmp
        poly_base tmp(std::move(x));
        a.~interface_type();

        // y->x
        // Reuse the moved-from object's storage.
        // NOLINTNEXTLINE(bugprone-use-after-move)
        b.move_clone(x.storage());
        b.~interface_type();

        // tmp->y
        tmp.interface_ref().move_clone(y.storage());
    }

    auto operator=(poly_base x) -> poly_base& {
        interface_ref().~interface_type();
        x.interface_ref().move_clone(storage());
        return *this;
    }
    ~poly_base() { interface_ref().~interface_type(); }

    template <typename J, template <typename> class K>
    static auto is_dynamic_convertible_from(const poly_base<J, K>& x) -> bool {
        return dynamic_cast<const I*>(
            static_cast<const poly_copyable_interface*>(&x.interface_ref()));
    }

    template <typename J>
    [[nodiscard]] auto is_dynamic_convertible_to() const -> bool {
        return dynamic_cast<const J*>(
                   static_cast<const poly_copyable_interface*>(&interface_ref())) != nullptr;
    }

    [[nodiscard]] auto type_info() const -> const std::type_info& {
        return interface_ref().type_info();
    }

    template <typename T>
    [[nodiscard]] [[nodiscard]] auto cast() const -> const T& {
        if (type_info() != typeid(T)) throw bad_cast(type_info(), typeid(T));
        return *static_cast<const T*>(interface_ref().cast());
    }

    template <typename T>
    auto cast() -> T& {
        if (type_info() != typeid(T)) throw bad_cast(type_info(), typeid(T));
        return *static_cast<T*>(interface_ref().cast());
    }

    template <typename T>
    auto cast(T& x) const -> bool {
        if (type_info() != typeid(T)) return false;
        x = cast<T>();
        return true;
    }

    template <typename T>
    auto assign(const T& x) -> poly_base& {
        if (type_info() == typeid(T))
            cast<T>() = x;
        else {
            poly_base tmp(x);
            swap(*this, tmp);
        }
        return *this;
    }

    // Assign from related (may throw if downcastisng)
    template <typename J, template <typename> class K>
    auto assign(const poly_base<J, K>& x) ->
        typename boost::enable_if<is_base_derived_or_same<I, J>>::type {
        if (std::is_base_of_v<J, I>)
            dynamic_cast<I&>(static_cast<J&>(*x.interface_ptr())); // make sure type safe
        interface_ref().~interface_type();
        x.interface_ref().clone(storage());
    }

    auto operator->() const -> const interface_type* { return &interface_ref(); }

    auto operator->() -> interface_type* { return &interface_ref(); }

    auto interface_ref() -> interface_type& { return *static_cast<interface_type*>(storage()); }

    [[nodiscard]] auto interface_ref() const -> const interface_type& {
        return *static_cast<const interface_type*>(storage());
    }

    auto storage() -> void* { return &data_m; }
    [[nodiscard]] auto storage() const -> const void* { return &data_m; }

    implementation::storage_t data_m;
};

template <class J, template <typename> class K>
inline auto operator==(const poly_base<J, K>& x, const poly_base<J, K>& y) ->
    typename boost::enable_if<implementation::has_equals<J>, bool>::type {
    return x.interface_ref().equals(y.interface_ref());
}

/**************************************************************************************************/

/*!

\ingroup poly_related

\brief \ref adobe::poly\<foo\> will be a runtime polymorphic value type wrapper
modelling a concept represented by foo

\sa poly_base
*/

template <class F>
class poly : public F {
public:
    /*!

    T must be a regular type modeling the concept represented by F

    */
    template <typename T>
    explicit poly(const T& x) : F(x) {}

    poly(poly&& x) noexcept(std::is_nothrow_move_constructible_v<F>) : F(std::move(x)) {}
    poly(const poly&) = default;

    auto operator=(poly x) -> poly& {
        static_cast<F&>(*this) = std::move(static_cast<F&>(x));
        return *this;
    }

    poly() : F() {}
};

/**************************************************************************************************/

/*!
\ingroup poly_related

Polymorphic cast from \ref poly \<U\> & to T&, where T is another \ref
poly instance. Throws \ref adobe::bad_cast if x does not dynamically model
T's Concept requirement. For example,

\code
  poly<base_concept> x(....);
  //...
  poly<refined_concept> & y = poly_cast<poly<refined_concept&>>(x);
\endcode

*/
template <typename T, typename U>
auto poly_cast(poly<U>& x) -> T {
    using target_type = std::remove_reference_t<T>;
    using target_interface_type = typename target_type::interface_type;
    if (!x.template is_dynamic_convertible_to<target_interface_type>())
        throw adobe::bad_cast(typeid(poly<U>), typeid(T));
    return reinterpret_cast<T>(x);
}

/**************************************************************************************************/

/*!

\ingroup poly_related

\sa poly_cast(poly <U>& x);
*/

template <typename T, typename U>
auto poly_cast(const poly<U>& x) -> T {
    using target_type = std::remove_reference_t<T>;
    using target_interface_type = typename target_type::interface_type;
    if (!x.template is_dynamic_convertible_to<target_interface_type>())
        throw adobe::bad_cast(typeid(poly<U>), typeid(T));
    return reinterpret_cast<T>(x);
}

/**************************************************************************************************/

/*!
\ingroup poly_related

Polymorphic cast from \ref poly \<U\> * to T *, where T is another \ref
poly instance. Returns NULL if x does not dynamically model T's
Concept requirement. For example,

\code
  poly<base_concept> *x;
  //...
  poly<refined_concept> * y = poly_cast<poly<refined_concept *>>(x);
\endcode

*/

template <typename T, typename U>
auto poly_cast(poly<U>* x) -> T {
    using target_type = std::remove_pointer_t<T>;
    using target_interface_type = typename target_type::interface_type;
    return x->template is_dynamic_convertible_to<target_interface_type>() ? reinterpret_cast<T>(x) :
                                                                            NULL;
}

/**************************************************************************************************/

/*!

\ingroup poly_related

\sa poly_cast(poly <U>* x);
*/

template <typename T, typename U>
auto poly_cast(const poly<U>* x) -> T {
    using target_type = std::remove_pointer_t<T>;
    using target_interface_type = typename target_type::interface_type;
    return x->template is_dynamic_convertible_to<target_interface_type>() ? reinterpret_cast<T>(x) :
                                                                            NULL;
}

/**************************************************************************************************/

/*!

\ingroup poly_related

\brief inequality comparison
*/

template <class T>
inline auto operator!=(const poly<T>& x, const poly<T>& y) -> bool {
    return !(x == y);
}

//! @}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
