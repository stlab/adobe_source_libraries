/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/

#include <array>
#include <cstddef>
#include <cstdio>
#include <exception>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

#include <boost/version.hpp>

#include <adobe/config.hpp>
#include <adobe/md5.hpp>
#include <string>

auto main(int argc, char* argv[]) -> int try {
    if (argc != 3) {
        std::cout << "usage: " << argv[0] << " hash file " << '\n';
        std::cout << "       check the MD5 hash of a file" << '\n';
        std::cout << "       Adobe Source Libraries v" << ADOBE_VERSION_MAJOR << "."
                  << ADOBE_VERSION_MINOR << "." << ADOBE_VERSION_SUBMINOR << '\n';
        std::cout << "       Boost v" << BOOST_VERSION / 100000 << "." << BOOST_VERSION / 100 % 1000
                  << "." << BOOST_VERSION % 100 << '\n';

        return 1;
    }

    bool success = false;

    try {
        adobe::md5_t m;
        std::filesystem::path file_path(argv[2]);
        // openmode is a standard BitmaskType.
        // NOLINTNEXTLINE(bugprone-signed-bitwise)
        std::ifstream stream(file_path, std::ios::binary | std::ios::in);

        while (stream.good()) {
            std::array<std::ifstream::char_type, std::size_t{256} * 1024U> buffer;

            stream.read(&buffer[0], static_cast<std::streamsize>(buffer.size()));

            std::streamsize gcount(stream.gcount());

            if (gcount > 0) m.update(&buffer[0], static_cast<std::size_t>(gcount));
        }

        adobe::md5_t::digest_t hash(m.final());
        auto first(hash.begin());
        auto last(hash.end());

        std::string actual;
        std::ostringstream oss(actual);
        for (; first != last; ++first) {
            oss.width(2);
            oss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(*first);
        }

        std::string expected(argv[1]);
        success = oss.str() == expected;
        if (!success) std::cout << "Expected: " << expected << " actual: " << oss.str() << '\n';
    }

    catch (const std::exception& error) {
        std::cerr << "Exception: " << error.what() << '\n';
    } catch (...) {
        std::cerr << "Unknown exception" << '\n';
    }
    return success ? 0 : 1;
} catch (const std::exception& error) {
    (void)std::fprintf(stderr, "Exception: %s\n", error.what());
    return 1;
} catch (...) {
    (void)std::fputs("Unknown exception\n", stderr);
    return 1;
}
