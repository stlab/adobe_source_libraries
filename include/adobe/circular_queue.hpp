/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_CIRCULAR_QUEUE_HPP
#define ADOBE_CIRCULAR_QUEUE_HPP

/**************************************************************************************************/

#include <adobe/config.hpp>
#include <array>

#include <adobe/algorithm/equal.hpp>
#include <adobe/iterator.hpp>

#include <boost/operators.hpp>

#include <algorithm>
#include <cassert>
#include <vector>

/**************************************************************************************************/

namespace adobe {
/*!
\defgroup other_container Other containers: circular_queue, table_index, static_table, etc.
\ingroup container
*/

/*!
\typedef adobe::circular_queue::value_type

The type of object, \c T, stored in the queue.
*/

/*!
\typedef adobe::circular_queue::reference

Reference to \c T.
*/

/*!
\typedef adobe::circular_queue::pointer

Pointer to \c T.
*/

/*!
\typedef adobe::circular_queue::const_reference

Const reference to \c T.
*/

/*!
\typedef adobe::circular_queue::size_type

Equivalent to std::size_t.
*/

/*!
\fn adobe::circular_queue::circular_queue(std::size_t capacity = 0)

Creates a circular_queue.

\param capacity
    Capacity for this queue.
*/
/*!
\fn adobe::circular_queue::size_type adobe::circular_queue::size() const

\return
    The number of elements retained in the queue.
*/

/*!
\fn adobe::circular_queue::size_type adobe::circular_queue::capacity() const

\return
    \c Capacity.
*/

/*!
\fn adobe::circular_queue::size_type adobe::circular_queue::max_size() const

Equivalent to \c capacity(), provided for completeness.

\return
    \c Capacity
*/

/*!
\fn bool adobe::circular_queue::empty() const

\return
    \true if the queue's size is 0.
*/

/*!
\fn bool adobe::circular_queue::full() const

\return
    \true if <code>size() == capacity()</code>.
*/

/*!
\fn void adobe::circular_queue::clear()

All elements are removed from the queue. Equivalent to <code>while (size()) pop_front();</code>
except with constant complexity.
*/

/*!
\fn adobe::circular_queue::reference adobe::circular_queue::front()

\return
    A mutable reference to the element at the front of the queue, that is, the element least
recently inserted.

\pre
    \c empty() is \false.
*/

/*!
\fn adobe::circular_queue::const_reference adobe::circular_queue::front() const

\return
    A const reference to the element at the front of the queue, that is, the element least recently
inserted.

\pre
    \c empty() is \false.
*/

/*!
\fn void adobe::circular_queue::push_back(const value_type& x)

\param x
    Inserts \c x at the back of the queue.

\post
    If \c full(), the front item of the queue will be lost and the queue will remain full.
Otherwise, \c size() will be incremented by \c 1.
*/

/*!
\fn void adobe::circular_queue::pop_front()

The element at the front of the queue is removed. The element is not destructed and may be returned
with \c putback().

\pre
    \c empty() is \false.

\post
    \c size() will be decremented by \c 1.
*/

/*!
\fn void adobe::circular_queue::putback()

The last element popped from the front of the queue is returned to the front of the queue.
\pre
    Result undefined if putback() is called more times than pop_front().
\pre
    Result is undefined if \c full().
\post
    \c size() will be incremented by \c 1 and \c front() will return previous front.

\code
circular_queue<int> queue;

queue.push_back(10);
queue.push_back(20);
assert(queue.front() == 10);
queue.pop_front();
assert(queue.front() == 20);
queue.putback();
assert(queue.front() == 10);
\endcode
*/

/*!
\fn bool adobe::operator==(const circular_queue& x, const circular_queue& y)
\relates adobe::circular_queue

\param x first queue to compare
\param y second queue to compare

\complexity
    Linear. \c size() elements are compared (popped elements are not compared).
*/

/*!
\fn bool swap(circular_queue& x, circular_queue& y)
\relates adobe::circular_queue

\param x first queue to swap
\param y second queue to swap

\exception
    Unknown If the elements are swappable without throwing then the circular_queue will be swappable
without throwing. See the requirements for \ref stldoc_Assignable.

\complexity
    Linear. \c size() of larger queue elements are swapped.
*/

/**************************************************************************************************/

#if 1 // REVISIT (fbrereto) : Possible compiler optimization?
#define ADOBE_NOTHROW throw()
#else
#define ADOBE_NOTHROW
#endif

/**************************************************************************************************/

template <typename T>
class circular_queue;

template <typename T>
auto operator==(const circular_queue<T>& x, const circular_queue<T>& y) -> bool;

template <typename T>
void swap(circular_queue<T>&, circular_queue<T>&) noexcept;

/**************************************************************************************************/

/*!
\ingroup other_container

\brief A queue with a fixed capacity which supports putting back elements. Pushing more elements
than there is capacity will pop the least recently pushed elements.

\template_parameters
    - \c T The queue's value type: the type of object that is stored in the queue.

\model_of
    - \ref stldoc_EqualityComparable
    - \ref stldoc_Assignable
    - \ref stldoc_DefaultConstructible

\type_requirements
    \c T is a model of \ref stldoc_Assignable.
*/
template <typename T>
class circular_queue : boost::equality_comparable<circular_queue<T>> {
public:
    using value_type = T;
    using pointer = T*;
    using const_pointer = const T*;
    using reference = T&;
    using const_reference = const T&;
    using size_type = std::size_t;

    circular_queue(std::size_t capacity = 0);

#if !defined(ADOBE_NO_DOCUMENTATION)
    circular_queue(const circular_queue& rhs);

    auto operator=(circular_queue rhs) -> circular_queue&;
#endif // !defined(ADOBE_NO_DOCUMENTATION)

    [[nodiscard]] auto size() const noexcept -> size_type;
    [[nodiscard]] auto max_size() const noexcept -> size_type { return container_m.size(); }
    [[nodiscard]] auto capacity() const noexcept -> size_type { return container_m.size(); }

    [[nodiscard]] auto empty() const noexcept -> bool { return is_empty_m; }
    [[nodiscard]] auto full() const noexcept -> bool { return !is_empty_m && begin_m == end_m; }

    void clear() noexcept {
        begin_m = end_m;
        is_empty_m = true;
    }

    auto front() noexcept -> reference;
    auto front() const noexcept -> const_reference;

    void push_back(T x);

    void pop_front() noexcept;

    void putback() noexcept;

#if !defined(ADOBE_NO_DOCUMENTATION)
private:
    friend inline void swap(circular_queue& x, circular_queue& y) noexcept {
        swap(x.container_m, y.container_m);
        std::swap(x.begin_m, y.begin_m);
        std::swap(x.end_m, y.end_m);
        swap(x.is_empty_m, y.is_empty_m);
    }

    friend auto operator== <>(const circular_queue& x, const circular_queue& y) -> bool;

    using container_t = typename std::vector<value_type>;
    using iterator = typename container_t::iterator;
    using const_iterator = typename container_t::const_iterator;

    /* WARNING (sparent) : Order of members is important to initialization */
    container_t container_m;
    iterator begin_m;
    iterator end_m;
    bool is_empty_m{true};
    /* WARNING (sparent) : Order of members is important to initialization */

    // Note that these ranges assume non-empty.

    using const_range = std::pair<const_iterator, const_iterator>;

    auto first_range() const -> const_range {
        return const_range(begin_m,
                           begin_m < end_m ? const_iterator(end_m) : boost::end(container_m));
    }

    auto second_range() const -> const_range {
        return const_range(begin_m < end_m ? const_iterator(end_m) : boost::begin(container_m),
                           end_m);
    }

#endif // !defined(ADOBE_NO_DOCUMENTATION)
};

/**************************************************************************************************/

template <typename T>
circular_queue<T>::circular_queue(std::size_t capacity) :
    container_m(capacity), begin_m(boost::begin(container_m)), end_m(boost::begin(container_m)) {}

#if !defined(ADOBE_NO_DOCUMENTATION)

/**************************************************************************************************/

template <typename T>
circular_queue<T>::circular_queue(const circular_queue& rhs) :
    container_m(rhs.capacity()), begin_m(boost::begin(container_m)),
    end_m(boost::begin(container_m)), is_empty_m(rhs.is_empty_m) {
    if (is_empty_m) return;

    end_m = std::ranges::copy(boost::begin(rhs.first_range()), boost::end(rhs.first_range()), end_m)
                .out;
    end_m =
        std::ranges::copy(boost::begin(rhs.second_range()), boost::end(rhs.second_range()), end_m)
            .out;
}

/**************************************************************************************************/

template <typename T>
inline auto circular_queue<T>::operator=(circular_queue rhs) -> circular_queue<T>& {
    swap(*this, rhs);
    return *this;
}

#endif // !defined(ADOBE_NO_DOCUMENTATION)
/**************************************************************************************************/

template <typename T>
auto circular_queue<T>::front() noexcept -> typename circular_queue<T>::reference {
    assert(!empty());
    return *begin_m;
}

/**************************************************************************************************/

template <typename T>
auto circular_queue<T>::front() const noexcept -> typename circular_queue<T>::const_reference {
    assert(!empty());
    return *begin_m;
}

/**************************************************************************************************/

template <typename T>
void circular_queue<T>::push_back(T x) {
    *end_m = std::move(x);

    bool was_full(full());

    if (++end_m == boost::end(container_m)) end_m = boost::begin(container_m);
    if (was_full) begin_m = end_m;

    is_empty_m = false;
}

/**************************************************************************************************/

template <typename T>
void circular_queue<T>::pop_front() noexcept {
    assert(!empty());
    if (++begin_m == boost::end(container_m)) begin_m = boost::begin(container_m);
    is_empty_m = begin_m == end_m;
}

/**************************************************************************************************/

template <typename T>
void circular_queue<T>::putback() noexcept {
    assert(!full());
    if (begin_m == boost::begin(container_m)) begin_m = boost::end(container_m);
    --begin_m;
    is_empty_m = false;
}

/**************************************************************************************************/

template <typename T>
auto circular_queue<T>::size() const noexcept -> typename circular_queue<T>::size_type {
    if (begin_m < end_m) return std::distance(begin_m, end_m);

    return is_empty_m ? 0 : capacity() - std::distance(end_m, begin_m);
}

/**************************************************************************************************/

template <typename T>
auto operator==(const circular_queue<T>& x, const circular_queue<T>& y) -> bool {
    /*
        REVISIT (sparent) : I'm trying to move the code towards equality of containers to mean "the
        size is the same and all the parts are the same." By making the segmented iterators part of
        a public begin, end interface this would simply be a generic. "equal_containers()" function.
    */
    using const_range = typename circular_queue<T>::const_range;

    if (x.size() != y.size()) return false;

    std::array<const_range, 2> sequence1 = {x.first_range(), x.second_range()};
    std::array<const_range, 2> sequence2 = {y.first_range(), y.second_range()};

    return equal(make_segmented_range(sequence1), make_segmented_iterator(sequence2));
}

/**************************************************************************************************/

#undef ADOBE_NOTHROW

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif // ADOBE_CIRCULAR_QUEUE_HPP

/**************************************************************************************************/
