/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/config.hpp>

#include <adobe/zuid.hpp>
#include <algorithm>

#include <cassert>
#include <cstdio>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

/**************************************************************************************************/

/**************************************************************************************************/

auto main(int argc, char** argv) -> int try {
    if (argc > 1) {
        if (std::string(argv[1]) == "--test") {
            std::string test_uuid("baadf00d-cafe-1337-d00d-feeddeadbeef");
            std::string test_uuid2("baadf00d-feed-dead-beef-1337cafed00d");

            adobe::zuid_t zuid1(test_uuid);
            adobe::zuid_t zuid2(test_uuid2.c_str());

            std::cout << "Extended test:" << '\n';

            assert(zuid1.str() == test_uuid);
            assert(zuid2.c_str() == test_uuid2);
            assert(zuid1 == adobe::zuid_t(test_uuid.c_str()));
            assert(zuid1 != zuid2);

            std::string test_uuid3("feeddead-beef-a7da-1337-cafed00d0000");

            adobe::zuid_t zuid3(test_uuid3);

            assert(zuid3 != zuid1 && zuid3 != zuid2);

            zuid3 = zuid1;

            assert(zuid3 == zuid1 && zuid3 != adobe::zuid_t(test_uuid3));

            assert(adobe::zuid_t::null.str() == "00000000-0000-0000-0000-000000000000");

            std::cout << "Default ctor'd zuid: " << adobe::zuid_t().c_str() << '\n';

            std::cout << "Known bad uuid1: " << adobe::zuid_t("").c_str() << '\n'
                      << "          uuid2: " << adobe::zuid_t("bad").c_str() << '\n'
                      << "          uuid3: " << adobe::zuid_t("bad-f00d").c_str() << '\n'
                      << "          uuid4: " << adobe::zuid_t("bad-f00d-badd").c_str() << '\n'
                      << "          uuid5: " << adobe::zuid_t("bad-f00d-badd-d00d").c_str() << '\n'
                      << "          uuid6: " << adobe::zuid_t("bad-f00d-badd-d00d-deadbeef").c_str()
                      << '\n';

            std::cout << "Sort Test:" << '\n';

            using zuid_set_t = std::vector<adobe::zuid_t>;

            adobe::zuid_t domain(test_uuid);

            zuid_set_t zuid_set;

            zuid_set.emplace_back(domain, "Ted,");
            zuid_set.emplace_back(domain, "Something");
            zuid_set.emplace_back(domain, "is");
            zuid_set.emplace_back(domain, "definitely");
            zuid_set.emplace_back(domain, "afoot");
            zuid_set.emplace_back(domain, "at");
            zuid_set.emplace_back(domain, "the");
            zuid_set.emplace_back(domain, "Circle");
            zuid_set.emplace_back(domain, "K");

            for (auto& first : zuid_set)
                std::cout << ' ' << first.c_str() << '\n';

            std::ranges::sort(zuid_set);

            std::cout << "Sorted:" << '\n';

            for (auto& first : zuid_set)
                std::cout << ' ' << first.c_str() << '\n';
        } else {
            std::cout << "Adobe Source Libraries ZUID generator; version " << ADOBE_VERSION_MAJOR
                      << '.' << ADOBE_VERSION_MINOR << '.' << ADOBE_VERSION_SUBMINOR << '\n'
                      << "http://stlab.adobe.com" << '\n'
                      << '\n';
            std::cout << "Usage:" << '\n';
            std::cout << "  " << argv[0] << '\n';
            std::cout << "    > generate a ZUID" << '\n';
            std::cout << "  " << argv[0] << " --test" << '\n';
            std::cout << "    > Run extended test over adobe::zuid_t API" << '\n';
        }
    } else {
        std::cout << adobe::zuid_t().c_str() << '\n';
    }

    return 0;
} catch (const std::exception& error) {
    (void)std::fprintf(stderr, "Exception: %s\n", error.what());
    return 1;
} catch (...) {
    (void)std::fputs("Unknown exception\n", stderr);
    return 1;
}
