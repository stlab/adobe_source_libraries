---
title: "Compiler-specific public definitions on asl target"
entity_type: observation
confidence: 0.70
created: 2026-12-17T17:53:48Z
last_accessed: 2026-12-17T17:54:08Z
last_reinforced: 2026-12-17T17:54:08Z
access_count: 2
sources:
  - "CMakeLists.txt:13-20"
  - "CMakeLists.txt:165-185"
  - "include/adobe/any_regular.hpp:34"
  - "include/adobe/fnv.hpp:17-19"
  - "include/adobe/fnv.hpp:60-64"
relationships:
  - type: extends
    target: "CMake build: cpp-library client with globbed sources and generated config.hpp"
tags: ["build", "compiler", "adobe-std-serialization", "adobe-fnv-no-bigints", "nominmax", "constexpr-depth", "clang-tidy", "fnv"]
tier: knowledge
source: inferred
---

# Compiler-specific public definitions on asl target

CMakeLists.txt attaches PUBLIC (propagated to every consumer of adobe::asl) compiler-specific settings; code relying on them must not assume they exist on other compilers:

- All: `ADOBE_STD_SERIALIZATION` (enables std-stream serialization paths, e.g. in any_regular.hpp) and `BOOST_RANGE_ENABLE_CONCEPT_ASSERT=0`.
- GCC only: `ADOBE_FNV_NO_BIGINTS`, which drops the Boost.Multiprecision include in fnv.hpp and limits FNV results to 1..64 bits (no 128..1024-bit variants), so FNV code/tests using big results must stay guarded.
- Clang/AppleClang: `-fconstexpr-depth=1024` (or `/clang:-fconstexpr-depth=1024` with the MSVC front end). The reason is not documented in CMake; presumably deep constexpr recursion in headers (unverified).
- MSVC: `NOMINMAX`.
- When clang-tidy is enabled with GCC, `CMAKE_CXX_SCAN_FOR_MODULES` is turned OFF because clang-tidy rejects GCC module-scan flags (llvm/llvm-project#108455); the comment says remove after verification.

When a change fails only on one CI compiler, check these first.

Aliases / also known as: ADOBE_STD_SERIALIZATION, ADOBE_FNV_NO_BIGINTS, NOMINMAX, fconstexpr-depth, CMAKE_CXX_SCAN_FOR_MODULES
