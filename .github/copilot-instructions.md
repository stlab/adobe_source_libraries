# Repository guidance

## Build and test

This C++20 project uses CMake presets and Ninja.

- Build the library: `cmake --preset default`, then `cmake --build --preset default`.
- Build and run all tests: `cmake --preset test`, `cmake --build --preset test`, then `ctest --preset test`.
- Build one test target: `cmake --build --preset test --target TEST_TARGET`.
- Run tests matching a name: `ctest --test-dir build/test -R TEST_NAME --output-on-failure`.
- Run a doctest case by passing `--test-case=CASE_NAME` to its test executable.
- Run Clang-Tidy: `cmake --preset clang-tidy`, then `cmake --build --preset clang-tidy`.
- Build the documentation: `cmake --preset docs`, then `cmake --build --preset docs`.

Replace `TEST_TARGET`, `TEST_NAME`, and `CASE_NAME` with the relevant test
target, test name, or doctest case. Test sources are registered in
`ASL_TESTS` in the root `CMakeLists.txt`; add new test files there.

## Architecture

ASL is exposed through the CMake target `adobe::asl`. Public headers live in
`include/adobe/`, compiled implementations in `src/`, tests in `tests/`, and
Doxygen documentation in `documentation/`. CMake generates
`adobe/config.hpp` in the build tree and puts that generated include directory
before the source headers.

The library provides containers, algorithms, parsing, serialization, and value
types. CEL expressions are parsed into token arrays and evaluated by
`virtual_machine_t`. Adam parses property models and binds them to a `sheet_t`.
Eve parses layouts and solves placement through `eve_t`. When you change a
parser or declaration pipeline, follow the callback suite through its binder
and consumer.

## Conventions

- Use C++20 and public includes in the form `<adobe/...>`. Link consumers to
  `adobe::asl` instead of adding the repository root to include paths.
- Use lowercase ASCII filenames with underscores, and follow `.clang-format`.
- Preserve the Adobe/Boost Software License copyright header used by nearby
  source files.
- Write tests in doctest style and register new test sources in `ASL_TESTS`.
