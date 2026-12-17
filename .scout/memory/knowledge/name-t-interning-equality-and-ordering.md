---
title: "name_t interning, equality, and ordering"
entity_type: concept
confidence: 0.75
created: 2026-12-17T17:52:31Z
last_accessed: 2026-12-17T17:52:31Z
last_reinforced: 2026-12-17T17:52:31Z
access_count: 1
sources:
  - "include/adobe/name.hpp:36-49"
  - "include/adobe/name.hpp:134-170"
  - "include/adobe/name.hpp:203-205"
  - "include/adobe/name.hpp:219-300"
tags: ["name", "name-t", "static-name-t", "interning", "fast-compare", "_name", "dictionary-key"]
tier: knowledge
source: inferred
---

# name_t interning, equality, and ordering

`adobe::name_t` (include/adobe/name.hpp) is an interned, immutable string used as the key type throughout ASL (dictionary_t keys, Adam cell names, VM operator tokens). Construction maps the string into a process-wide table and stores the unique `const char*`, so:

- `operator==` is pointer equality (O(1)).
- `operator<` is lexicographic `strcmp` (O(N)) — use it when order must be meaningful or reproducible.
- `name_t::fast_compare{}` orders by pointer address: O(1) but NOT lexicographic and not stable across processes/DLLs. It replaced the removed `name_t::fast_sort`; never persist or test against its order.
- `std::hash<name_t>` hashes the pointer, whereas `static_name_t` (created only via the `"foo"_name` literal in `adobe::literals`, which `namespace adobe` already uses) carries a constexpr FNV hash of the string. The two hash values differ by design; only conversion to `name_t` unifies them.

Why it matters: changing key types, sort order, or serialization of names must respect that name ordering and hashing can be process-local. Scope: declarations at HEAD c7d253d; the string table lives in src/name.cpp.

Aliases / also known as: adobe::name_t, name_t, static_name_t, _name literal, interned string, atom, fast_compare
