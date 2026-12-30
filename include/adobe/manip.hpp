/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifdef ADOBE_STD_SERIALIZATION

/**************************************************************************************************/

#ifndef ADOBE_MANIP_HPP
#define ADOBE_MANIP_HPP

/**************************************************************************************************/

#include <adobe/config.hpp>
#include <type_traits>

#include <iostream>
#include <utility>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

/*!
\addtogroup manipulator
@{
*/

class manipulator_base {
public:
    manipulator_base() = default;

protected:
    template <typename StreamType>
    auto handle_error(StreamType& strm) const -> std::ios_base::iostate {
        std::ios_base::iostate err(error_m);

        try {
            throw;
        }

        catch (std::bad_alloc&) {
            set_bad();

            std::ios_base::iostate exception_mask(strm.exceptions());

            // std::ios_base::iostate is a standard BitmaskType.
            // NOLINTBEGIN(bugprone-signed-bitwise)
            if (exception_mask & std::ios_base::failbit &&
                !(exception_mask & std::ios_base::badbit))
                strm.setstate(err);
            else if (exception_mask & std::ios_base::badbit) {
                try {
                    strm.setstate(err);
                } catch (std::ios_base::failure&) { // NOLINT(bugprone-empty-catch)
                    // Preserve the original exception after recording stream state.
                }
                throw;
            }
        } catch (...) {
            set_fail();

            std::ios_base::iostate exception_mask(strm.exceptions());

            if ((exception_mask & std::ios_base::badbit) && (err & std::ios_base::badbit))
                strm.setstate(err);
            else if (exception_mask & std::ios_base::failbit) {
                try {
                    strm.setstate(err);
                } catch (std::ios_base::failure&) { // NOLINT(bugprone-empty-catch)
                    // Preserve the original exception after recording stream state.
                }
                throw;
            }
        }

        return err;
    }

    void set_fail() const { error_m |= std::ios_base::failbit; }
    void set_bad() const { error_m |= std::ios_base::badbit; }
    // NOLINTEND(bugprone-signed-bitwise)

    mutable std::ios_base::iostate error_m{std::ios_base::goodbit};
};

/**************************************************************************************************/

template <typename ArgumentType, class charT, class traits>
class basic_omanipulator : public manipulator_base {
public:
    using argument_type = ArgumentType;
    using stream_type = std::basic_ostream<charT, traits>;
    using manip_func = stream_type& (*)(stream_type&, const ArgumentType&);

    basic_omanipulator(manip_func pf, std::remove_cv_t<argument_type> arg) :
        pf_m(pf), arg_m(std::move(arg)) {}

    void do_manip(stream_type& strm) const {
        if (error_m != std::ios_base::goodbit)
            strm.setstate(error_m);
        else {
            std::ios_base::iostate err(error_m);
            try {
                (*pf_m)(strm, arg_m);
            } catch (...) {
                err = handle_error(strm);
            }

            if (err) strm.setstate(err);
        }
    }

private:
    manip_func pf_m;

protected:
    argument_type arg_m;
};

/**************************************************************************************************/

template <typename ArgumentType1, typename ArgumentType2, class charT, class traits>
class basic_omanipulator2 : public manipulator_base {
public:
    using argument_type_1 = ArgumentType1;
    using argument_type_2 = ArgumentType2;
    using stream_type = std::basic_ostream<charT, traits>;
    using manip_func = stream_type& (*)(stream_type&, const ArgumentType1&, const ArgumentType2&);

    basic_omanipulator2(manip_func pf, const ArgumentType1& arg1, const ArgumentType2& arg2) :
        pf_m(pf), arg1_m(arg1), arg2_m(arg2) {}

    void do_manip(stream_type& strm) const {
        if (error_m != std::ios_base::goodbit)
            strm.setstate(error_m);
        else {
            std::ios_base::iostate err(error_m);
            try {
                (*pf_m)(strm, arg1_m, arg2_m);
            } catch (...) {
                err = handle_error(strm);
            }

            if (err) strm.setstate(err);
        }
    }

private:
    manip_func pf_m;

protected:
    argument_type_1 arg1_m;
    argument_type_2 arg2_m;
};

/**************************************************************************************************/

template <class ArgumentType, class charT, class traits>
auto operator<<(std::basic_ostream<charT, traits>& os,
                const adobe::basic_omanipulator<ArgumentType, charT, traits>& manip)
    -> std::basic_ostream<charT, traits>& {
    if (os.good()) manip.do_manip(os);

    return os;
}

/**************************************************************************************************/

template <class ArgumentType1, class ArgumentType2, class charT, class traits>
auto operator<<(
    std::basic_ostream<charT, traits>& os,
    const adobe::basic_omanipulator2<ArgumentType1, ArgumentType2, charT, traits>& manip)
    -> std::basic_ostream<charT, traits>& {
    if (os.good()) manip.do_manip(os);

    return os;
}

/**************************************************************************************************/

template <class charT, class traits>
class basic_bounded_width : public basic_omanipulator<unsigned int, charT, traits> {
    using inherited_t = basic_omanipulator<unsigned int, charT, traits>;

public:
    using stream_type = typename inherited_t::stream_type;
    using argument_type = typename inherited_t::argument_type;

    // Standard minimum/maximum ordering.
    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
    basic_bounded_width(argument_type min, argument_type max) :
        basic_omanipulator<argument_type, charT, traits>(basic_bounded_width::fct, min), min_m(min),
        max_m(max) {}

    auto operator()(argument_type i) -> inherited_t& {
        inherited_t::arg_m = std::min(max_m, std::max(i, min_m));
        return *this;
    }

private:
    static auto fct(stream_type& strm, const argument_type& i) -> stream_type& {
        strm.width(i);
        return strm;
    }

    argument_type min_m;
    argument_type max_m;
};

using bounded_width = basic_bounded_width<char, std::char_traits<char>>;
using wbounded_width = basic_bounded_width<wchar_t, std::char_traits<wchar_t>>;

//! @}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/

#endif

/**************************************************************************************************/
