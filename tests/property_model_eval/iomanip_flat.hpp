/*
    Copyright 2008 Adobe Systems Incorporated
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#ifdef ADOBE_STD_SERIALIZATION

/**************************************************************************************************/

#ifndef ADOBE_IOMANIP_FLAT_HPP
#define ADOBE_IOMANIP_FLAT_HPP

/**************************************************************************************************/

#include <adobe/config.hpp>

#include <adobe/iomanip.hpp>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

//!\ingroup manipulator
class flat_format : public format_base {
    using inherited_t = format_base;

public:
    using stream_type = inherited_t::stream_type;

    explicit flat_format(bool safe_strings) : escape_m(safe_strings) {}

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

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/

#endif

/**************************************************************************************************/
