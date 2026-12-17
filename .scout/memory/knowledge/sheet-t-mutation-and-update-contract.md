---
title: "sheet_t mutation and update contract"
entity_type: observation
confidence: 0.70
created: 2026-12-17T17:53:04Z
last_accessed: 2026-12-17T17:53:04Z
last_reinforced: 2026-12-17T17:53:04Z
access_count: 1
sources:
  - "src/adam.cpp:639-660"
  - "src/adam.cpp:1152-1250"
  - "src/adam.cpp:1095"
  - "src/adam.cpp:704-720"
  - "src/adam.cpp:926"
  - "include/adobe/adam.hpp:297-456"
relationships:
  - type: extends
    target: "Adam property model pipeline: parse, bind_to_sheet, sheet_t"
tags: ["adam", "sheet-t", "update", "set", "monitor", "invariant", "reentrancy", "property-model"]
tier: knowledge
source: inferred
---

# sheet_t mutation and update contract

`adobe::sheet_t` (adam.hpp; impl src/adam.cpp `sheet_t::implementation_t`) contract details that are easy to break:

- `set(name, value)` only accepts existing input cells (else `std::logic_error`), bumps a global priority counter, and marks the cell's init dirty; it does not recompute. Results appear only after `update()`. `touch()` raises priority without changing the value, which steers which cells a relation derives.
- In debug builds, calling `set()` during `update()` asserts (`check_update_reentrancy_m` / `check_reentrancy`). Monitor callbacks fire from inside `update()`, so they must not call `set()` synchronously.
- `update()` order: evaluate relation conditionals (a false conditional retires that relation), run `flow()` to pick which cells each relation derives by priority (throws "over constrained." when it cannot), compute output/interface/invariant cells, copy linked interface outputs back to their inputs, then compute a `poison` bitset from false invariants via each cell's contributing set and notify monitors (`monitor_value`, `monitor_contributing`, `monitor_enabled`, `monitor_invariant_dependent`), which return `boost::signals2` connections the client must manage.
- Defining a duplicate cell name throws `stream_error_t` (with parse position) for parsed cells or `std::logic_error` for value-based overloads; monitoring a nonexistent cell throws `std::logic_error`.

Aliases / also known as: sheet_t, Adam sheet, property model engine, update, flow, relation solver, invariant poison
