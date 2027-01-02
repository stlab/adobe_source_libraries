/*
    Copyright 2013 Adobe
    Distributed under the Boost Software License, Version 1.0.
    (See accompanying file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
*/
/**************************************************************************************************/

#ifndef ADOBE_CLOSED_HASH_HPP
#define ADOBE_CLOSED_HASH_HPP

/**************************************************************************************************/

#include <adobe/config.hpp>
#include <adobe/implementation/algorithm_ranges.hpp>
#include <array>
#include <boost/range.hpp>

#include <adobe/closed_hash_fwd.hpp>

#include <climits>
#include <cstddef>
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <utility>

#include <boost/compressed_pair.hpp>
#include <boost/iterator/iterator_adaptor.hpp>
#include <boost/iterator/iterator_facade.hpp>
#include <boost/next_prior.hpp>
#include <boost/operators.hpp>

#include <adobe/algorithm/lower_bound.hpp>
#include <adobe/conversion.hpp>
#include <adobe/empty.hpp>
#include <adobe/functional.hpp>
#include <adobe/iterator/set_next.hpp>
#include <adobe/memory.hpp>
#include <adobe/type_traits.hpp>
#include <adobe/utility.hpp>

#include <adobe/implementation/swap.hpp>

/**************************************************************************************************/

namespace adobe {

/**************************************************************************************************/

namespace implementation {

/**************************************************************************************************/

template <typename T, typename V> // V is value_type(T) const qualified
class closed_hash_iterator : public boost::iterator_facade<closed_hash_iterator<T, V>,
                                                           V,
                                                           std::bidirectional_iterator_tag> {
    using inherited_t =
        boost::iterator_facade<closed_hash_iterator<T, V>, V, std::bidirectional_iterator_tag>;

    using node_t = typename T::node_t;

public:
    using reference = typename inherited_t::reference;
    using difference_type = typename inherited_t::difference_type;
    using value_type = typename inherited_t::value_type;

    closed_hash_iterator() : node_m(nullptr) {}

    template <typename O>
    closed_hash_iterator(const closed_hash_iterator<T, O>& x) : node_m(x.node_m) {}

public:
    /*
        REVISIT (sparent@adobe.com) : node_m should be private but
        "gcc version 4.0.1 (Apple Inc. build 5465)" doesn't like it.
    */

    node_t* node_m;

private:
    [[nodiscard]] auto dereference() const -> reference { return node_m->value_m; }
    void increment() { node_m = node_m->next(); }
    void decrement() { node_m = node_m->prior(); }

    template <typename O>
    [[nodiscard]] [[nodiscard]] [[nodiscard]] [[nodiscard]] auto equal(
        const closed_hash_iterator<T, O>& y) const -> bool {
        return node_m == y.node_m;
    }

    [[nodiscard]] auto state() const -> std::size_t { return node_m->state(); }
    void set_state(std::size_t x) { return node_m->set_state(x); }

    explicit closed_hash_iterator(node_t* node) : node_m(node) {}

    friend class version_1::closed_hash_set<value_type,
                                            typename T::key_transform,
                                            typename T::hasher,
                                            typename T::key_equal,
                                            typename T::allocator_type>;
    friend class boost::iterator_core_access;
    friend struct unsafe::set_next_fn<closed_hash_iterator>;
};

/**************************************************************************************************/

} // namespace implementation

/**************************************************************************************************/

namespace unsafe {

template <typename T, typename V>
struct set_next_fn<implementation::closed_hash_iterator<T, V>> {
    using iterator = typename implementation::closed_hash_iterator<T, V>;

    void operator()(iterator x, iterator y) const { set_next(*x.node_m, *y.node_m); }
};

} // namespace unsafe

/**************************************************************************************************/

#ifndef ADOBE_NO_DOCUMENTATION

inline namespace version_1 {

#endif

/**************************************************************************************************/

/*!

\brief A hash based associative container.

\par
A \c closed_hash_set is a hash based associative container, similar to a hash_set.


\model_of
    - \ref concept_regular_type
    -
[UniqueHashedAssociativeContainer](https://www.boost.org/sgi/stl/UniqueHashedAssociativeContainer.html)

\todo
    - re-order parameters so key_function is after comparison - to be consistent with
lower_bound.

*/

template <typename T, typename KeyTransform, typename Hash, typename Pred, typename A>
class closed_hash_set
    : boost::equality_comparable<closed_hash_set<T, KeyTransform, Hash, Pred, A>,
                                 closed_hash_set<T, KeyTransform, Hash, Pred, A>,
                                 empty_base<closed_hash_set<T, KeyTransform, Hash, Pred, A>>> {
public:
    using key_transform = KeyTransform;

    using key_type = std::remove_reference_t<adobe::invoke_result_t<KeyTransform, T>>;

    using value_type = T;
    using hasher = Hash;
    using key_equal = Pred;
    using allocator_type = A;
    using pointer = value_type*;
    using const_pointer = const value_type*;
    using reference = value_type&;
    using const_reference = const value_type&;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;

    friend class implementation::closed_hash_iterator<closed_hash_set, value_type>;
    friend class implementation::closed_hash_iterator<closed_hash_set, const value_type>;

    using iterator = implementation::closed_hash_iterator<closed_hash_set, value_type>;
    using const_iterator = implementation::closed_hash_iterator<closed_hash_set, const value_type>;

    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;

private:
    static constexpr std::size_t state_free = 0;
    static constexpr std::size_t state_home = 1;
    static constexpr std::size_t state_misplaced = 2;

    template <typename U> // U is derived node
    struct list_node_base {
        list_node_base() {
            next_m = static_cast<U*>(this);
            prior_m = static_cast<U*>(this);
        }

        auto address() -> U* { return static_cast<U*>(this); }
        [[nodiscard]] auto address() const -> const U* { return static_cast<const U*>(this); }

        operator U&() { return *static_cast<U*>(this); }
        operator const U&() const { return *static_cast<const U*>(this); }

        friend inline void set_next(U& x, U& y) {
            // Preserve the pointer's packed state bits.
            // NOLINTNEXTLINE(performance-no-int-to-ptr)
            x.next_m = reinterpret_cast<U*>(std::uintptr_t(&y) | std::uintptr_t(x.state()));
            y.prior_m = &x;
        }

        friend inline void set_next_raw(U& x, U& y) {
            x.next_m = &y;
            y.prior_m = &x;
        }

        [[nodiscard]] auto state() const -> std::size_t {
            return static_cast<std::size_t>(reinterpret_cast<std::uintptr_t>(next_m) & 0x03U);
        }
        void set_state(std::size_t x) {
            assert(x < 0x04UL);
            // Preserve the pointer's packed state bits.
            // NOLINTNEXTLINE(performance-no-int-to-ptr)
            next_m = reinterpret_cast<U*>(std::uintptr_t(next()) | (x));
        }

        [[nodiscard]] auto next() const -> U* {
            // Recover the pointer from its tagged form.
            // NOLINTNEXTLINE(performance-no-int-to-ptr)
            return reinterpret_cast<U*>(reinterpret_cast<std::uintptr_t>(next_m) &
                                        ~static_cast<std::uintptr_t>(0x03UL));
        }
        [[nodiscard]] auto prior() const -> U* { return prior_m; }

    private:
        U* next_m;
        U* prior_m;
    };

    struct node_t : list_node_base<node_t> {
        T value_m;
    };

    using node_base_t = list_node_base<node_t>;

    struct header_t {
        struct compact_header_t {
            boost::compressed_pair<allocator_type, node_base_t> alloc_free_tail_m;
            node_base_t used_tail_m;
            std::size_t capacity_m;
            std::size_t size_m;
        };

        /*
        NOTE (sparent) - the assumption is that the initial items are pointers and that size_t
        is
        either equal to the sizeof a pointer or a lower power of two so this packs tightly.
        */

        static_assert(!(sizeof(A) == sizeof(void*) || sizeof(A) == 0) ||
                      (sizeof(compact_header_t) ==
                       (sizeof(allocator_type) + 2 * sizeof(node_base_t) +
                        2 * sizeof(std::size_t))));

        aligned_storage<compact_header_t> header_m;
        // Trailing storage is allocated with the table.
        // NOLINTNEXTLINE(modernize-avoid-c-arrays)
        node_t storage_m[1];

        auto allocator() -> allocator_type& { return header_m.get().alloc_free_tail_m.first(); }
        [[nodiscard]] auto allocator() const -> const allocator_type& {
            return header_m.get().alloc_free_tail_m.first();
        }
        auto free_tail() -> node_base_t& { return header_m.get().alloc_free_tail_m.second(); }
        [[nodiscard]] auto free_tail() const -> const node_base_t& {
            return header_m.get().alloc_free_tail_m.second();
        }
        auto used_tail() -> node_base_t& { return header_m.get().used_tail_m; }
        [[nodiscard]] auto used_tail() const -> const node_base_t& {
            return header_m.get().used_tail_m;
        }
        auto capacity() -> std::size_t& { return header_m.get().capacity_m; }
        [[nodiscard]] auto capacity() const -> const std::size_t& {
            return header_m.get().capacity_m;
        }
        auto size() -> std::size_t& { return header_m.get().size_m; }
        [[nodiscard]] auto size() const -> const std::size_t& { return header_m.get().size_m; }
    };

    using node_ptr = node_t*;

    using data_t = boost::compressed_pair<
        hasher,
        boost::compressed_pair<key_equal, boost::compressed_pair<key_transform, header_t*>>>;

    data_t data_m;

    using header_pointer = header_t*;

    [[nodiscard]] auto header() const -> const header_pointer& {
        return data_m.second().second().second();
    }
    auto header() -> header_pointer& { return data_m.second().second().second(); }

public:
    // construct/destroy/copy

    closed_hash_set() { header() = nullptr; }

    explicit closed_hash_set(size_type n) {
        header() = nullptr;
        allocate(allocator_type(), n);
    }

    closed_hash_set(size_type n,
                    const hasher& hf,
                    const key_equal& eq = key_equal(),
                    const key_transform& kf = key_transform(),
                    const allocator_type& a = allocator_type()) {
        header() = nullptr;
        data_m.first() = hf;
        data_m.second().first() = eq;
        data_m.second().second().first() = kf;
        allocate(a, n);
    }

    template <typename I> // I models InputIterator
    closed_hash_set(I f, I l) {
        header() = nullptr;
        insert(f, l);
    }

    closed_hash_set(std::initializer_list<value_type> init) {
        header() = nullptr;
        insert(init.begin(), init.end());
    }

    template <typename I> // I models InputIterator
    closed_hash_set(I f,
                    I l,
                    size_type n,
                    const hasher& hf = hasher(),
                    const key_equal& eq = key_equal(),
                    const key_transform& kf = key_transform(),
                    const allocator_type& a = allocator_type()) {
        header() = nullptr;
        data_m.first() = hf;
        data_m.second().first() = eq;
        data_m.second().second().first() = kf;
        allocate(a, n);
        insert(f, l);
    }

    closed_hash_set(const closed_hash_set& x) : data_m(x.data_m) {
        header() = nullptr;
        allocate(x.get_allocator(), x.size());
        insert(x.begin(), x.end());
    }
    auto operator=(closed_hash_set x) -> closed_hash_set& {
        swap(x, *this);
        return *this;
    }

    [[nodiscard]] auto get_allocator() const -> allocator_type {
        return header() ? header()->allocator() : allocator_type();
    }

    closed_hash_set(closed_hash_set&& x) noexcept : data_m(x.data_m) { x.header() = nullptr; }

    // size and capacity

    [[nodiscard]] auto size() const -> size_type { return header() ? header()->size() : 0; }
    [[nodiscard]] auto max_size() const -> size_type {
        return static_cast<size_type>(-1) / sizeof(node_t);
    }
    [[nodiscard]] auto empty() const -> bool { return size() == 0; }
    [[nodiscard]] auto capacity() const -> size_type { return header() ? capacity_() : 0; }

    void reserve(size_type n) {
        if (n <= capacity()) return;

        if (!header())
            allocate(allocator_type(), n);
        else {
            closed_hash_set tmp(n, hash_function(), key_eq(), key_function(), get_allocator());
            tmp.move_insert(begin(), end());
            swap(*this, tmp);
        }
    }

    [[nodiscard]] auto key_function() const -> key_transform {
        return data_m.second().second().first();
    }
    [[nodiscard]] auto hash_function() const -> hasher { return data_m.first(); }
    [[nodiscard]] auto key_eq() const -> key_equal { return data_m.second().first(); }

    auto begin() -> iterator { return iterator(header() ? header()->used_tail().next() : nullptr); }
    auto end() -> iterator {
        return iterator(header() ? header()->used_tail().address() : nullptr);
    }

    [[nodiscard]] auto begin() const -> const_iterator {
        return iterator(header() ? header()->used_tail().next() : nullptr);
    }
    [[nodiscard]] auto end() const -> const_iterator {
        return iterator(header() ? const_cast<node_t*>(header()->used_tail().address()) : nullptr);
    }

    auto rbegin() -> reverse_iterator { return reverse_iterator(end()); }
    auto rend() -> reverse_iterator { return reverse_iterator(begin()); }

    [[nodiscard]] auto rbegin() const -> const_reverse_iterator {
        return const_reverse_iterator(end());
    }
    [[nodiscard]] auto rend() const -> const_reverse_iterator {
        return const_reverse_iterator(begin());
    }

    auto erase(iterator location) -> iterator {
        iterator next(boost::next(location));
        iterator result = next;

        if ((location.state() == state_home) && (next != end()) &&
            (next.state() == state_misplaced)) {
            swap(*next, *location);
            result = location;
            location = next;
        }

        stlab::unsafe::skip_node(location);
        erase_raw(location);

        --header()->size();

        return result;
    }

    auto erase(const key_type& key) -> std::size_t {
        iterator node(find(key));
        if (node == end()) return 0;
        erase(node);
        return 1;
    }

    void clear() {
        for (iterator first(begin()), last(end()); first != last; first = erase(first))
            ;
    }

    [[nodiscard]] auto find(const key_type& key) const -> const_iterator {
        return find(key, hash_function()(key));
    }

    [[nodiscard]] auto find(const key_type& key, std::size_t hash) const -> const_iterator {
        return adobe::remove_const(*this).find(key, hash);
    }

    auto find(const key_type& key) -> iterator { return find(key, hash_function()(key)); }

    auto find(const key_type& key, std::size_t hash) -> iterator {
        if (!header()) return iterator(nullptr);

        iterator node = bucket_(hash);
        iterator last = end_();

        if (node.state() != state_home) return last;

        return find(node, last, key);
    }

    [[nodiscard]] auto equal_range(const key_type& key) const
        -> std::pair<const_iterator, const_iterator> {
        return equal_range(key, hash_function()(key));
    }

    [[nodiscard]] auto equal_range(const key_type& key, size_t hash) const
        -> std::pair<const_iterator, const_iterator> {
        const_iterator result = find(key, hash);
        if (result == end()) return std::make_pair(result, result);
        return std::make_pair(result, boost::next(result));
    }

    auto equal_range(const key_type& key) -> std::pair<iterator, iterator> {
        return equal_range(key, hash_function()(key));
    }

    auto equal_range(const key_type& key, std::size_t hash) -> std::pair<iterator, iterator> {
        iterator result = find(key, hash);
        if (result == end()) return std::make_pair(result, result);
        return std::make_pair(result, boost::next(result));
    }

    [[nodiscard]] auto count(const key_type& key) const -> std::size_t {
        return count(key, hash_function()(key));
    }
    [[nodiscard]] auto count(const key_type& key, std::size_t hash) const -> std::size_t {
        return std::size_t(find(key, hash) != end());
    }

    template <typename I> // I models InputIterator
    void insert(I first, I last) {
        while (first != last) {
            insert(*first);
            ++first;
        }
    }

    template <typename I> // I models ForwardIterator
    void move_insert(I first, I last) {
        while (first != last) {
            insert(std::move(*first));
            ++first;
        }
    }

    auto insert(value_type x) -> std::pair<iterator, bool> {
        return insert(x, hash_function()(key_function()(x)));
    }

    /*
        NOTE (sparent): If there is not enough space for one element we will reserve the space
        prior to attempting the insert even if the item is already in the hash table. Without
        recalculating the bucket (a potentially expensive operation) there is no other solution.
    */

    auto insert(value_type x, std::size_t hash) -> std::pair<iterator, bool> {
        if (capacity() == size()) reserve(size() ? 2 * size() : 3);

        iterator node = bucket_(hash);

        switch (node.state()) {
            case state_home: {
                iterator found = find(node, end_(), key_function()(x));
                if (found != end()) {
                    return std::make_pair(found, false);
                }

                iterator free(begin_free());
                insert_raw(free, std::move(x), state_misplaced);
                stlab::unsafe::splice_node_range(node, free, free);
                node = free;
            } break;
            case state_misplaced: {
                iterator free(begin_free());
                insert_raw(free, std::move(*node), state_misplaced);

                stlab::unsafe::set_next(boost::prior(node), free);
                stlab::unsafe::set_next(free, boost::next(node));

                erase_raw(node);
            }
            // fall through
            default: // state_free
            {
                insert_raw(node, std::move(x), state_home);
                stlab::unsafe::splice_node_range(end(), node, node);
            }
        }
        header()->size() += 1;
        return std::make_pair(node, true);
    }

    auto insert(iterator, value_type x) -> iterator { return insert(std::move(x)).first; }

    ~closed_hash_set() {
        if (header()) {
            for (iterator first(begin()), last(end()); first != last; ++first)
                destroy(&*first);
            raw_allocator alloc(get_allocator());
            alloc.deallocate(reinterpret_cast<char*>(header()), 0);
        }
    }

    // User functors can throw when their state is copied during swapping.
    // NOLINTNEXTLINE(bugprone-exception-escape)
    friend void swap(closed_hash_set& x,
                     closed_hash_set& y) noexcept(noexcept(std::swap(x.data_m, y.data_m))) {
        std::swap(x.data_m, y.data_m);
    }

    friend auto operator==(const closed_hash_set& x, const closed_hash_set& y) -> bool {
        if (x.size() != y.size()) return false;
        for (const_iterator first(x.begin()), last(x.end()); first != last; ++first) {
            const_iterator iter(y.find(y.key_function()(*first)));
            if (iter == y.end() || !(*first == *iter)) return false;
        }
        return true;
    }

private:
    using raw_allocator = typename allocator_type::template rebind<char>::other;

    void allocate(const allocator_type& a, size_type n) {
        // table of primes such that p[n + 1] = next_prime(2 * p[n])

        static const auto prime_table = std::to_array<std::size_t>(
            {3UL,        7UL,         17UL,        37UL,        79UL,         163UL,
             331UL,      673UL,       1361UL,      2729UL,      5471UL,       10949UL,
             21911UL,    43853UL,     87719UL,     175447UL,    350899UL,     701819UL,
             1403641UL,  2807303UL,   5614657UL,   11229331UL,  22458671UL,   44917381UL,
             89834777UL, 179669557UL, 359339171UL, 718678369UL, 1437356741UL, 2874713497UL,
             ULONG_MAX});

        assert(!header() && "WARNING (sparent@adobe.com) : About to write over allocated header.");

        if (n == 0 && a == allocator_type()) return;

        n = *adobe::implementation::algorithm_ranges::lower_bound(boost::begin(prime_table),
                                                                  boost::end(prime_table), n);

        raw_allocator alloc(a);

        header() = reinterpret_cast<header_t*>(
            alloc.allocate(sizeof(header_t) - sizeof(node_t) + sizeof(node_t) * n));
        header()->capacity() = n;
        header()->size() = 0;
        adobe::construct_at(&header()->free_tail());
        adobe::construct_at(&header()->used_tail());
        adobe::construct_at(&header()->allocator(), a);

        node_t* prior = header()->free_tail().address();
        for (node_ptr first(&header()->storage_m[0]), last(&header()->storage_m[0] + n);
             first != last; ++first) {
            set_next_raw(*prior, *first);
            prior = first;
            // first->set_state(state_free);
        }
        set_next_raw(*prior, header()->free_tail());
    }

    // precondition: header() != NULL
    auto end_() -> iterator { return iterator(header()->used_tail().address()); }

    // precondition: header() != NULL
    [[nodiscard]] auto capacity_() const -> size_type { return header()->capacity(); }

    // precondition: header() != NULL
    auto bucket_(std::size_t hash) -> iterator {
        return iterator(&header()->storage_m[0] + hash % capacity_());
    }

    // preconditino: [f, l) is not empty
    auto find(iterator f, iterator l, const key_type& key) -> iterator {
        do {
            if (key_eq()(key, key_function()(*f))) return f;
            ++f;
        } while ((f != l) && (f.state() != state_home));

        return l;
    }

    // location points to a free node
    static void insert_raw(iterator location, value_type x, std::size_t state) {
        adobe::construct_at<value_type>(&*location, std::move(x));
        location.set_state(state);
        stlab::unsafe::skip_node(location);
    }

    // location points to a used but detatched node
    void erase_raw(iterator location) {
        destroy(&*location);
        location.set_state(state_free);
        stlab::unsafe::splice_node_range(end_free(), location, location);
    }

    auto begin_free() -> iterator {
        return iterator(header() ? header()->free_tail().next() : nullptr);
    }
    auto end_free() -> iterator {
        return iterator(header() ? header()->free_tail().address() : nullptr);
    }
};

/**************************************************************************************************/

/*!
\brief A hash based associative container.

\par
A \c closed_hash_map is a hash based associative container, it is an adapted \c closed_hash_set
where value_type is \c adobe::pair<Key, T> and the KeyTransform returns the first element of the
pair.

\model_of
    - \ref concept_regular_type
    -
[UniqueHashedAssociativeContainer](https://www.boost.org/sgi/stl/UniqueHashedAssociativeContainer.html)


*/

template <typename Key, typename T, typename Hash, typename Pred, typename A>
class closed_hash_map : public closed_hash_set<std::pair<Key, T>, get_element<0>, Hash, Pred, A> {
    using set_type = closed_hash_set<std::pair<Key, T>, get_element<0>, Hash, Pred, A>;

public:
    using mapped_type = T;

    closed_hash_map() = default;

    template <typename I> // I models InputIterator
    closed_hash_map(I f, I l) : set_type(f, l) {}

    closed_hash_map(std::initializer_list<typename set_type::value_type> init) : set_type(init) {}

    closed_hash_map(const closed_hash_map& x) : set_type(x) {}
    closed_hash_map(closed_hash_map&& x) noexcept : set_type(std::move(x)) {}
    auto operator=(closed_hash_map x) -> closed_hash_map& {
        swap(x, *this);
        return *this;
    }

    // Preserve the underlying set's exception contract.
    // NOLINTNEXTLINE(bugprone-exception-escape)
    friend void swap(closed_hash_map& x,
                     closed_hash_map& y) noexcept(noexcept(swap(static_cast<set_type&>(x),
                                                                static_cast<set_type&>(y)))) {
        swap(static_cast<set_type&>(x), static_cast<set_type&>(y));
    }

    friend auto operator==(const closed_hash_map& x, const closed_hash_map& y) -> bool {
        return static_cast<const set_type&>(x) == static_cast<const set_type&>(y);
    }

    /*
        NOTE (sparent) : Can't use boost::equality_comparable without introducing extra base
       class
        overhead.
    */

    friend auto operator!=(const closed_hash_map& x, const closed_hash_map& y) -> bool {
        return !(x == y);
    }

#ifndef ADOBE_CLOSED_HASH_MAP_INDEX
#define ADOBE_CLOSED_HASH_MAP_INDEX 1
#endif

#if ADOBE_CLOSED_HASH_MAP_INDEX

    auto operator[](const Key& x) -> mapped_type& {
        typename set_type::iterator i = this->find(x);
        if (i == this->end()) {
            return this->insert(std::make_pair(x, mapped_type())).first->second;
        }
        return i->second;
    }

#endif
};

/**************************************************************************************************/

static_assert(sizeof(closed_hash_set<int>) == sizeof(void*));

#ifndef ADOBE_NO_DOCUMENTATION

} // namespace version_1

#endif

/**************************************************************************************************/

} // namespace adobe

/**************************************************************************************************/

#endif

/**************************************************************************************************/
