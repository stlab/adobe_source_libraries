---
title: "Doxygen documentation build constraints"
entity_type: discovery
confidence: 0.70
created: 2026-12-17T17:54:21Z
last_accessed: 2026-12-17T17:54:43Z
last_reinforced: 2026-12-17T17:54:43Z
access_count: 2
sources:
  - "CMakeLists.txt:85-100"
  - "docs/structure/DoxygenLayout.xml:4-53"
  - "docs/tutorials/defgroup_tutorials.dox:2-17"
  - "docs/asl/related/unicode_reference.md:1-8"
  - "docs/structure/group.dox:40-44"
  - "include/adobe/unicode.md:1-7"
  - "docs/redirects/expression_language.html:1-12"
  - "docs/redirects/web_glossary.html:1-12"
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

ASL supplies its navigation layout and static redirects through DOCS_OPTIONS.
docs/structure/DoxygenLayout.xml separates Getting started,
Tutorials, Reference, Project, and API index. Tutorials and the overview
are related pages, not reference groups; their page names retain the former
group HTML filenames and anchors retain the original reference labels.
Reference uses the native topics index: expression grammar, Unicode conversion,
and the glossary are top-level groups alongside the generated library topics.
Unicode prose lives in docs/asl/related/unicode_reference.md and is inlined into
unicode_conversion_reference through \ingroup; include/adobe/unicode.md remains
a redirect so its generated Markdown URL stays available. HTML_EXTRA_FILES copies
the expression_language.html and web_glossary.html redirects into the output.
Redirects preserve query strings and section fragments. Do not hardcode library
topics into the layout, restore the generic pages-as-Tutorials layout, or convert
learning pages back into reference groups.
