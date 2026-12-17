---
title: "Architecture Overview"
entity_type: concept
confidence: 0.70
created: 2026-12-17T17:55:43Z
last_accessed: 2026-12-17T17:55:43Z
last_reinforced: 2026-12-17T17:55:43Z
access_count: 1
sources:
  - "readme.md:1-24"
  - "CMakeLists.txt:22-29"
  - "CMakeLists.txt:78-93"
  - "include/adobe/adam.hpp:55"
  - "include/adobe/eve.hpp:50"
  - "include/adobe/virtual_machine.hpp:62"
  - "include/adobe/name.hpp:219"
  - "include/adobe/any_regular.hpp:356"
relationships:
  - type: relates_to
    target: "name_t interning, equality, and ordering"
  - type: relates_to
    target: "any_regular_t type promotion and storage"
  - type: relates_to
    target: "CEL expressions are postfix token arrays evaluated by virtual_machine_t"
  - type: relates_to
    target: "Adam property model pipeline: parse, bind_to_sheet, sheet_t"
  - type: relates_to
    target: "Eve layout engine: bind_layout, eve_t evaluate and adjust"
  - type: relates_to
    target: "CMake build: cpp-library client with globbed sources and generated config.hpp"
  - type: relates_to
    target: "C++20 migration: removed headers and APIs"
tags: ["architecture", "overview", "asl", "adobe-source-libraries", "adam", "eve", "cel"]
tier: knowledge
source: inferred
---

# Architecture Overview

Adobe Source Libraries (ASL) is a C++20 library built as a single CMake target `asl` (`adobe::asl`) on the stlab/cpp-library toolkit. Layout at HEAD c7d253d: public headers in include/adobe/ (namespace `adobe`; `implementation/` and `detail` are private and excluded from docs), compiled sources flat in src/*.cpp, doctest tests in tests/, Doxygen sources in documentation/, migration design notes in docs/superpowers/plans/.

Main layers (bottom-up):
- Generic STL-style utilities: algorithm/ (clamp, select, median, ...), iterator/, closed_hash, forest, poly (type-erased concepts), copy_on_write (alias of stlab), md5/sha/fnv, zuid, unicode, xml/json parsing.
- Value model: `name_t` interned keys, `any_regular_t`, `array_t`, `dictionary_t`, plus serialization/iomanip formatters.
- Language: lexer/token stream (implementation/lex_stream, token.hpp), `expression_parser` emitting postfix CEL arrays, `virtual_machine_t` evaluating them.
- Adam property model (`sheet_t`, adam parser, `bind_to_sheet`) and Eve layout (`eve_t`, eve parser, `bind_layout`) built on the language layer.

Invariants worth knowing first: name ordering/hashing can be process-local; stored values are type-promoted; sheets need a client-installed VM variable lookup; several build files are template-generated.

First to read: readme.md, CMakeLists.txt, include/adobe/name.hpp, any_regular.hpp, virtual_machine.hpp, adam.hpp, adam_parser.hpp, eve.hpp, tests/adam_smoke/adam_smoke_test.cpp.

Aliases / also known as: ASL, Adobe Source Libraries, adobe_source_libraries, architecture, overview
