---
title: "Clang-tidy enforcement and separate doctest runtime"
entity_type: pattern
confidence: 1.00
created: 2026-12-19T22:53:53Z
last_accessed: 2026-12-19T22:53:53Z
last_reinforced: 2026-12-19T22:53:53Z
access_count: 1
sources:
  - ".clang-tidy:6-13"
  - "tests/CMakeLists.txt:1-8"
  - "CMakeLists.txt:187-204"
  - "https://github.com/stlab/adobe_source_libraries/pull/163"
tags: ["clang-tidy", "doctest", "ci"]
tier: knowledge
---

# Clang-tidy enforcement and separate doctest runtime

ASL enforces enabled clang-tidy diagnostics with `WarningsAsErrors: '*'` (`.clang-tidy:6-8`). Compiler warning-as-error flags do not promote clang-tidy warnings. cpp-library's generated preset previously allowed successful CI despite 57 diagnostics; tracked in stlab/cpp-library#81.

Keep doctest implementation separate from assertions to avoid doctest/doctest#484 false leak reports. `tests/CMakeLists.txt:1-8` builds `asl_doctest_main`, links `doctest::doctest` PUBLIC, and propagates ASL's `CXX_CLANG_TIDY`. `CMakeLists.txt:187-195` creates this runner before linking each normal ASL test to it. Do not restore normal tests' per-translation-unit `DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN`; separation preserves leak checks rather than suppressing them.

The Windows FNV exception is restricted to MSVC's `fnv_test` and only `clang-analyzer-security.ArrayBound` (`CMakeLists.txt:196-204`). Preserve all other targets and checks; remove the exception when Windows FNV analysis passes without it, as documented beside llvm/llvm-project#254256.

Merged PR #163 validated this arrangement: Linux clang-tidy and public-header analysis emitted zero clang-tidy diagnostics; all test jobs passed 45/45 tests.
