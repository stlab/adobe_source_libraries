---
title: "Doxygen documentation build constraints"
entity_type: discovery
confidence: 0.70
created: 2026-12-17T17:54:21Z
last_accessed: 2026-12-17T17:54:43Z
last_reinforced: 2026-12-17T17:54:43Z
access_count: 2
sources:
  - "CMakeLists.txt:85-104"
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

Doxygen docs are configured inside `cpp_library_setup` in CMakeLists.txt, not a Doxyfile. Inputs are documentation/asl, doxygen_support_files, performance, structure, templates, tutorials, widget_lib plus headers; examples come from documentation/examples (and repo root); `implementation`/`detail` symbols and `*/implementation/*` paths are excluded. ASL's concept-style doc commands (`\complexity`, `\model_of`, `\promotes_to`, `\see_only`, `\template_parameters`, `\true`, `\false`, ...) are custom `ALIASES` defined there; a new custom command must be added to that ALIASES string. `EXTRACT_ALL = YES` suppresses undocumented-member warnings, but documentation syntax warnings fail the build (readme). Build with `cmake --preset docs` / `cmake --build --preset docs` (Doxygen >= 1.13.1); output build/docs/html. Many headers guard doc-hidden declarations with `#if !defined(ADOBE_NO_DOCUMENTATION)`.

Aliases / also known as: Doxygen, docs preset, DOCS_OPTIONS, ALIASES, documentation build
