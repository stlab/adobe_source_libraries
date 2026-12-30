---
title: "Adding a test or test program"
entity_type: procedure
confidence: 0.75
created: 2026-12-17T17:53:32Z
last_accessed: 2026-12-17T17:53:32Z
last_reinforced: 2026-12-17T17:53:32Z
access_count: 1
sources:
  - "CMakeLists.txt:31-76"
  - "CMakeLists.txt:78-86"
  - "CMakeLists.txt:180-186"
  - "tests/CMakeLists.txt:1-22"
  - "tests/CMakeLists.txt:24-47"
  - "tests/algorithm_clamp_test.cpp:10-12"
  - "readme.md:86-90"
relationships:
  - type: depends_on
    target: "CMake build: cpp-library client with globbed sources and generated config.hpp"
tags: ["tests", "doctest", "asl-tests", "asl-add-test-program", "ctest", "test-support"]
tier: procedures
source: inferred
---

# Adding a test or test program

How tests are wired:

1. CTest tests are doctest executables, one per registered source file. Include `<doctest/doctest.h>` without defining `DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN`; the toolkit supplies the shared runner.
2. Register the file in the `ASL_TESTS` list in the ROOT CMakeLists.txt (paths relative to tests/); `cpp_library_setup(TESTS ...)` creates them. The target name is the file stem (`NAME_WE`), so stems must be unique across subdirectories (e.g. json/json_test.cpp -> `json_test`).
3. Extra translation units for a test go in tests/CMakeLists.txt via `target_sources(<stem> PRIVATE ...)` (see json_test, property_model_test).
4. Shared check helpers live in tests/support/adobe/test/*.hpp (`check_regular`, `check_container`, ...); the root CMakeLists adds tests/support to every ASL_TESTS target.
5. Non-CTest programs (tutorials, benchmarks, tools such as adam_tutorial, check_md5, property_model_eval, sha_benchmark, zuidgen) use `asl_add_test_program` in tests/CMakeLists.txt. cpp-library's warning policy does not cover them, so that helper applies `/W4 /WX` or `-Wall -Wextra -Wpedantic -Werror` itself and copies `asl`'s clang-tidy setting and runtime DLLs.

Build/test with `cmake --preset test`, `cmake --build --preset test`, `ctest --preset test`.

Aliases / also known as: ASL_TESTS, doctest, asl_add_test_program, tests/support, add a test, ctest
