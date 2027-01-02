/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_FUNCTIONAL_OPERATOR_HPP
#define ADOBE_FUNCTIONAL_OPERATOR_HPP

#include <adobe/config.hpp>

#include <functional>
#include <typeinfo>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

/*! \addtogroup misc_functional
@{
*/
struct equal_to {
    using result_type = bool;

    template <typename T> // T models Regular
    auto operator()(const T& x, const T& y) const -> bool {
        return std::equal_to<T>()(x, y);
    }
};

struct not_equal_to {
    using result_type = bool;

    template <typename T> // T models Regular
    auto operator()(const T& x, const T& y) const -> bool {
        return std::not_equal_to<T>()(x, y);
    }
};

struct greater {
    using result_type = bool;

    template <typename T> // T models Regular
    auto operator()(const T& x, const T& y) const -> bool {
        return std::greater<T>()(x, y);
    }
};

struct less {
    using result_type = bool;

    template <typename T> // T models Regular
    auto operator()(const T& x, const T& y) const -> bool {
        return typename std::less<T>()(x, y);
    }

    template <typename T, typename U> // T models Regular
    auto operator()(const T& x, const U& y) const -> bool {
        return x < y;
    }

    auto operator()(const std::type_info& x, const std::type_info& y) const -> bool {
        return x.before(y) != 0;
    }
};

struct greater_equal {
    using result_type = bool;

    template <typename T> // T models Regular
    auto operator()(const T& x, const T& y) const -> bool {
        return std::greater_equal<T>()(x, y);
    }
};

struct less_equal {
    using result_type = bool;

    template <typename T> // T models Regular
    auto operator()(const T& x, const T& y) const -> bool {
        return std::less_equal<T>()(x, y);
    }
};

struct logical_and {
    using result_type = bool;

    template <typename T> // T models Regular
    auto operator()(const T& x, const T& y) const -> bool {
        return std::logical_and<T>()(x, y);
    }
};

struct logical_or {
    using result_type = bool;

    template <typename T> // T models Regular
    auto operator()(const T& x, const T& y) const -> bool {
        return std::logical_or<T>()(x, y);
    }
};

struct logical_not {
    using result_type = bool;

    template <typename T> // T models Regular
    auto operator()(const T& x) const -> bool {
        return std::logical_not<T>()(x);
    }
};

/// A function object that compares the truth values of two arguments.
///
/// Example: `logical_xor<int>{}(1, 2)` returns false.
template <typename C1, typename C2 = C1>
struct logical_xor {
    /// Returns true if exactly one argument converts to true.
    constexpr auto operator()(const C1& x, const C2& y) const -> bool {
        return static_cast<bool>(x) != static_cast<bool>(y);
    }
};

// `assign` is a function object type for the assignment operator.
// `assign{}(x, r)` is equivalent to `(void)(r = x)`
struct assign {
    using result_type = void;

    template <class T, class U>
    void operator()(T&& x, U& r) {
        r = std::forward<T>(x);
    }
};

/**************************************************************************************************/

template <typename T> // T models Regular
struct pointer_to {
    using result_type = T*;

    auto operator()(T& x) const -> T* { return &x; }
};

/**************************************************************************************************/

template <typename T = void>
struct identity {
    using result_type = T&;

    // Identity preserves references.
    // NOLINTNEXTLINE(bugprone-return-const-ref-from-parameter)
    auto operator()(T& x) const -> T& { return x; }
};

template <>
struct identity<void> {
    template <class T>
    auto operator()(T&& x) const noexcept {
        return std::forward<T>(x);
    }
};

/**************************************************************************************************/

/*!

\brief A function object for type \c T that invokes \c delete on a \c T*.

*/

struct delete_ptr {
    using result_type = void;

    template <typename T>
    void operator()(const T* x) const {
        delete x;
    }
};

/*!

\brief A function object for type \c T that invokes \c delete[] on an array of \c T.

*/

struct delete_array {
    using result_type = void;

    template <typename T>
    void operator()(const T* x) const {
        delete[] x;
    }
};

/**************************************************************************************************/

template <class T>
struct constructor {
    using result_type = T;

    auto operator()() const -> T { return T(); }

    template <class A1>
    auto operator()(const A1& a1) const -> T {
        return T(a1);
    }

    template <class A1, class A2>
    auto operator()(const A1& a1, const A2& a2) const -> T {
        return T(a1, a2);
    }

    template <class A1, class A2, class A3>
    auto operator()(const A1& a1, const A2& a2, const A3& a3) const -> T {
        return T(a1, a2, a3);
    }

    template <class A1, class A2, class A3, class A4>
    auto operator()(const A1& a1, const A2& a2, const A3& a3, const A4& a4) const -> T {
        return T(a1, a2, a3, a4);
    }

    template <class A1, class A2, class A3, class A4, class A5>
    auto operator()(const A1& a1, const A2& a2, const A3& a3, const A4& a4, const A5& a5) const
        -> T {
        return T(a1, a2, a3, a4, a5);
    }
};

/**************************************************************************************************/

template <typename T> // T models Regular
struct indirect {
    using result_type = T&;

    template <typename P> // models TrivialIterator where value_type(P) == T
    auto operator()(P x) const -> T& {
        return *x;
    }
};

/**************************************************************************************************/

template <class T>
struct bitwise_or {
    auto operator()(const T& x, const T& y) const -> T { return x | y; }
};

/**************************************************************************************************/

template <class T>
struct bitwise_and {
    auto operator()(const T& x, const T& y) const -> T { return x & y; }
};

/**************************************************************************************************/

template <class T>
struct bitwise_xor {
    auto operator()(const T& x, const T& y) const -> T { return x ^ y; }
};

/**************************************************************************************************/

/// \brief plus function object whose arguments may be of different type.
template <typename T1, typename T2>
struct plus_asymmetric {
    auto operator()(T1 f1, T2 f2) const -> T1 { return f1 + f2; }
};

/**************************************************************************************************/

/// \brief operator++ wrapped in a function object
template <typename T>
struct inc {
    auto operator()(T x) const -> T { return ++x; }
};

/**************************************************************************************************/

/// \brief operator-- wrapped in a function object
template <typename T>
struct dec {
    auto operator()(T x) const -> T { return --x; }
};

/**************************************************************************************************/

/// \brief typeid(x) wrapped in a function object
struct typeid_ {
    using result_type = std::type_info;

    template <typename T>
    auto operator()(T) const -> const result_type& {
        return typeid(T);
    }
};

//!@}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
