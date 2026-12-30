---
title: "Clang-tidy enforcement and separate doctest runtime"
entity_type: pattern
confidence: 1.00
created: 2026-12-19T22:53:53Z
last_accessed: 2026-12-19T22:53:53Z
last_reinforced: 2026-12-19T22:53:53Z
access_count: 1
sources:
  - ".clang-tidy:1-12"
  - "CMakePresets.json:51-64"
  - "CMakeLists.txt:83-85"
  - "https://github.com/stlab/adobe_source_libraries/pull/163"
tags: ["clang-tidy", "doctest", "ci"]
tier: knowledge
---

# Clang-tidy enforcement and separate doctest runtime

ASL enforces its existing compiler diagnostics, static analyzer, and include-cleaner checks with `WarningsAsErrors: '*'`. The generated clang-tidy preset also passes `--warnings-as-errors=*`. After regeneration, restore the full ASL `.clang-tidy` file, including check options, header filters, and warning severity.

Keep doctest implementation separate from assertions to avoid doctest/doctest#484 false leak reports. `cpp_library_setup(SHARED_TEST_MAIN ON)` provides a shared runtime for ordinary and in-source tests. Do not restore per-translation-unit `DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN`; separation preserves leak checks rather than suppressing them.

The Windows FNV exception is restricted to MSVC's `fnv_test` and only `clang-analyzer-security.ArrayBound`. Preserve all other targets and checks; remove the exception when Windows FNV analysis passes without it, as documented beside llvm/llvm-project#254256.
