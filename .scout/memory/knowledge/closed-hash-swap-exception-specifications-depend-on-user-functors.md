---
title: "Closed hash swap exception specifications depend on user functors"
entity_type: pattern
confidence: 0.99
created: 2026-12-30T10:31:52Z
last_accessed: 2026-12-30T10:31:52Z
last_reinforced: 2026-12-30T10:31:52Z
access_count: 1
sources:
  - "include/adobe/closed_hash.hpp:569-574"
  - "include/adobe/closed_hash.hpp:708-714"
  - "tests/closed_hash_test.cpp:26-59"
tags: ["closed-hash", "noexcept", "swap", "user-functors"]
tier: knowledge
---

# Closed hash swap exception specifications depend on user functors

Do not mark `closed_hash_set` or `closed_hash_map` swap unconditionally `noexcept`. Set swap delegates to `std::swap(data_m)`, which can copy user functor state and throw. Its exception specification must reflect that exact operation. Map swap must inherit the underlying set swap's exception specification. Adding unconditional `noexcept` to satisfy analyzer diagnostics can turn a valid user-hasher copy exception into termination; retain the narrowly explained analyzer annotations instead.

Implementation: `include/adobe/closed_hash.hpp:569-574` and `include/adobe/closed_hash.hpp:708-714`. Regression: `tests/closed_hash_test.cpp:26-59` uses a throwing-copy hasher, checks both containers' nothrow-swappable traits, and verifies exception propagation and retained contents.
