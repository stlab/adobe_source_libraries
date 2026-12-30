---
title: "Forest compatibility requires Adobe node-link customizations"
entity_type: decision
confidence: 1.00
created: 2026-12-21T06:16:28Z
last_accessed: 2026-12-21T06:16:28Z
last_reinforced: 2026-12-21T06:16:28Z
access_count: 1
sources:
  - "include/adobe/forest.hpp:14-23"
  - "include/adobe/forest.hpp:47-63"
  - "tests/forest_test.cpp:107-160"
tags: []
tier: knowledge
---

# Forest compatibility requires Adobe node-link customizations

The forest compatibility layer imports STLab forest names into `adobe`, but Adobe's `unsafe::set_next_fn` is a separate customization mechanism. Preserve the forest-iterator bridge to `stlab::unsafe::set_next` and the child-iterator specialization that calls Adobe's customization on the pivoted base; otherwise existing Adobe node algorithms cannot link forest iterators. The compatibility tests exercise both cases. Forest edge values now use the scoped `stlab::forest_edge` rather than the historical integer type.

Sources: `include/adobe/forest.hpp:14-23`, `include/adobe/forest.hpp:47-63`, `tests/forest_test.cpp:107-160`.
