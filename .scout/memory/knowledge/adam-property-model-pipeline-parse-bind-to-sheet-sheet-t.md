---
title: "Adam property model pipeline: parse, bind_to_sheet, sheet_t"
entity_type: pattern
confidence: 0.70
created: 2026-12-17T17:52:49Z
last_accessed: 2026-12-17T17:55:30Z
last_reinforced: 2026-12-17T17:55:30Z
access_count: 2
sources:
  - "include/adobe/adam_parser.hpp:131-179"
  - "src/adam_evaluate.cpp:26-43"
  - "src/adam_evaluate.cpp:88-110"
  - "include/adobe/adam_evaluate.hpp:30-31"
  - "include/adobe/adam.hpp:55"
  - "tests/CMakeLists.txt:29-35"
  - "include/adobe/adam.hpp:509"
relationships:
  - type: depends_on
    target: "CEL expressions are postfix token arrays evaluated by virtual_machine_t"
tags: ["adam", "property-model", "sheet-t", "bind-to-sheet", "adam-parser", "callback-suite"]
tier: knowledge
source: inferred
---

# Adam property model pipeline: parse, bind_to_sheet, sheet_t

Adam property models flow through three layers:

1. `adobe::parse(std::istream&, line_position_t, adam_callback_suite_t)` (adam_parser.hpp) parses Adam source and reports each declaration via callbacks: `add_cell_proc_m` (cell_type_t input/output/constant/logic/invariant), `add_relation_proc_m`, `add_interface_proc_m`, `add_external_proc_m`. Expressions arrive as CEL token arrays.
2. `adobe::bind_to_sheet(sheet_t&[, external_model_t&])` (adam_evaluate.hpp, src/adam_evaluate.cpp) builds that callback suite, switching on cell type to call `sheet.add_input/add_output/add_constant/add_logic/add_invariant`, and `sheet.add_relation`/`add_interface`. The two-arg overload adds `external_model_t` cells.
3. `sheet_t` (adam.hpp, src/adam.cpp, pimpl `implementation_t`) owns the cells and solves them using its public `virtual_machine_t machine_m`, whose variable lookup the client must connect to `sheet_t::get`.

So: to add a new Adam declaration kind you must touch the parser callback suite, the binder, and the sheet. Clients needing other targets (e.g. tests' queryable_sheet in tests/property_model_eval) can supply their own callback suite instead of `bind_to_sheet`.

Aliases / also known as: Adam, property model, sheet, adam_callback_suite_t, bind_to_sheet, adam parser, property model library
