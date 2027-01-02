/*
    Copyright 2005-2007 Adobe Systems Incorporated and others
    Distributed under the Boost Software License - Version 1.0 (see the accompanying file LICENSE
    or a copy at https://stlab.github.io/adobe_source_libraries/licenses.html)
*/

/**************************************************************************************************/

#include <adobe/md5.hpp>
#include <boost/date_time/date_defs.hpp>
#include <boost/date_time/posix_time/posix_time_config.hpp>
#include <boost/date_time/posix_time/ptime.hpp>
#include <boost/date_time/time_clock.hpp>
#include <boost/winapi/config.hpp>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <functional>
#include <mutex>
#include <thread>

#include <adobe/config.hpp> // IWYU pragma: keep
#include <adobe/implementation/zuid_sys_dep.hpp>
#include <adobe/once.hpp>

#if ADOBE_PLATFORM_WIN
#include <windows.h> // NOLINT(misc-include-cleaner)
#endif

#if defined(BOOST_MSVC)
#pragma warning(push)
#pragma warning(disable : 4244) // conversion from type to type, possible loss of data
#pragma warning(disable : 4996) // c runtime library deprecated function warning
#endif

#include <boost/date_time/posix_time/posix_time_types.hpp> // NOLINT(misc-include-cleaner)

#if defined(BOOST_MSVC)
#pragma warning(pop)
#endif

#if defined(BOOST_HAS_GETTIMEOFDAY)
#include <sys/time.h>
#endif

// Use POSIX process and host information only on non-Windows platforms.
#if defined(BOOST_HAS_UNISTD_H) && !ADOBE_PLATFORM_WIN
#define ADOBE_HAS_UNISTD_H() 1
#else
#define ADOBE_HAS_UNISTD_H() 0
#endif

#if ADOBE_HAS_UNISTD_H()
#include <array>
#include <unistd.h>
#endif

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

using namespace std;

namespace {

/**************************************************************************************************/

/* data type for UUID generator persistent state */
struct uuid_state_t {
    adobe::uuid_time_t ts_m;   /* saved timestamp */
    adobe::uuid_node_t node_m; /* saved node ID */
    std::uint16_t cs_m;        /* saved clock sequence */
};

/**************************************************************************************************/

ADOBE_THREAD_LOCAL_STORAGE(uuid_state_t, zuid_uuid_state)
ADOBE_THREAD_LOCAL_STORAGE_1(bool, zuid_uuid_state_inited, false)

ADOBE_THREAD_LOCAL_STORAGE(adobe::uuid_node_t, zuid_ieee_node)
ADOBE_THREAD_LOCAL_STORAGE_1(bool, zuid_ieee_node_inited, false)

/**************************************************************************************************/

void init_zuid_sys_dep_once_() {
    ADOBE_THREAD_LOCAL_STORAGE_INITIALIZE(zuid_uuid_state);
    ADOBE_THREAD_LOCAL_STORAGE_INITIALIZE(zuid_uuid_state_inited);
    ADOBE_THREAD_LOCAL_STORAGE_INITIALIZE(zuid_ieee_node);
    ADOBE_THREAD_LOCAL_STORAGE_INITIALIZE(zuid_ieee_node_inited);
}

/**************************************************************************************************/

static once_flag init_zuid_sys_dep_flag;

void init_zuid_sys_dep_once() { call_once(init_zuid_sys_dep_flag, &init_zuid_sys_dep_once_); }

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

namespace {

/**************************************************************************************************/

auto get_generic_random_info() -> adobe::md5_t::digest_t {
    struct randomness {
        randomness() :
            thread_id_m(std::hash<std::thread::id>()(std::this_thread::get_id()))
#if ADOBE_HAS_UNISTD_H()
            ,
            pid_m(getpid()), uid_m(getuid()), gid_m(getgid())
#endif
        {
            time_m = std::chrono::high_resolution_clock::now();
#if ADOBE_HAS_UNISTD_H()
            gethostname(hostname_m.data(), hostname_m.size() - 1);
#endif
#if defined(BOOST_HAS_GETTIMEOFDAY)
            gettimeofday(&timeval_m, nullptr);
#endif
        }

        std::size_t thread_id_m;
        std::chrono::time_point<std::chrono::high_resolution_clock> time_m;
#if ADOBE_HAS_UNISTD_H()
        pid_t pid_m;
        uid_t uid_m;
        gid_t gid_m;
        std::array<char, 257> hostname_m;
#endif
#if defined(BOOST_HAS_GETTIMEOFDAY)
        // include-cleaner lacks the POSIX timeval public-header mapping.
        // https://github.com/llvm/llvm-project/issues/64336
        // Remove when clang-tidy recognizes <sys/time.h>.
        timeval timeval_m; // NOLINT(misc-include-cleaner)
#endif
    };

    randomness r;

    return adobe::md5(&r, sizeof(r));
}

/**************************************************************************************************/

#if ADOBE_PLATFORM_WIN && !BOOST_PLAT_WINDOWS_UWP

/**************************************************************************************************/

adobe::md5_t::digest_t get_random_info() {
    struct randomness {
        randomness() :
            generic_random_m(get_generic_random_info()), tc(::GetTickCount()),
            l(MAX_COMPUTERNAME_LENGTH + 1), processID(::GetCurrentProcessId()) {
            GlobalMemoryStatus(&m);
            GetSystemInfo(&s);
            GetSystemTimeAsFileTime(&t);
            QueryPerformanceCounter(&pc);
            GetComputerNameA(hostname, &l);
        }

        adobe::md5_t::digest_t generic_random_m;
        MEMORYSTATUS m;   /* memory usage stats */
        SYSTEM_INFO s;    /* random system stats */
        FILETIME t;       /* 100ns resolution (nominally) time of day */
        LARGE_INTEGER pc; /* high resolution performance counter */
        DWORD tc;         /* milliseconds since last boot */
        DWORD l;
        DWORD processID;
        char hostname[MAX_COMPUTERNAME_LENGTH + 1];
    };

    randomness r;

    return adobe::md5(&r, sizeof(r));
}

/**************************************************************************************************/

#elif defined(BOOST_HAS_THREADS) || ADOBE_HAS_UNISTD_H() || defined(BOOST_HAS_GETTIMEOFDAY)

/**************************************************************************************************/

auto get_random_info() -> adobe::md5_t::digest_t { return get_generic_random_info(); }

/**************************************************************************************************/

#endif

/**************************************************************************************************/

void random_address(uuid_node_t* node) {
    adobe::md5_t::digest_t seed(get_random_info());

    seed[0] |= 0x80U; // Mark this as multicast

    std::memcpy(node, &seed[0], sizeof(uuid_node_t));
}

/**************************************************************************************************/

} // namespace

/**************************************************************************************************/

void get_system_time(uuid_time_t* uuid_time) {
    // REVISIT (fbrereto) : universal_time() is only available on the second_clock.
    //                      It would be nice if it was one on the microsec_clock.

    boost::posix_time::ptime then(boost::gregorian::date(1585, boost::date_time::Oct, 15));
    boost::posix_time::ptime now(
        boost::date_time::second_clock<boost::posix_time::ptime>::universal_time());
    *uuid_time = static_cast<uuid_time_t>((now - then).total_nanoseconds() /
                                          boost::posix_time::time_duration::ticks_per_second());
}

/**************************************************************************************************/

void get_ieee_node_identifier(uuid_node_t* node) {
    init_zuid_sys_dep_once();

    bool& inited(ADOBE_THREAD_LOCAL_STORAGE_ACCESS(zuid_ieee_node_inited));
    adobe::uuid_node_t& saved_node(ADOBE_THREAD_LOCAL_STORAGE_ACCESS(zuid_ieee_node));

    if (!inited) {
        random_address(&saved_node);

        inited = true;
    }

    *node = saved_node;
}

/**************************************************************************************************/

/*
    generate a crypto-quality random number.
    This sample doesn't do that, but it's closer than the last one.
*/

auto true_random() -> std::uint64_t {
    std::uint64_t result;
    adobe::md5_t::digest_t seed(get_random_info());

    std::memcpy(&result, &seed[0], sizeof(result));

    return result;
}

/**************************************************************************************************/

/* read_state -- read UUID generator state from non-volatile store */
auto read_state(std::uint16_t* clockseq, uuid_time_t* timestamp, uuid_node_t* node)
    -> std::int16_t {
    init_zuid_sys_dep_once();

    bool& state_inited(ADOBE_THREAD_LOCAL_STORAGE_ACCESS(zuid_uuid_state_inited));

    if (!state_inited) return static_cast<std::int16_t>(0);

    uuid_state_t& state(ADOBE_THREAD_LOCAL_STORAGE_ACCESS(zuid_uuid_state));

    *clockseq = state.cs_m;
    *timestamp = state.ts_m;
    *node = state.node_m;

    return static_cast<std::int16_t>(1);
}

/* write_state -- save UUID generator state back to non-volatile storage */
// Preserve UUID state argument ordering.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
void write_state(std::uint16_t clockseq, uuid_time_t timestamp, uuid_node_t node) {
    init_zuid_sys_dep_once();

    bool& state_inited(ADOBE_THREAD_LOCAL_STORAGE_ACCESS(zuid_uuid_state_inited));
    uuid_state_t& state(ADOBE_THREAD_LOCAL_STORAGE_ACCESS(zuid_uuid_state));

    /* always save state to volatile shared state */
    state.cs_m = clockseq;
    state.ts_m = timestamp;
    state.node_m = node;

    state_inited = true;
}

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/
