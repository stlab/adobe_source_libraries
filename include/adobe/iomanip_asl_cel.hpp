/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifdef ADOBE_STD_SERIALIZATION

/**************************************************************************************************/

#ifndef ADOBE_IOMANIP_ASL_CEL_HPP
#define ADOBE_IOMANIP_ASL_CEL_HPP

/**************************************************************************************************/

#include <adobe/iomanip.hpp>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

//!\ingroup manipulator
class asl_cel_format : public format_base {
    using inherited_t = format_base;

public:
    using stream_type = inherited_t::stream_type;

    explicit asl_cel_format(bool safe_strings) : escape_m(safe_strings) {}

    void begin_format(stream_type& os) override;

    void begin_bag(stream_type& os, const std::string& ident) override;

    void begin_sequence(stream_type& os) override;

    void begin_atom(stream_type& os, const serializable_t&) override;

private:
    void stack_event(stream_type& os, bool is_push) override;

    void handle_atom(stream_type& os, bool is_push);

    bool escape_m;
};

/**************************************************************************************************/

//!\ingroup manipulator
auto begin_asl_cel(std::ostream& os) -> std::ostream&;

//!\ingroup manipulator
auto end_asl_cel(std::ostream& os) -> std::ostream&;

//!\ingroup manipulator
auto begin_asl_cel_unsafe(std::ostream& os) -> std::ostream&;

//!\ingroup manipulator
auto end_asl_cel_unsafe(std::ostream& os) -> std::ostream&;

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/

#endif

/**************************************************************************************************/
