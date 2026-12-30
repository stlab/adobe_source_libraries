---
title: "Forest compatibility preserves direct Adobe node-link hooks"
entity_type: decision
confidence: 1.00
created: 2026-12-21T06:16:28Z
last_accessed: 2026-12-21T06:16:28Z
last_reinforced: 2026-12-21T06:16:28Z
access_count: 1
sources:
  - "include/adobe/forest.hpp:47-65"
  - "include/adobe/iterator/set_next.hpp:48-53"
  - "tests/forest_test.cpp:107-161"
tags: []
tier: knowledge
---

# Forest compatibility preserves direct Adobe node-link hooks

Preserve the Adobe `unsafe::set_next_fn` specializations for callers that name them directly. For native Forest iterators and their child iterators, both `adobe::unsafe::set_next` and `stlab::unsafe::set_next` select STLab's hooks instead. The compatibility tests call each Adobe specialization directly to cover fullorder relinking and sibling relinking without detaching descendants.

Sources: `include/adobe/forest.hpp:47-65`, `include/adobe/iterator/set_next.hpp:48-53`, `tests/forest_test.cpp:107-161`.
