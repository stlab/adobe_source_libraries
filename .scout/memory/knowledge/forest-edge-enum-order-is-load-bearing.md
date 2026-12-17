---
title: "forest edge enum order is load-bearing"
entity_type: observation
confidence: 0.70
created: 2026-12-17T17:52:31Z
last_accessed: 2026-12-17T17:54:43Z
last_reinforced: 2026-12-17T17:54:43Z
access_count: 2
sources:
  - "include/adobe/forest.hpp:33-38"
  - "include/adobe/forest.hpp:40-82"
  - "include/adobe/eve.hpp:69-71"
  - "include/adobe/eve.hpp:59-60"
tags: ["forest", "fullorder", "leading-edge", "trailing-edge", "eve"]
tier: knowledge
source: inferred
---

# forest edge enum order is load-bearing

`adobe::forest<T>` (include/adobe/forest.hpp) is a hierarchical container whose iterators carry an edge bit: each node is visited on a leading and a trailing edge (fullorder traversal). The enum is `{ forest_trailing_edge, forest_leading_edge }` (0/1) and helpers flip it with `i.edge() ^= 1`. The source note states the order mirrors an old `leading` bool and that some code relies on testing for leading as nonzero — do not reorder or add values without auditing callers.

Eve's view proxy tree is a `forest<implementation::view_proxy_t>` (eve.hpp), so traversal changes affect layout.

Aliases / also known as: adobe::forest, forest_leading_edge, forest_trailing_edge, fullorder iterator, edge iterator
