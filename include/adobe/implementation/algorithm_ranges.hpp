/*
    Copyright 2026 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
#ifndef ADOBE_IMPLEMENTATION_ALGORITHM_RANGES_HPP
#define ADOBE_IMPLEMENTATION_ALGORITHM_RANGES_HPP

#include <algorithm>
#include <functional>
#include <iterator>
#include <ranges>
#include <utility>

namespace adobe::implementation::algorithm_ranges {

// Keep result-shape adaptation in the legacy library, not stlab-algorithm.
#define ADOBE_DETAIL_RANGE_RESULT(name, member)                           \
    template <class... A>                                                 \
    inline auto name(A&&... args)                                         \
        -> decltype(std::ranges::name(std::forward<A>(args)...).member) { \
        return std::ranges::name(std::forward<A>(args)...).member;        \
    }

ADOBE_DETAIL_RANGE_RESULT(copy, out)
ADOBE_DETAIL_RANGE_RESULT(copy_backward, out)
ADOBE_DETAIL_RANGE_RESULT(reverse_copy, out)
ADOBE_DETAIL_RANGE_RESULT(remove_copy, out)
ADOBE_DETAIL_RANGE_RESULT(remove_copy_if, out)
ADOBE_DETAIL_RANGE_RESULT(replace_copy, out)
ADOBE_DETAIL_RANGE_RESULT(replace_copy_if, out)
ADOBE_DETAIL_RANGE_RESULT(unique_copy, out)
ADOBE_DETAIL_RANGE_RESULT(remove, begin())
ADOBE_DETAIL_RANGE_RESULT(remove_if, begin())
ADOBE_DETAIL_RANGE_RESULT(unique, begin())
ADOBE_DETAIL_RANGE_RESULT(partition, begin())
ADOBE_DETAIL_RANGE_RESULT(stable_partition, begin())
ADOBE_DETAIL_RANGE_RESULT(search, begin())
ADOBE_DETAIL_RANGE_RESULT(search_n, begin())
ADOBE_DETAIL_RANGE_RESULT(find_end, begin())

#undef ADOBE_DETAIL_RANGE_RESULT

#define ADOBE_DETAIL_RANGE_DIRECT(name)                     \
    template <class... A>                                   \
    inline auto name(A&&... args) -> decltype(auto) {       \
        return std::ranges::name(std::forward<A>(args)...); \
    }

ADOBE_DETAIL_RANGE_DIRECT(find)
ADOBE_DETAIL_RANGE_DIRECT(find_if)
ADOBE_DETAIL_RANGE_DIRECT(find_if_not)
ADOBE_DETAIL_RANGE_DIRECT(find_first_of)
ADOBE_DETAIL_RANGE_DIRECT(adjacent_find)
ADOBE_DETAIL_RANGE_DIRECT(count)
ADOBE_DETAIL_RANGE_DIRECT(count_if)

#undef ADOBE_DETAIL_RANGE_DIRECT

#define ADOBE_DETAIL_RANGE_VOID(name)                                   \
    template <class... A>                                               \
    inline void name(A&&... args) {                                     \
        static_cast<void>(std::ranges::name(std::forward<A>(args)...)); \
    }

ADOBE_DETAIL_RANGE_VOID(fill)
ADOBE_DETAIL_RANGE_VOID(generate)
ADOBE_DETAIL_RANGE_VOID(replace)
ADOBE_DETAIL_RANGE_VOID(replace_if)
ADOBE_DETAIL_RANGE_VOID(reverse)
ADOBE_DETAIL_RANGE_VOID(partial_sort_copy)

#undef ADOBE_DETAIL_RANGE_VOID

// Preserve the legacy less-than requirement instead of ranges::less's total ordering.
#define ADOBE_DETAIL_ORDERED_DIRECT(name)                                                \
    template <class I, class C = std::less<>>                                            \
    inline auto name(I first, I last, C compare = {})                                    \
        -> decltype(std::ranges::name(first, last, std::move(compare))) {                \
        return std::ranges::name(std::move(first), std::move(last), std::move(compare)); \
    }

ADOBE_DETAIL_ORDERED_DIRECT(min_element)
ADOBE_DETAIL_ORDERED_DIRECT(max_element)
ADOBE_DETAIL_ORDERED_DIRECT(is_sorted)

#undef ADOBE_DETAIL_ORDERED_DIRECT

#define ADOBE_DETAIL_ORDERED_VOID(name)                                                \
    template <class I, class C = std::less<>>                                          \
    inline void name(I first, I last, C compare = {}) {                                \
        static_cast<void>(                                                             \
            std::ranges::name(std::move(first), std::move(last), std::move(compare))); \
    }

ADOBE_DETAIL_ORDERED_VOID(stable_sort)
ADOBE_DETAIL_ORDERED_VOID(push_heap)
ADOBE_DETAIL_ORDERED_VOID(pop_heap)
ADOBE_DETAIL_ORDERED_VOID(make_heap)
ADOBE_DETAIL_ORDERED_VOID(sort_heap)

#undef ADOBE_DETAIL_ORDERED_VOID

#define ADOBE_DETAIL_ORDERED_FOUND(name)                                                       \
    template <class I, class C = std::less<>>                                                  \
    inline auto name(I first, I last, C compare = {}) -> bool {                                \
        return std::ranges::name(std::move(first), std::move(last), std::move(compare)).found; \
    }

ADOBE_DETAIL_ORDERED_FOUND(next_permutation)
ADOBE_DETAIL_ORDERED_FOUND(prev_permutation)

#undef ADOBE_DETAIL_ORDERED_FOUND

#define ADOBE_DETAIL_ORDERED_PAIR(name)                                                \
    template <class I, class J, class C = std::less<>>                                 \
    inline auto name(I first, I last, J second, J end, C compare = {}) -> bool {       \
        return std::ranges::name(std::move(first), std::move(last), std::move(second), \
                                 std::move(end), std::move(compare));                  \
    }

ADOBE_DETAIL_ORDERED_PAIR(lexicographical_compare)
ADOBE_DETAIL_ORDERED_PAIR(includes)

#undef ADOBE_DETAIL_ORDERED_PAIR

#define ADOBE_DETAIL_ORDERED_OUTPUT(name)                                               \
    template <class I, class J, class O, class C = std::less<>>                         \
    inline auto name(I first, I last, J second, J end, O output, C compare = {}) -> O { \
        return std::ranges::name(std::move(first), std::move(last), std::move(second),  \
                                 std::move(end), std::move(output), std::move(compare)) \
            .out;                                                                       \
    }

ADOBE_DETAIL_ORDERED_OUTPUT(merge)
ADOBE_DETAIL_ORDERED_OUTPUT(set_union)
ADOBE_DETAIL_ORDERED_OUTPUT(set_intersection)
ADOBE_DETAIL_ORDERED_OUTPUT(set_difference)
ADOBE_DETAIL_ORDERED_OUTPUT(set_symmetric_difference)

#undef ADOBE_DETAIL_ORDERED_OUTPUT

/// Sorts the iterator range using the legacy default comparator and optional projection.
template <class I, class C = std::less<>, class P = std::identity>
inline void sort(I first, I last, C compare = {}, P project = {}) {
    std::ranges::sort(std::move(first), std::move(last), std::move(compare), std::move(project));
}

/// Finds the first element not less than `value`, including one-way legacy comparators.
template <class I, class S, class T, class C = std::less<>, class P = std::identity>
inline auto lower_bound(I first, S last, const T& value, C compare = {}, P project = {}) -> I {
    return std::ranges::partition_point(
        std::move(first), std::move(last), [&](auto&& element) -> auto {
            return std::invoke(compare, std::invoke(project, element), value);
        });
}

/// Finds the first element greater than `value`, including one-way legacy comparators.
template <class I, class S, class T, class C = std::less<>, class P = std::identity>
inline auto upper_bound(I first, S last, const T& value, C compare = {}, P project = {}) -> I {
    return std::ranges::partition_point(
        std::move(first), std::move(last), [&](auto&& element) -> auto {
            return !std::invoke(compare, value, std::invoke(project, element));
        });
}

/// Returns matching bounds without requiring comparisons between two search keys.
template <class I, class T, class C = std::less<>, class P = std::identity>
inline auto equal_range(I first, const I& last, const T& value, C compare = {}, P project = {}) {
    auto lower = algorithm_ranges::lower_bound(std::move(first), last, value, std::ref(compare),
                                               std::ref(project));
    auto upper =
        algorithm_ranges::upper_bound(lower, last, value, std::ref(compare), std::ref(project));
    return std::pair{lower, upper};
}

/// Compares the first range with its equal-length prefix in the second sequence.
template <class I, class J, class P = std::equal_to<>>
inline auto equal(I first, const I& last, J second, P predicate = {}) -> bool {
    return std::ranges::mismatch(std::move(first), last, std::move(second),
                                 std::unreachable_sentinel, std::move(predicate))
               .in1 == last;
}

/// Returns the first mismatching positions in the range and the second sequence.
template <class I, class J, class P = std::equal_to<>>
inline auto mismatch(I first, I last, J second, P predicate = {}) {
    auto result = std::ranges::mismatch(std::move(first), std::move(last), std::move(second),
                                        std::unreachable_sentinel, std::move(predicate));
    return std::pair{result.in1, result.in2};
}

/// Applies a unary operation and returns the advanced output position.
template <class I, class O, class F>
inline auto transform(I first, I last, O output, F function) -> O {
    return std::ranges::transform(std::move(first), std::move(last), std::move(output),
                                  std::move(function))
        .out;
}

/// Applies a binary operation to corresponding values and returns the advanced output.
template <class I, class J, class O, class F>
inline auto transform(I first, I last, J second, O output, F function) -> O {
    return std::ranges::transform(first, last, second, std::unreachable_sentinel, output,
                                  std::move(function))
        .out;
}

/// Invokes the callable on each value, preserving legacy reference-wrapper behavior.
template <class I, class F>
inline void for_each(I first, I last, F function) {
    std::ranges::for_each(first, last, std::move(function));
}

/// Exchanges corresponding elements and returns the advanced second iterator.
template <class I, class J>
inline auto swap_ranges(I first, I last, J second) -> J {
    return std::ranges::swap_ranges(first, last, second, std::unreachable_sentinel).in2;
}

/// Copies at most `count` values and returns both advanced positions.
template <class I, class N, class O>
inline auto copy_n(I first, N count, O output) {
    auto result = std::ranges::copy_n(std::move(first),
                                      static_cast<std::iter_difference_t<I>>(count), output);
    return std::pair{result.in, result.out};
}

/// Finds a bound in a counted range without an extra end-finding traversal.
template <class I, class N, class T, class C, class P>
inline auto lower_bound_n(I first, N count, const T& value, C compare, P project) -> I {
    return algorithm_ranges::lower_bound(
               std::counted_iterator(std::move(first),
                                     static_cast<std::iter_difference_t<I>>(count)),
               std::default_sentinel, value, std::move(compare), std::move(project))
        .base();
}

/// Finds the upper bound in a counted range.
template <class I, class N, class T, class C, class P>
inline auto upper_bound_n(I first, N count, const T& value, C compare, P project) -> I {
    return algorithm_ranges::upper_bound(
               std::counted_iterator(std::move(first),
                                     static_cast<std::iter_difference_t<I>>(count)),
               std::default_sentinel, value, std::move(compare), std::move(project))
        .base();
}

/// Finds the matching subrange in a counted range.
template <class I, class N, class T, class C, class P>
inline auto equal_range_n(I first, N count, const T& value, C compare, P project) {
    auto begin =
        std::counted_iterator(std::move(first), static_cast<std::iter_difference_t<I>>(count));
    auto lower = algorithm_ranges::lower_bound(begin, std::default_sentinel, value,
                                               std::ref(compare), std::ref(project));
    auto upper = algorithm_ranges::upper_bound(lower, std::default_sentinel, value,
                                               std::ref(compare), std::ref(project));
    return std::pair{lower.base(), upper.base()};
}

} // namespace adobe::implementation::algorithm_ranges

#endif
