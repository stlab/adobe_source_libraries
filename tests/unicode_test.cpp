/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <cstdint>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include <adobe/algorithm/copy.hpp>
#include <adobe/unicode.hpp>


/**************************************************************************************************/

namespace {

/**************************************************************************************************/

typedef std::vector<std::uint32_t> utf32_buffer_t;
typedef std::vector<std::uint16_t> utf16_buffer_t;
typedef std::vector<std::uint8_t> utf8_buffer_t;

/**************************************************************************************************/

void roundtrip_test(std::uint32_t code_point, bool print = true) {
    CAPTURE(code_point);
    /*
        We need to flex all parts of the unicode API given the code point that is passed in.
        This includes:
            - utf32 -> utf8 -> utf32
            - utf32 -> utf16 -> utf32
            - utf16 -> utf8 -> utf16
    */

    utf16_buffer_t utf16;
    utf8_buffer_t utf8;

    adobe::copy_utf<std::uint16_t>(&code_point, &code_point + 1, std::back_inserter(utf16));
    adobe::copy_utf<std::uint8_t>(&code_point, &code_point + 1, std::back_inserter(utf8));

    utf32_buffer_t utf16_roundtrip;
    utf32_buffer_t utf8_roundtrip;

    if (print) {
        std::cout << "Flexing API for code point 0x" << std::hex << code_point << "..."
                  << std::endl;
        std::cout << "   utf16 encoding is";
        for (utf16_buffer_t::iterator first(utf16.begin()), last(utf16.end()); first != last;
             ++first)
            std::cout << " 0x" << static_cast<std::uint32_t>(*first);
        std::cout << std::endl;
        std::cout << "    utf8 encoding is";
        for (utf8_buffer_t::iterator first(utf8.begin()), last(utf8.end()); first != last; ++first)
            std::cout << " 0x" << static_cast<std::uint32_t>(*first);
        std::cout << std::endl;
        std::cout << std::dec;
    }

    adobe::copy_utf<std::uint32_t>(utf16.begin(), utf16.end(),
                                     std::back_inserter(utf16_roundtrip));
    adobe::copy_utf<std::uint32_t>(utf8.begin(), utf8.end(), std::back_inserter(utf8_roundtrip));

    CHECK(utf16_roundtrip == utf32_buffer_t{code_point});
    CHECK(utf8_roundtrip == utf32_buffer_t{code_point});

    utf8_buffer_t utf8_2;
    utf16_buffer_t utf16_2;

    adobe::copy_utf<std::uint8_t>(utf16.begin(), utf16.end(), std::back_inserter(utf8_2));
    adobe::copy_utf<std::uint16_t>(utf8.begin(), utf8.end(), std::back_inserter(utf16_2));

    utf32_buffer_t utf16_roundtrip_2;

    adobe::copy_utf<std::uint32_t>(utf16_2.begin(), utf16_2.end(),
                                     std::back_inserter(utf16_roundtrip_2));

    CHECK(utf8_2 == utf8);
    CHECK(utf16_2 == utf16);
    CHECK(utf16_roundtrip_2 == utf32_buffer_t{code_point});

    if (print) {
        std::cout << "   code point 0x" << std::hex << code_point << std::dec << " (";
        adobe::copy(utf8, std::ostream_iterator<char>(std::cout));
        std::cout << ") roundtripped successfully." << std::endl;
    }
}

/**************************************************************************************************/

bool valid_code_point(std::uint32_t cp) {
    return !(cp >= 0xd800 && cp <= 0xdbff) && !(cp >= 0xdc00 && cp <= 0xdfff);
}

/**************************************************************************************************/

TEST_CASE("unicode representative code points roundtrip") {
    std::cout << "Singleton Roundtrip Tests" << std::endl;

    roundtrip_test(0x03B4);  // GREEK SMALL LETTER DELTA
    roundtrip_test(0x10137); // AEGEAN WEIGHT BASE UNIT
    roundtrip_test(0xc5);    // LATIN CAPITAL LETTER A WITH RING ABOVE
    roundtrip_test(0x212b);  // ANGSTROM SIGN
    roundtrip_test(0xF0000); // Hypothetical private-use glyph
}

/**************************************************************************************************/

TEST_CASE("unicode complete scalar range roundtrips" * doctest::skip()) {
    std::cout << "Performing complete range roundtrip test..." << std::endl;

    std::uint32_t first(0x0);
    std::uint32_t last(0x10ffff);

    try {
        for (; first <= last; ++first)
            if (valid_code_point(first))
                roundtrip_test(first, false);
    } catch (...) {
        std::cerr << std::endl
                  << "While processing value " << std::hex << first << std::dec << "..."
                  << std::endl;
        throw;
    }

    std::cout << "passed!" << std::endl;
}

/**************************************************************************************************/

TEST_CASE("unicode encodes supplementary-plane regression code point") {
    utf8_buffer_t result;
    std::uint32_t v(0x10abcd);

    adobe::copy_utf<std::uint8_t>(&v, std::next(&v), back_inserter(result));
    CHECK(result == utf8_buffer_t{0xf4, 0x8a, 0xaf, 0x8d});

    std::cout << std::hex;

    for (utf8_buffer_t::iterator first(result.begin()), last(result.end()); first != last; ++first)
        std::cout << " 0x" << static_cast<std::uint32_t>(*first);

    std::cout << std::dec;
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

/**************************************************************************************************/
