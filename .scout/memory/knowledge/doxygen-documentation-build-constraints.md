---
title: "Doxygen documentation build constraints"
entity_type: discovery
confidence: 0.70
created: 2026-12-17T17:54:21Z
last_accessed: 2026-12-17T17:54:43Z
last_reinforced: 2026-12-17T17:54:43Z
access_count: 2
sources:
  - "CMakeLists.txt:85-99"
  - "readme.md:106-119"
  - "include/adobe/adam.hpp:94-97"
  - "readme.md:104-119"
  - "include/adobe/adam.hpp:79-82"
relationships:
  - type: relates_to
    target: "CMake build: cpp-library client with globbed sources and generated config.hpp"
tags: ["docs", "doxygen", "aliases", "documentation", "docs-preset"]
tier: knowledge
source: inferred
---

# Doxygen documentation build constraints

Doxygen docs are configured inside `cpp_library_setup` in CMakeLists.txt, not a Doxyfile. Inputs are docs/asl, docs/doxygen_support_files, docs/structure, docs/tutorials plus headers; examples come from docs/examples (and repo root); `implementation`/`detail` symbols and `*/implementation/*` paths are excluded. ASL's concept-style doc commands (`\complexity`, `\model_of`, `\promotes_to`, `\see_only`, `\template_parameters`, `\true`, `\false`, ...) are custom `ALIASES` defined there; a new custom command must be added to that ALIASES string. `EXTRACT_ALL = YES` suppresses undocumented-member warnings, but documentation syntax warnings fail the build (readme). Build with `cmake --preset docs` / `cmake --build --preset docs` (Doxygen >= 1.13.1); output build/docs/html. Many headers guard doc-hidden declarations with `#if !defined(ADOBE_NO_DOCUMENTATION)`.

Aliases / also known as: Doxygen, docs preset, DOCS_OPTIONS, ALIASES, documentation build
