---
title: "CEL expressions are postfix token arrays evaluated by virtual_machine_t"
entity_type: concept
confidence: 0.70
created: 2026-12-17T17:52:49Z
last_accessed: 2026-12-17T17:55:30Z
last_reinforced: 2026-12-17T17:55:30Z
access_count: 3
sources:
  - "src/expression_parser.cpp:175-193"
  - "src/virtual_machine.cpp:484-498"
  - "include/adobe/virtual_machine.hpp:62-110"
  - "include/adobe/implementation/token.hpp:30-36"
  - "include/adobe/expression_parser.hpp:74-110"
  - "src/virtual_machine.cpp:423"
  - "include/adobe/implementation/token.hpp:30-59"
  - "src/virtual_machine.cpp:655-658"
  - "include/adobe/adam.hpp:509"
  - "tests/adam_smoke/adam_smoke_test.cpp:141-143"
relationships:
  - type: depends_on
    target: "name_t interning, equality, and ordering"
  - type: depends_on
    target: "any_regular_t type promotion and storage"
tags: ["cel", "expression-parser", "virtual-machine", "virtual-machine-t", "vm", "postfix", "rpn", "token", "variable-lookup"]
tier: knowledge
source: inferred
---

# CEL expressions are postfix token arrays evaluated by virtual_machine_t

CEL (the Adam/Eve expression language) is compiled by `adobe::expression_parser` (include/adobe/expression_parser.hpp, src/expression_parser.cpp) into an `array_t` in postfix (RPN) order: operands are pushed, then an operator token, e.g. `a ? b : c` becomes `[a..., b..., c..., .ifelse]` (`ifelse_k`). `virtual_machine_t::evaluate` walks that array: any element that is a `name_t` whose string starts with '.' is dispatched as an operator (after checking `override_operator` hooks); everything else is pushed on the value stack. Operator tokens are `static_name_t` constants like `.add`, `.and`, `.array`, `.ifelse`, `.variable` in implementation/token.hpp.

Consequences for changes: a new operator needs a dotted token, a parser production that emits it after its operands, and an op-table entry in src/virtual_machine.cpp. The VM resolves variables and functions only through client-installed callbacks (`set_variable_lookup`, `set_array_function_lookup`, `set_dictionary_function_lookup`, index lookups); a `.variable` with no lookup installed fails. `sheet_t` does NOT install these itself: clients connect its public `machine_m` with `sheet.machine_m.set_variable_lookup(std::bind(&sheet_t::get, &sheet, _1))` (see adam_smoke and adam_tutorial tests). Expressions are stored, not text: `sheet_t::add_*` and `parse_adam_expression` traffic in these arrays.

Aliases / also known as: CEL, common expression language, expression_parser, virtual_machine_t, VM, token stack, postfix expression, RPN
