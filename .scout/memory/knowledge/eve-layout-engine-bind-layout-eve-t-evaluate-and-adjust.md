---
title: "Eve layout engine: bind_layout, eve_t evaluate and adjust"
entity_type: concept
confidence: 0.65
created: 2026-12-17T17:53:14Z
last_accessed: 2026-12-17T17:53:14Z
last_reinforced: 2026-12-17T17:53:14Z
access_count: 1
sources:
  - "include/adobe/eve_parser.hpp:155-190"
  - "include/adobe/eve_evaluate.hpp:29-33"
  - "include/adobe/eve.hpp:50-84"
  - "include/adobe/eve.hpp:180"
  - "include/adobe/eve.hpp:196-231"
relationships:
  - type: relates_to
    target: "Adam property model pipeline: parse, bind_to_sheet, sheet_t"
  - type: relates_to
    target: "Forest compatibility uses scoped edge values"
tags: ["eve", "layout", "eve-t", "bind-layout", "eve-callback-suite-t", "placeable"]
tier: knowledge
source: inferred
---

# Eve layout engine: bind_layout, eve_t evaluate and adjust

Eve is ASL's layout library. Its pipeline mirrors Adam's: the Eve parser (eve_parser.hpp) reports declarations through `eve_callback_suite_t` (`add_view_proc_m`, `add_cell_proc_m`, `finalize_sheet_proc_m`); `adobe::bind_layout(proc, layout_sheet, evaluator)` (eve_evaluate.hpp) builds that suite so layout cells go into a `sheet_t` and each view is created by the client's `bind_layout_proc_t(parent_position, name, arguments)`, with arguments evaluated by a `virtual_machine_t`. The solver `eve_t` (eve.hpp) holds a forest of view proxies: clients call `add_placeable(parent, layout_attributes, is_container, placeable)` for each view, then `evaluate(options)` to solve minimum size and place items, and `adjust(options, width, height)` to resize. Passing a size smaller than the solved size to either is documented as undefined behavior, so resize must call `evaluate()` first and then `adjust()`. `evaluate_nested` vs `evaluate_flat` picks parent-relative or top-level coordinates.

Aliases / also known as: Eve, layout engine, eve_t, bind_layout, eve_callback_suite_t, layout sheet, placeable
