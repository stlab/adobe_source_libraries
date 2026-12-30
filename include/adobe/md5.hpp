/*
    Copyright 2005-2007 Adobe Systems Incorporated and others
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#ifndef ADOBE_MD5_HPP
#define ADOBE_MD5_HPP

#include <adobe/config.hpp>

#include <array>
#include <cstddef>
#include <cstdint>

/**************************************************************************************************/

/*
    Relevant copyright information is provided below and may not be removed from this file.

    Derived from the RSA Data Security, Inc. MD5 Message-Digest Algorithm.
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

namespace adobe {

/*!
\defgroup secure_algorithm Security Related
\ingroup algorithm
*/

/*!
\class adobe::md5_t
\ingroup secure_algorithm

\brief MD5 hash generator
*/

/*!
\typedef adobe::md5_t::digest_t

Type used to store the digest result of an MD5 hash
*/

/*!
\fn void adobe::md5_t::update(void* input_block, std::size_t input_length)

Includes a block of data in the MD5 hash being performed.

\param input_block  The block of data to be hashed
\param input_length Length in bytes of the input data
*/

/*!
\fn adobe::md5_t::digest_t adobe::md5_t::final()

Finalizes the input hash and clears the MD5 hash state information

\return An MD5 digest of the input blocks specified
*/

/**************************************************************************************************/

class md5_t {
public:
    using digest_t = std::array<std::uint8_t, 16>;

    md5_t();

    void update(void* input_block, std::size_t input_length);

    auto final() -> digest_t;

private:
    void reset();

    std::array<std::uint32_t, 4> state_m;  /* state (ABCD) */
    std::array<std::uint32_t, 2> count_m;  /* number of bits, modulo 2^64 (lsb first) */
    std::array<std::uint8_t, 64> buffer_m; /* input buffer */
};

/**************************************************************************************************/

/*!
\relates md5_t

Quick and dirty MD5 hash function for a single input block

\param input_block  The block of data to be hashed
\param input_length Length in bytes of the input data

\return An MD5 digest of the input block for the length specified
*/
inline auto md5(void* input_block, std::size_t input_length) -> md5_t::digest_t {
    md5_t m;

    m.update(input_block, input_length);

    return m.final();
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
