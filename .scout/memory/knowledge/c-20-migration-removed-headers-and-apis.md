---
title: "C++20 migration: removed headers and APIs"
entity_type: decision
confidence: 0.75
created: 2026-12-17T17:54:21Z
last_accessed: 2026-12-17T17:54:43Z
last_reinforced: 2026-12-17T17:54:43Z
access_count: 2
sources:
  - "readme.md:42-72"
  - "docs/superpowers/plans/2026-12-09-cpp-library-layout.md:1"
relationships:
  - type: relates_to
    target: "name_t interning, equality, and ordering"
  - type: relates_to
    target: "CMake build: cpp-library client with globbed sources and generated config.hpp"
tags: ["migration", "cpp20", "removed-apis", "doctest", "include-layout", "enum-ops", "clamp"]
tier: knowledge
source: inferred
---

# C++20 migration: removed headers and APIs

The C++20/cpp-library release (merged through PR #160) requires C++20, moved public headers from the checkout's `adobe/` to `include/adobe/` (include spellings unchanged), switched tests from Boost.Test to doctest, and REMOVED several APIs. Before reintroducing or searching for them, use the readme's "Migrating to C++20" table: e.g. `adobe::function` -> `std::function`; `<adobe/enum_ops.hpp>` macros -> `<stlab/enum_ops.hpp>` customization (`stlab_enable_bitmask_enum`/`stlab_enable_arithmetic_enum`); `pin(min,x,max)` -> `clamp(x,min,max)`; `adobe::element` -> `std::tuple_element`; `construct` -> `construct_at`; `name_t::fast_sort` -> `name_t::fast_compare{}`; `format_stream_error` now takes only the error. `<adobe/thread_id.hpp>`, `<adobe/sheet.hpp>`, and `ADOBE_IS_DEPRECATED_ERROR` are gone without replacement. Design history for the migration is in docs/superpowers/plans/.

Aliases / also known as: C++20 migration, removed APIs, migration table, pin, fast_sort, adobe::function, enum_ops
