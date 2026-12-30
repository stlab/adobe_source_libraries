/*
    Copyright 2005-2007 Adobe Systems Incorporated and others
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#ifndef ADOBE_ZUID_SYS_DEP_HPP
#define ADOBE_ZUID_SYS_DEP_HPP

/**************************************************************************************************/

/*
    Relevant copyright information is provided below and may not be removed from this file.
*/

/**************************************************************************************************/

/*
    Copyright (c) 1990 - 1993, 1996 Open Software Foundation, Inc.
    Copyright (c) 1989 by Hewlett-Packard Company, Palo Alto, Ca. &
    Digital Equipment Corporation, Maynard, Mass.
    Copyright (c) 1998 Microsoft.

    To anyone who acknowledges that this file is provided "AS IS" without any
    express or implied warranty: permission to use, copy, modify, and
    distribute this file for any purpose is hereby granted without fee,
    provided that the above copyright notices and this notice appears in all
    source code copies, and that none of the names of Open Software Foundation,
    Inc., Hewlett-Packard Company, or Digital Equipment Corporation be used in
    advertising or publicity pertaining to distribution of the software without
    specific, written prior permission. Neither Open Software Foundation, Inc.,
    Hewlett-Packard Company, Microsoft, nor Digital Equipment Corporation makes
    any representations about the suitability of this software for any purpose.
*/

/**************************************************************************************************/

#include <adobe/config.hpp>

#include <array>
#include <bit>
#include <cstdint>

#include <adobe/md5.hpp>

/*
    set the following to the number of 100ns ticks of
    the actual resolution of your system's clock
*/
inline constexpr int UUIDS_PER_TICK = 10;

/*
    Set the following to a call to acquire a system wide global lock
*/
#define STD_LOCK
#define STD_UNLOCK

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

using uuid_time_t = std::uint64_t;
using uuid_node_t = std::array<char, 6>;

/**************************************************************************************************/

void get_ieee_node_identifier(uuid_node_t* node);
void get_system_time(uuid_time_t* uuid_time);

auto true_random() -> std::uint64_t;

/**************************************************************************************************/

// NOTE (SRP) : From the HP man pages for these functions they swap between
// host and network byte order (I think it is going little to big endian).
// Mac is big endian so just NOP them.

template <typename I> // where I models a BinaryInteger
inline auto swab(I x) -> I;

template <> // where I models a BinaryInteger
inline auto swab<std::uint32_t>(std::uint32_t x) -> std::uint32_t {
    return (x << 24U) | ((x & 0x0000FF00U) << 8U) | ((x & 0x00FF0000U) >> 8U) | (x >> 24U);
}

template <> // where I models a BinaryInteger
inline auto swab<std::uint16_t>(std::uint16_t x) -> std::uint16_t {
    return static_cast<std::uint16_t>(std::rotl(x, 8)); // (x & 0xFF00) >> 8
}

/**************************************************************************************************/

#if ADOBE_PLATFORM_MAC

// Any other platforms that are Big Endian should use this code as well

template <typename I> // where I models a BinaryInteger
inline I host_to_net(I host) {
    return host;
}

template <typename I> // where I models a BinaryInteger
inline I net_to_host(I net) {
    return net;
}

#else

template <typename I> // where I models a BinaryInteger
inline auto host_to_net(I host) -> I {
    return swab(host);
}

template <typename I> // where I models a BinaryInteger
inline auto net_to_host(I net) -> I {
    return swab(net);
}

#endif

/**************************************************************************************************/

auto read_state(std::uint16_t* clockseq, uuid_time_t* timestamp, uuid_node_t* node) -> std::int16_t;
void write_state(std::uint16_t clockseq, uuid_time_t timestamp, uuid_node_t node);

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
