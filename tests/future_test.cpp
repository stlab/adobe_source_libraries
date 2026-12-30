/*
    Copyright 2026 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/

#include <adobe/future.hpp>
#include <doctest/doctest.h>

#include <future>
#include <type_traits>
#include <utility>

TEST_CASE("erased packaged tasks remain move-only and execute after moving") {
    using task_t = adobe::detail::any_packaged_task_;
    static_assert(!std::is_constructible_v<task_t, task_t&>);
    static_assert(!std::is_copy_constructible_v<task_t>);
    std::packaged_task<int()> task([]() -> int { return 42; });
    auto result = task.get_future();
    task_t erased(std::move(task));
    task_t moved(std::move(erased));
    moved();
    CHECK(result.get() == 42);
}
