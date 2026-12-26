---
title: "forest edge enum order is load-bearing"
entity_type: decision
confidence: 1.00
created: 2026-12-17T17:52:31Z
last_accessed: 2026-12-21T06:34:54Z
last_reinforced: 2026-12-21T06:34:54Z
access_count: 4
sources:
  - "include/adobe/forest.hpp:33-38"
  - "include/adobe/forest.hpp:40-82"
  - "include/adobe/eve.hpp:69-71"
  - "include/adobe/eve.hpp:59-60"
  - "include/adobe/forest.hpp:15-21"
  - "include/adobe/forest.hpp:35-38"
  - "include/adobe/eve.hpp:57-60"
  - "tests/forest_test.cpp:32-42"
tags: ["forest", "fullorder", "leading-edge", "trailing-edge", "eve"]
tier: knowledge
source: inferred
---

# forest edge enum order is load-bearing

`adobe::forest` and its edge names are compatibility imports from STLab; the edge type is the scoped `stlab::forest_edge`, not the former integer edge type. Do not rely on implicit integer or Boolean conversions when maintaining Adobe forest callers. Fullorder traversal visits each node on its leading and trailing edges.

Eve's view proxy tree is a `forest<implementation::view_proxy_t>`, so forest traversal changes affect layout. Preserve the edge semantics when changing traversal or adapting legacy callers.

Sources: `include/adobe/forest.hpp:15-21`, `include/adobe/forest.hpp:35-38`, `include/adobe/eve.hpp:57-60`, `tests/forest_test.cpp:32-42`.
