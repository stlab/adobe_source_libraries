/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifdef ADOBE_STD_SERIALIZATION

/**************************************************************************************************/

#ifndef ADOBE_IOMANIP_HPP
#define ADOBE_IOMANIP_HPP

/**************************************************************************************************/

#include <adobe/config.hpp>

#include <adobe/iomanip_fwd.hpp>

#include <cassert>
#include <functional>
#include <iosfwd>
#include <list>
#include <sstream>
#include <stdexcept>
#include <string>

#include <boost/next_prior.hpp>

#include <adobe/manip.hpp>
#include <adobe/name.hpp>
#include <adobe/serializable.hpp>
#include <utility>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

namespace implementation {

/**************************************************************************************************/

} // namespace implementation

/**************************************************************************************************/

static constexpr static_name_t bag_name_g = "bag"_name;
static constexpr static_name_t seq_name_g = "seq"_name;
static constexpr static_name_t alt_name_g = "alt"_name;
static constexpr static_name_t atom_name_g = "atom"_name;

/**************************************************************************************************/

/*!
\defgroup manipulator I/O Manipulators
\ingroup parsing
*/

//!\ingroup manipulator
class format_element_t {
public:
    explicit format_element_t(name_t tag = name_t(), std::string ident = std::string()) :
        ident_m(std::move(ident)), num_out_m(0), tag_m(tag), value_m(nullptr) {}

    format_element_t(name_t tag, const serializable_t& value) :
        num_out_m(0), tag_m(tag), value_m(&value) {}

    [[nodiscard]] auto tag() const -> name_t { return tag_m; }

    [[nodiscard]] auto value() const -> const serializable_t& {
        if (!value_m) throw std::runtime_error("invalid value");

        return *value_m;
    }

    std::string ident_m;
    std::size_t num_out_m;

private:
    name_t tag_m;
    const serializable_t* value_m;
};

/**************************************************************************************************/

//!\ingroup manipulator
class format_base {
public:
    using stream_type = std::ostream;
    using stack_value_type = format_element_t;
    using stack_type = std::list<stack_value_type>;

    virtual ~format_base() = default;

    virtual void begin_format(stream_type& os) { push_stack(os); }
    virtual void end_format(stream_type& os) { pop_stack(os); }

    virtual void begin_bag(stream_type& os, const std::string&) { push_stack(os); }
    virtual void end_bag(stream_type& os) { pop_stack(os); }

    virtual void begin_sequence(stream_type& os) { push_stack(os); }
    virtual void end_sequence(stream_type& os) { pop_stack(os); }

    virtual void begin_alternate(stream_type& os) { push_stack(os); }
    virtual void end_alternate(stream_type& os) { pop_stack(os); }

    virtual void begin_atom(stream_type& os, const serializable_t&) { push_stack(os); }
    virtual void end_atom(stream_type& os) { pop_stack(os); }

    format_base() = default;

    virtual auto depth() -> std::size_t { return depth_m; }

    virtual auto stack_depth() -> std::size_t { return stack_m.size(); }

protected:
    void push_stack(stream_type& os, const stack_value_type& element = format_element_t()) {
        stack_m.push_front(element);
        stack_event(os, true);
    }

    void pop_stack(stream_type& os) {
        assert(stack_m.empty() == false);
        stack_event(os, false);
        stack_m.pop_front();
    }

    [[nodiscard]] auto stack_top() const -> const stack_value_type& { return stack_n(0); }

    auto stack_top() -> stack_value_type& { return stack_n(0); }

    [[nodiscard]] auto stack_n(std::size_t n) const -> const stack_value_type& {
        if (n >= stack_m.size()) {
            std::stringstream buf;
            buf << "stack_n: n(" << static_cast<unsigned int>(n) << ") > size("
                << static_cast<unsigned int>(stack_m.size()) << ").";
            throw std::range_error(buf.str());
        }

        return *boost::next(stack_m.begin(), n);
    }

    auto stack_n(std::size_t n) -> stack_value_type& {
        if (n >= stack_m.size()) {
            std::stringstream buf;
            buf << "stack_n: n(" << static_cast<unsigned int>(n) << ") > size("
                << static_cast<unsigned int>(stack_m.size()) << ").";
            throw std::range_error(buf.str());
        }

        return *boost::next(stack_m.begin(), n);
    }

    void up() { ++depth_m; }

    void down() { --depth_m; }

private:
    virtual void stack_event(stream_type& os, bool is_push) = 0;

    std::size_t depth_m{0}; // note: Visual "depth", NOT the depth of the stack
    stack_type stack_m;
};

/**************************************************************************************************/

auto begin_format(format_base::stream_type& os) -> format_base::stream_type&;
auto end_format(format_base::stream_type& os) -> format_base::stream_type&;

auto end_bag(format_base::stream_type& os) -> format_base::stream_type&;

auto begin_sequence(format_base::stream_type& os) -> format_base::stream_type&;
auto end_sequence(format_base::stream_type& os) -> format_base::stream_type&;

auto begin_alternate(format_base::stream_type& os) -> format_base::stream_type&;
auto end_alternate(format_base::stream_type& os) -> format_base::stream_type&;

auto end_atom(format_base::stream_type& os) -> format_base::stream_type&;

/**************************************************************************************************/

//!\ingroup manipulator
class indents : public basic_omanipulator<std::size_t, char, std::char_traits<char>> {
    using inherited_t = basic_omanipulator<std::size_t, char, std::char_traits<char>>;

public:
    using stream_type = inherited_t::stream_type;
    using argument_type = inherited_t::argument_type;

    indents(argument_type num) : inherited_t(indents::fct, num) {}

    auto operator()(argument_type i) -> inherited_t& {
        arg_m = i;
        return *this;
    }

private:
    static auto fct(stream_type& os, const argument_type& i) -> stream_type& {
        for (argument_type count(0); count < i; ++count)
            os.put('\t');

        return os;
    }
};

/**************************************************************************************************/

//!\ingroup manipulator
class begin_bag : public basic_omanipulator<std::string, char, std::char_traits<char>> {
    using inherited_t = basic_omanipulator<std::string, char, std::char_traits<char>>;

public:
    using stream_type = inherited_t::stream_type;
    using argument_type = inherited_t::argument_type;

    begin_bag(const argument_type& index) : inherited_t(begin_bag::fct, index) {}

    auto operator()(const argument_type& /*i*/) -> inherited_t& { return *this; }

private:
    static auto fct(stream_type& os, const argument_type& i) -> stream_type& {
        format_base* format(get_formatter(os));

        if (format) format->begin_bag(os, i);

        return os;
    }
};

/**************************************************************************************************/

//!\ingroup manipulator
template <typename T>
class begin_atom : public basic_omanipulator<const serializable_t, char, std::char_traits<char>> {
    using inherited_t = basic_omanipulator<const serializable_t, char, std::char_traits<char>>;

public:
    using stream_type = inherited_t::stream_type;
    using argument_type = inherited_t::argument_type;

    explicit begin_atom(const T& x) : inherited_t(begin_atom::fct, serializable_t(x)) {}

    auto operator()(argument_type& /*i*/) -> inherited_t& { return *this; }

private:
    static auto fct(stream_type& os, const argument_type& atom) -> stream_type& {
        format_base* format(get_formatter(os));

        if (format)
            format->begin_atom(os, atom);
        else
            os << atom;

        return os;
    }
};

/**************************************************************************************************/

//!\ingroup manipulator
template <typename T, class charT, class traits>
auto operator<<(std::basic_ostream<charT, traits>& os, const begin_atom<T>& manip)
    -> std::basic_ostream<charT, traits>& {
    if (os.good()) manip.do_manip(os);

    return os;
}

/**************************************************************************************************/

//!\ingroup manipulator
template <typename NewFormat>
void callback(std::ios_base::event ev, std::ios_base& strm, int idx) {
    if (ev == std::ios_base::erase_event) {
        auto* old = static_cast<NewFormat*>(strm.pword(idx));
        strm.pword(idx) = nullptr;
        try {
            delete old;
        } catch (...) { // NOLINT(bugprone-empty-catch): Stream callbacks must not throw.
        }
    } else if (ev == std::ios_base::copyfmt_event) {
        auto* old(static_cast<NewFormat*>(strm.pword(idx)));
        strm.pword(idx) = nullptr;

        if (old != nullptr) {
            try {
                strm.pword(idx) = new NewFormat(*old);
            } catch (...) { // NOLINT(bugprone-empty-catch): Leave failed clones unowned.
            }
        }
    }
}

/**************************************************************************************************/

//!\ingroup manipulator
template <typename OldFormat, typename NewFormat>
void replace_pword(std::ios_base& iob, int idx) {
    iob.register_callback(callback<NewFormat>, idx);

    auto* new_format = new NewFormat();
    auto* old_format = static_cast<OldFormat*>(iob.pword(idx));
    iob.pword(idx) = new_format;
    delete old_format;
}

/**************************************************************************************************/

//!\ingroup manipulator
template <typename OldFormat, typename NewFormat, typename T>
void replace_pword(std::ios_base& iob, int idx, const T& x) {
    iob.register_callback(callback<NewFormat>, idx);

    auto* new_format(new NewFormat(x));
    auto* old_format(static_cast<OldFormat*>(iob.pword(idx)));
    iob.pword(idx) = new_format;
    delete old_format;
}

/**************************************************************************************************/

//!\ingroup manipulator
template <class T>
auto fmt(std::ostream& os, const T& t) -> std::ostream& {
    os << begin_atom<T>(t) << end_atom;

    return os;
}

/**************************************************************************************************/

//!\ingroup manipulator
template <class T>
class basic_format : public basic_omanipulator<T, char, std::char_traits<char>> {
    using inherited_t = basic_omanipulator<T, char, std::char_traits<char>>;

public:
    using stream_type = typename inherited_t::stream_type;
    using argument_type = typename inherited_t::argument_type;

    basic_format(const argument_type& t) : inherited_t(fmt<T>, t) {}

    auto operator()(const argument_type& /*i*/) -> inherited_t& { return *this; }
};

/**************************************************************************************************/

//!\ingroup manipulator
template <class T>
inline auto format(const T& t) -> basic_format<T> {
    return basic_format<T>(t);
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/

#endif

/**************************************************************************************************/
