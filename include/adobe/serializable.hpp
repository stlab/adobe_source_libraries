/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_SERIALIZABLE_HPP
#define ADOBE_SERIALIZABLE_HPP

#include <adobe/config.hpp>

#include <memory>
#include <ostream>
#include <type_traits>

#include <adobe/string/to_string.hpp>
#include <adobe/typeinfo.hpp>

/**************************************************************************************************/

namespace adobe {

template <class T>
inline void ostream_insertion(std::ostream& s, const T& x) {
    if constexpr (requires { s << x; }) {
        s << x;
    }
}

template <>
inline void ostream_insertion<bool>(std::ostream& s, const bool& x) {
    s << std::boolalpha << x << std::noboolalpha;
}

template <>
inline void ostream_insertion<double>(std::ostream& s, const double& x) {
    s << adobe::to_string(x);
}

/**************************************************************************************************/
// serialize<T> is an opportunity to hook user-defined wrapper types (e.g.,
// std::reference_wrapper)

template <typename T>
struct serialize {
    void operator()(std::ostream& s, const T& x) const { ostream_insertion(s, x); }
};

template <typename T>
struct serialize<std::reference_wrapper<T>> {
    void operator()(std::ostream& s, const std::reference_wrapper<T>& x) const {
        ostream_insertion(s, x.get());
    }
};

/**************************************************************************************************/

class serializable_t {
public:
    template <typename T>
    explicit serializable_t(T x) : instance_m(std::make_unique<instance<T>>(std::move(x))) {}

    serializable_t(const serializable_t& x) : instance_m(x.object()._copy()) {}

    serializable_t(serializable_t&& x) noexcept : instance_m(x.instance_m.release()) {}

    void operator()(std::ostream& s) const { object()._out(s); }

    [[nodiscard]] auto type_info() const -> const std::type_info& { return object().type_info(); }

    template <typename T>
    [[nodiscard]] [[nodiscard]] [[nodiscard]] [[nodiscard]] [[nodiscard]] [[nodiscard]]
    [[nodiscard]] auto
        cast() const -> const T& {
        const std::type_info& type(type_info());

        if (type != typeid(T)) throw bad_cast(type, typeid(T));

        return static_cast<const instance<T>&>(object()).object_m;
    }

    template <typename T>
    auto cast() -> T& {
        return const_cast<T&>(const_cast<const serializable_t&>(*this).cast<T>());
    }

private:
    struct instance_t {
        virtual ~instance_t() = default;

        [[nodiscard]] virtual auto _copy() const -> std::unique_ptr<instance_t> = 0;

        virtual void _out(std::ostream& s) const = 0;
        [[nodiscard]] virtual auto type_info() const -> const std::type_info& = 0;
    };

    template <typename T>
    struct instance final : instance_t {
        explicit instance(T x) : object_m(std::move(x)) {}

        [[nodiscard]] auto _copy() const -> std::unique_ptr<instance_t> override {
            return std::make_unique<instance>(object_m);
        }

        void _out(std::ostream& s) const override { ostream_insertion(s, object_m); }

        [[nodiscard]] auto type_info() const -> const std::type_info& override { return typeid(T); }

        T object_m;
    };

    auto object() -> instance_t& { return *instance_m; }
    [[nodiscard]] auto object() const -> const instance_t& { return *instance_m; }

    std::unique_ptr<instance_t> instance_m;
};

/**************************************************************************************************/

inline auto operator<<(std::ostream& s, const serializable_t& x) -> std::ostream& {
    x(s);

    return s;
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
