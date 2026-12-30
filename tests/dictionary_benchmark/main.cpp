/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#include <adobe/any_regular.hpp>
#include <adobe/name.hpp>
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <random>
#include <stdexcept>
#include <string>
#include <unordered_map>

#include <adobe/dictionary.hpp>
#include <adobe/timer.hpp>
#include <adobe/zuid.hpp>
#include <utility>
#include <vector>

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

template <std::size_t N = 4>
struct large // : boost::totally_ordered< large<N> >
{
    large() = default;

    std::array<double, N> a;
};

template <std::size_t N>
auto operator==(const large<N>&, const large<N>&) -> bool {
    return true;
}

// GCC isn't happy without this operator
template <std::size_t N>
auto operator!=(const large<N>&, const large<N>&) -> bool {
    return false;
}

template <std::size_t N>
auto operator<(const large<N>&, const large<N>&) -> bool {
    return false;
}

template <std::size_t N>
auto operator<<(std::ostream& s, const large<N>&) -> std::ostream& {
    return s;
}

using large_t = large<>;

/**************************************************************************************************/

auto random_key() -> adobe::name_t {
#if 0

    // random low ASCII string -- faster than a zuid, more randomness to the characters (less aliasing by the hash function)
    // isalnum(c) | ispunct(c) | isspace(c)
    // unfortunately, I can't guarantee that this will not cycle and give 2 identical keys (which it may have done)

    const int keyLength = 36;
    std::array<char,  keyLength+1 > keyBuffer;
    const char allowedChars[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890`~!@#$%^&*()-_=+[{]}\\|;:'\",<.>/? ";
    const int maxIndex = sizeof(allowedChars) / sizeof(char);

    // last few chars are an incremented number to guarantee uniqueness
    static unsigned long counter = 1;
    const int counterLength = 6;

    for (std::size_t i(0); i <= (keyLength - counterLength); ++i)
    {
        int c = ((unsigned long)(rand() >> 2) & 0x7FFF) % maxIndex;
        keyBuffer[i] = allowedChars[c];
    }

    // convert counter to a string 6 bits at a time
    keyBuffer[keyLength - 6] = allowedChars[ (counter>>26) & 63 ];
    keyBuffer[keyLength - 5] = allowedChars[ (counter>>24) & 63 ];
    keyBuffer[keyLength - 4] = allowedChars[ (counter>>18) & 63 ];
    keyBuffer[keyLength - 3] = allowedChars[ (counter>>12) & 63 ];
    keyBuffer[keyLength - 2] = allowedChars[ (counter>>6) & 63 ];
    keyBuffer[keyLength - 1] = allowedChars[ (counter>>0) & 63 ];

    ++counter;

    keyBuffer[keyLength] = 0;   // make sure the key is NULL terminated


    return adobe::name_t( keyBuffer );

#else

    // random zuid string - slightly slower, because it uses only a subset of ASCII (more aliasing
    // by the hash function)
    static adobe::zuid_t base_zuid("3AD0DB88-4B21-4E42-A899-A8338C19BF16");
    adobe::zuid_t tmp_zuid;
    adobe::zuid_t final_zuid(base_zuid, tmp_zuid.str());

    return adobe::name_t(final_zuid.c_str());

#endif
}

/**************************************************************************************************/

inline auto get_regular(int type) -> const adobe::any_regular_t& {
    static const large_t large{};
    static const adobe::any_regular_t small_s(42);
    static const adobe::any_regular_t large_s(large);

    if (type == 0)
        return small_s;
    else if (type == 1)
        return large_s;
    else
        throw std::runtime_error("!");
}

/**************************************************************************************************/

struct less_str {
    auto operator()(const char* x, const char* y) const -> bool { return (strcmp(x, y) < 0); }
};

using std_map_dictionary_t = std::map<const char*, adobe::any_regular_t, less_str>;

// Shared benchmark size/type/label/repeat
// order.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
auto test_std_map(std::size_t n, int type, const std::string& label, std::size_t Repeat)
    -> std::pair<double, double> {
    std_map_dictionary_t d;

    // initialize the dictionary with semi-random keys
    for (std::size_t i(0); i < n; ++i)
        d[random_key().c_str()] = get_regular(type);

    // sanity check the dictionary size
    assert(d.size() == n);

    // time the dictionary constructor overhead
    adobe::timer_t timer;

    timer.reset();
    for (std::size_t i(0); i < Repeat; ++i) {
        // Measure copy construction.
        // NOLINTNEXTLINE(performance-unnecessary-copy-initialization)
        const std_map_dictionary_t cctor_test(d);

        // sanity check!
        assert(cctor_test.size() == n);
    }

    double cctor_avg(timer.split() / static_cast<double>(Repeat));

    // create a random lookup order table to prevent order bias in the searches
    // that could be a huge problem with a binary search or tree structure search
    auto iter(d.begin());
    std::vector<const char*> randomKeyList;

    while (iter != d.end()) {
        randomKeyList.push_back(iter->first);
        ++iter;
    }

    // randomize the key list

    std::shuffle(randomKeyList.begin(), randomKeyList.end(), std::mt19937{std::random_device{}()});

    // time the dictionary lookup (vector iterator should have VERY little overhead)
    timer.reset();
    for (std::size_t i(0); i < Repeat; ++i) {
        for (auto j(randomKeyList.begin()); j != randomKeyList.end(); ++j) {
            auto found(d.find(*j));

            // sanity check!  (if this is optimized out, then the search may be optimized out)
            if (found->first != *j) throw std::logic_error("benchmark lookup failed");
        }
    }

    double find_avg(timer.split() / static_cast<double>(n * Repeat));

    // report quick results to stdout
    std::cout << n << "/" << label << ":"
              << " cctor: " << cctor_avg << "ms"
              << " lookup: " << find_avg << "ms" << '\n';

    // and return a pair of results
    return std::make_pair(cctor_avg, find_avg);
}

/**************************************************************************************************/

struct equal_str {
    auto operator()(const char* x, const char* y) const -> bool { return std::strcmp(x, y) == 0; }
};

using hash_map_dictionary_t =
    std::unordered_map<const char*, adobe::any_regular_t, std::hash<const char*>, equal_str>;

// Shared benchmark size/type/label/repeat
// order.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
auto test_hash_map(std::size_t n, int type, const std::string& label, std::size_t Repeat)
    -> std::pair<double, double> {
    hash_map_dictionary_t d;

    // initialize the dictionary with semi-random keys
    for (std::size_t i(0); i < n; ++i)
        d[random_key().c_str()] = get_regular(type);

    // sanity check the dictionary size
    assert(d.size() == n);

    // time the dictionary constructor overhead
    adobe::timer_t timer;

    timer.reset();
    for (std::size_t i(0); i < Repeat; ++i) {
        // Measure copy construction.
        // NOLINTNEXTLINE(performance-unnecessary-copy-initialization)
        const hash_map_dictionary_t cctor_test(d);

        // sanity check!
        assert(cctor_test.size() == n);
    }

    double cctor_avg(timer.split() / static_cast<double>(Repeat));

    // create a random lookup order table to prevent order bias in the searches
    // that could be a huge problem with a binary search or tree structure search
    auto iter(d.begin());
    std::vector<const char*> randomKeyList;

    while (iter != d.end()) {
        randomKeyList.push_back(iter->first);
        ++iter;
    }

    // randomize the key list
    std::shuffle(randomKeyList.begin(), randomKeyList.end(), std::mt19937{std::random_device{}()});

    // time the dictionary lookup (vector iterator should have VERY little overhead)
    timer.reset();
    for (std::size_t i(0); i < Repeat; ++i) {
        for (auto j(randomKeyList.begin()); j != randomKeyList.end(); ++j) {
            auto found(d.find(*j));

            // sanity check!  (if this is optimized out, then the search may be optimized out)
            if (found->first != *j) throw std::logic_error("benchmark lookup failed");
        }
    }

    double find_avg(timer.split() / static_cast<double>(n * Repeat));

    // report quick results to stdout
    std::cout << n << "/" << label << ":"
              << " cctor: " << cctor_avg << "ms"
              << " lookup: " << find_avg << "ms" << '\n';

    // and return a pair of results
    return std::make_pair(cctor_avg, find_avg);
}

/**************************************************************************************************/

// Shared benchmark size/type/label/repeat
// order.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
auto test_adobe_dictionary(std::size_t n, int type, const std::string& label, std::size_t Repeat)
    -> std::pair<double, double> {
    adobe::dictionary_t d;

    // initialize the dictionary with semi-random keys
    for (std::size_t i(0); i < n; ++i)
        d.insert(adobe::dictionary_t::value_type(random_key(), get_regular(type)));

    // sanity check the dictionary size
    assert(d.size() == n);

    // time the dictionary constructor overhead
    adobe::timer_t timer;

    timer.reset();
    for (std::size_t i(0); i < Repeat; ++i) {
        // Measure copy construction.
        // NOLINTNEXTLINE(performance-unnecessary-copy-initialization)
        const adobe::dictionary_t cctor_test(d);

        // sanity check!
        assert(cctor_test.size() == n);
    }

    double cctor_avg(timer.split() / static_cast<double>(Repeat));

    // create a random lookup order table to prevent order bias in the searches
    // that could be a huge problem with a binary search or tree structure search
    adobe::dictionary_t::iterator iter(d.begin());
    std::vector<adobe::name_t> randomKeyList;

    while (iter != d.end()) {
        randomKeyList.push_back(iter->first);
        ++iter;
    }

    // randomize the key list
    std::shuffle(randomKeyList.begin(), randomKeyList.end(), std::mt19937{std::random_device{}()});

    // time the dictionary lookup (vector iterator should have VERY little overhead)
    timer.reset();
    for (std::size_t i(0); i < Repeat; ++i) {
        for (auto j(randomKeyList.begin()); j != randomKeyList.end(); ++j) {
            adobe::dictionary_t::iterator found(d.find(*j));

            // sanity check!  (if this is optimized out, then the search may be optimized out)
            if (found->first != *j) throw std::logic_error("benchmark lookup failed");
        }
    }

    double find_avg(timer.split() / static_cast<double>(n * Repeat));

    // report quick results to stdout
    std::cout << n << "/" << label << ":"
              << " cctor: " << cctor_avg << "ms"
              << " lookup: " << find_avg << "ms" << '\n';

    // and return a pair of results
    return std::make_pair(cctor_avg, find_avg);
}

/**************************************************************************************************/

void do_test(std::size_t n, std::ofstream& results, std::size_t Repeat) {
    // There is a typedef for _small_ as char on Windows?
    std::pair<double, double> small_v(test_adobe_dictionary(n, 0, "small", Repeat));
    std::pair<double, double> large(test_adobe_dictionary(n, 1, "large", Repeat));
    std::pair<double, double> hashed_small(test_hash_map(n, 0, "hash_small", Repeat));
    std::pair<double, double> hashed_large(test_hash_map(n, 0, "hash_large", Repeat));
    std::pair<double, double> std_small(test_std_map(n, 0, "std_small", Repeat));
    std::pair<double, double> std_large(test_std_map(n, 0, "std_large", Repeat));

    // report the results in a comma separated file
    results << n << "," << small_v.first << "," << large.first << "," << small_v.second << ","
            << large.second << "," << hashed_small.first << "," << hashed_large.first << ","
            << hashed_small.second << "," << hashed_large.second << "," << std_small.first << ","
            << std_large.first << "," << std_small.second << "," << std_large.second << "," << '\n';
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

auto main() -> int try {
    std::cerr << "dictionary_benchmark compiled " << __DATE__ << " " << __TIME__ << '\n';

    // std::srand(std::time(0));
    // Benchmark runs must use the same corpus.
    // NOLINTNEXTLINE(bugprone-random-generator-seed,cert-msc32-c,cert-msc51-cpp)
    std::srand(4242);

#ifndef NDEBUG
    std::ofstream output("results_debug.csv");
#else
    std::ofstream output("results_release.csv");
#endif

    output << "elements,small cctor,large cctor,small find,large find,"
           << "hash_map small cctor,hash_map large cctor,hash_map small find,hash_map large find,"
           << "std::map small cctor,std::map large cctor,std::map small find,std::map large find"
           << '\n';

#if 0
    for (int i(0); i < 20; ++i)
        std::cout << random_key().c_str() << std::endl;
#else
    const std::size_t maximumSize = 2500;
    const std::size_t sizeIncrement = 25;
    const std::size_t repeatMaximum = 500000000L / maximumSize;

    for (std::size_t i(0); i <= maximumSize; i += sizeIncrement) {
        // try to keep the execution time close to constant per size
        // this is entirely for the sanity and patience of the
        // person running and debugging this code :-)
        std::size_t iterations = repeatMaximum / (i + 1);

        if (iterations < 2) iterations = 2;

        do_test(i, output, iterations);
    }
#endif
    return 0;
} catch (const std::exception& error) {
    (void)std::fprintf(stderr, "Exception: %s\n", error.what());
    return 1;
} catch (...) {
    (void)std::fputs("Unknown exception\n", stderr);
    return 1;
}

/**************************************************************************************************/
