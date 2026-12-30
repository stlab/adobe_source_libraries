/*
    Copyright 2005-2007 Adobe Systems Incorporated and others
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#include <adobe/implementation/zuid_uuid.hpp>
#include <adobe/once.hpp>
#include <adobe/zuid.hpp>

#include <array>
#include <cstdint>
#include <cstdio>
#ifdef _MSC_VER
// MSVC's sscanf_s is declared by the C header.
// NOLINTNEXTLINE(modernize-deprecated-headers)
#include <stdio.h>
#endif
#include <mutex>
#include <stdexcept>
#include <string>
#include <vector>

/**************************************************************************************************/

/*
    Relevant copyright information is provided below and may not be removed from this file.

    Derived from the RSA Data Security, Inc. MD5 Message-Digest Algorithm.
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

/*
    MD5C.C - RSA Data Security, Inc., MD5 message-digest algorithm

    Copyright (C) 1991-2, RSA Data Security, Inc. Created 1991. All rights
    reserved.

    License to copy and use this software is granted provided that it is
    identified as the "RSA Data Security, Inc. MD5 Message-Digest Algorithm" in
    all material mentioning or referencing this software or this function.

    License is also granted to make and use derivative works provided that such
    works are identified as "derived from the RSA Data Security, Inc. MD5
    Message-Digest Algorithm" in all material mentioning or referencing the
    derived work.

    RSA Data Security, Inc. makes no representations concerning either the
    merchantability of this software or the suitability of this software for
    any particular purpose. It is provided "as is" without express or implied
    warranty of any kind.

    These notices must be retained in any copies of any part of this
    documentation and/or software.
*/

/**************************************************************************************************/

using namespace std;

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

using zuid_char_buffer_t = std::array<char, adobe::zuid_t::string_size_k + 1>;

ADOBE_THREAD_LOCAL_STORAGE(zuid_char_buffer_t, zuid_char_buffer)

/**************************************************************************************************/

void init_zuid_once_() {
    // initialize the thread-specific data

    ADOBE_THREAD_LOCAL_STORAGE_INITIALIZE(zuid_char_buffer);
}

/**************************************************************************************************/

once_flag init_zuid_flag;

void init_zuid_once() { call_once(init_zuid_flag, &init_zuid_once_); }

/**************************************************************************************************/

void format_uuid(zuid_char_buffer_t& buffer, const adobe::uuid_t& uuid) {
    std::uint32_t temp_data1{uuid.data1_m};

    const int written = std::snprintf(
        &buffer[0], std::size(buffer), "%08x-%04x-%04x-%02x%02x-%02x%02x%02x%02x%02x%02x",
        temp_data1, uuid.data2_m, uuid.data3_m, uuid.data4_m[0], uuid.data4_m[1], uuid.data4_m[2],
        uuid.data4_m[3], uuid.data4_m[4], uuid.data4_m[5], uuid.data4_m[6], uuid.data4_m[7]);
    if (written != adobe::zuid_t::string_size_k) throw std::runtime_error("UUID formatting failed");
}

/**************************************************************************************************/

auto empty_uuid() noexcept -> const adobe::uuid_t& {
    static adobe::uuid_t uuid_s = {.data1_m = 0, .data2_m = 0, .data3_m = 0, .data4_m = {0}};

    return uuid_s;
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/
#if !defined(ADOBE_NO_DOCUMENTATION)

zuid_t::zuid_t() : uuid_m(empty_uuid()) { uuid_create(&uuid_m); }

/**************************************************************************************************/

zuid_t::zuid_t(const zuid_t& zuid_t) : uuid_m(zuid_t.uuid_m) {}

#endif
/**************************************************************************************************/

zuid_t::zuid_t(const uuid_t& uuid) : uuid_m(uuid) {}

/**************************************************************************************************/

zuid_t::zuid_t(const std::string& zuid) : uuid_m(empty_uuid()) {
    /*
    Initially this constructor was written using streams. It was overly
    complicated because the zuid_t is formatted well to be read directly with an
    istream. It was rewritten to ensure it wouldn't fail.
    */

    std::array<char, zuid_t::string_size_k + 1> buffer = {
        0}; // Buffer large enough for a null terminated zuid_t

    zuid.copy(buffer.data(), zuid_t::string_size_k);

    uuid_m = zuid_t(&buffer[0]).uuid_m;
}

/**************************************************************************************************/

zuid_t::zuid_t(const char* zuid_t) : uuid_m(empty_uuid()) {
    unsigned long temp_data1;
    std::array<unsigned int, 8> temp_data;

// Secure versions of sscanf is used on MSVC to avoid warnings.
#ifdef _MSC_VER
    const int fields =
        ::sscanf_s(zuid_t, "%8lx-%4hx-%4hx-%2x%2x-%2x%2x%2x%2x%2x%2x", &temp_data1, &uuid_m.data2_m,
                   &uuid_m.data3_m, &temp_data[0], &temp_data[1], &temp_data[2], &temp_data[3],
                   &temp_data[4], &temp_data[5], &temp_data[6], &temp_data[7]);
#else
    const int fields =
        std::sscanf(zuid_t, "%8lx-%4hx-%4hx-%2x%2x-%2x%2x%2x%2x%2x%2x", &temp_data1,
                    &uuid_m.data2_m, &uuid_m.data3_m, &temp_data[0], &temp_data[1], &temp_data[2],
                    &temp_data[3], &temp_data[4], &temp_data[5], &temp_data[6], &temp_data[7]);
#endif

    if (fields != 11) {
        uuid_m = empty_uuid();
        return;
    }

    uuid_m.data1_m = static_cast<std::int32_t>(temp_data1);

    for (int i = 0; i < 8; ++i)
        uuid_m.data4_m[i] = static_cast<std::uint8_t>(temp_data[i]);
}

/**************************************************************************************************/

zuid_t::zuid_t(const zuid_t& name_space, const std::string& name) : uuid_m(empty_uuid()) {
    uuid_create_from_name(
        &uuid_m, name_space.uuid_m,
        const_cast<std::uint8_t*>(reinterpret_cast<const std::uint8_t*>(name.data())),
        static_cast<std::uint16_t>(name.length()));
}

/**************************************************************************************************/
#if !defined(ADOBE_NO_DOCUMENTATION)

zuid_t::zuid_t(zeroed) noexcept : uuid_m(empty_uuid()) {}

/**************************************************************************************************/

auto zuid_t::operator=(const zuid_t& other) -> zuid_t& {
    if (this != &other) uuid_m = other.uuid_m;

    return *this;
}

/**************************************************************************************************/

auto zuid_t::operator=(const uuid_t& uuid) -> zuid_t& {
    uuid_m = uuid;

    return *this;
}

#endif
/**************************************************************************************************/

auto zuid_t::str() const -> std::string {
    zuid_char_buffer_t buffer = {{0}};

    format_uuid(buffer, uuid_m);

    buffer[buffer.size() - 1] = 0;

    return {&buffer[0]};
}

/**************************************************************************************************/

auto zuid_t::c_str() const -> char* {
    init_zuid_once();

    zuid_char_buffer_t& buffer(ADOBE_THREAD_LOCAL_STORAGE_ACCESS(zuid_char_buffer));

    format_uuid(buffer, uuid_m);

    buffer[buffer.size() - 1] = 0;

    return &buffer[0];
}

/**************************************************************************************************/

auto operator==(const zuid_t& a, const zuid_t& b) -> bool {
    return uuid_compare(&a.uuid_m, &b.uuid_m) == 0;
}

/**************************************************************************************************/

auto operator<(const zuid_t& a, const zuid_t& b) -> bool {
    return uuid_compare(&a.uuid_m, &b.uuid_m) == -1;
}

/**************************************************************************************************/

const zuid_t zuid_t::null = zuid_t(zeroed());

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/
