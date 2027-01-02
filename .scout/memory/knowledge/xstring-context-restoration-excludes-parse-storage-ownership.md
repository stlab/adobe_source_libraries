---
title: "xstring context restoration excludes parse-storage ownership"
entity_type: pattern
confidence: 0.99
created: 2026-12-30T10:31:46Z
last_accessed: 2026-12-30T10:31:46Z
last_reinforced: 2026-12-30T10:31:46Z
access_count: 1
sources:
  - "include/adobe/xstring.hpp:107-139"
  - "include/adobe/xstring.hpp:290-310"
  - "include/adobe/xstring.hpp:341-343"
  - "tests/xml_parser_test.cpp:28-60"
tags: ["xstring", "ownership", "exception-safety", "context-restoration"]
tier: knowledge
---

# xstring context restoration excludes parse-storage ownership

`xstring_context_t` saves logical context in `back_frame_m` and restores it during destruction. Keep restoration nonthrowing: move the saved parse metadata, attributes, glossary, callback, and predicate rather than copying callbacks or containers. `context_frame_t` copy and move assignment deliberately do not transfer `slurp_m` or `pool_m`; these are parse-storage ownership, not saved logical context. A defaulted whole-object move assignment would break this distinction. The destructor's `top_frame()` access uses the thread-local frame already initialized during construction.

Evidence: `include/adobe/xstring.hpp:107-139`, `include/adobe/xstring.hpp:290-310`, `include/adobe/xstring.hpp:341-343`. Regression: `tests/xml_parser_test.cpp:28-60` injects callback-copy failure during nested restoration and verifies the outer handler survives. Use attribute-only context constructors when testing handler restoration; parse-range constructors also set owned parse storage.
