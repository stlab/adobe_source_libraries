---
title: "CMake build: cpp-library client with globbed sources and generated config.hpp"
entity_type: discovery
confidence: 0.75
created: 2026-12-17T17:53:32Z
last_accessed: 2026-12-17T17:53:32Z
last_reinforced: 2026-12-17T17:53:32Z
access_count: 1
sources:
  - "CMakeLists.txt:4-6"
  - "CMakeLists.txt:22-29"
  - "CMakeLists.txt:78-84"
  - "CMakeLists.txt:147-162"
  - "readme.md:20-24"
  - "readme.md:50-53"
  - "readme.md:73-75"
  - "CMakePresets.json:3-14"
tags: ["build", "cmake", "cpp-library", "cpp-library-setup", "asl", "adobe-asl", "config-hpp", "cpm"]
tier: knowledge
source: inferred
---

# CMake build: cpp-library client with globbed sources and generated config.hpp

ASL is a client of stlab/cpp-library (pinned `gh:stlab/cpp-library@7.2.0` via CPM in CMakeLists.txt). `cpp_library_setup(... NAMESPACE adobe ...)` creates the single library target `asl` (exported as `adobe::asl`, package `adobe-asl`), its tests, install, and Doxygen docs.

Editing consequences:
- Headers are `file(GLOB_RECURSE ... include/adobe/*.hpp)` and sources are a NON-recursive `file(GLOB ... src/*.cpp)`, both `CONFIGURE_DEPENDS`. A new header anywhere under include/adobe or a new top-level src/*.cpp is picked up automatically; a .cpp in a src/ subdirectory is not.
- `include/adobe/config.hpp.in` is configured into `${PROJECT_BINARY_DIR}/include/adobe/config.hpp`, added to a header FILE_SET and to the include path with `BEFORE`. Non-CMake consumers must put the generated include dir before the source include dir (readme).
- Installation is gated by `ASL_INSTALL` (presets set it OFF except `install`); embedded builds don't install unless it's set to ON.
- `CPP_LIBRARY_VERSION_asl` overrides the version when building without Git metadata.

Aliases / also known as: cpp-library, cpp_library_setup, asl target, adobe::asl, adobe-asl, CPM, CMakeLists
