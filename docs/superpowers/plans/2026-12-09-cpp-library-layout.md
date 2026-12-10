# ASL cpp-library client naming and layout

This Task 2 decision gives ASL maintainers the names, move map, and consumer changes for the breaking C++20 migration. It selects a configuration supported by cpp-library 7.0.0; it does not move files, change the build, or complete Tasks 3 through 10.

## Selected configuration

Use the following values when implementing Task 4:

| Setting | Selected value |
| --- | --- |
| Repository | `stlab/adobe_source_libraries`, unchanged |
| CMake project | `asl`, replacing `adobe-source-libraries` |
| `cpp_library_setup` namespace | `adobe`, matching the public header prefix and C++ namespace |
| Build target | `asl` |
| Build alias and installed target | `adobe::asl` |
| CMake package and CPM package name | `adobe-asl` |
| Public source include root | `include` |
| Header directory | `include\adobe` |
| Implementation directory | `src` |
| Minimum C++ standard | `REQUIRES_CPP_VERSION 20` |
| Installation switch | Explicit `INSTALL_OPTION ASL_INSTALL` |
| Project-scoped version override | `CPP_LIBRARY_VERSION_asl` |

These are migration decisions, not interfaces already supplied by this preparation branch. Keep the product name Adobe Source Libraries. CMake project naming does not rename the repository, public C++ namespace, header spellings, or version macros.

### Alternatives

Using `project(asl)` and `NAMESPACE adobe` fits the toolkit's conventions without extra naming controls. The existing `asl` target happens to fit and needs no compatibility alias.

Using `project(adobe-asl)` produces the same build alias and package, but renames the real target and, without an export-name override, installs `adobe::adobe-asl`. Choose the unprefixed project name so source and installed consumers use the same target spelling.

Keeping `project(adobe-source-libraries)` with namespace `adobe` produces the longer package `adobe-source-libraries` and alias `adobe::source-libraries`. That is supported, but offers no functional benefit. Using namespace `stlab` would require changing the public header directory convention or introducing an override; the hosting organization is not the public header namespace.

## Move map

Apply these mappings in Task 4, after Task 3 resolves generated headers. Each prefix rule covers every tracked descendant and preserves its relative suffix:

| Existing path set | Destination or action |
| --- | --- |
| All 169 tracked `adobe\**\*.hpp` files | `include\adobe\**\*.hpp`, preserving subdirectories |
| `adobe\config.hpp.in` | `include\adobe\config.hpp.in`; exclude the template from the public header file set |
| `adobe\unicode.md` | `include\adobe\unicode.md`, preserving the adjacent documentation |
| All 41 tracked `source\*.cpp` files | `src\*.cpp`, with unchanged basenames |
| `source\CMakeLists.txt` | Retire after root-level setup owns target creation, generation, and required target settings; do not copy the manual `add_library` into `src` |
| Generated build-root `adobe\config.hpp` | Candidate: build-root `include\adobe\config.hpp`; Task 3 must validate this location and file-set integration |

There are no other tracked files under `adobe` or `source` in the Task 2 inventory at `a3e764a91c8438e39a7b090855e28a9925b9dbea`. No moves are applied in Task 2.

Declare `HEADERS` relative to `include\adobe`, including nested suffixes such as `algorithm\clamp.hpp`, and `SOURCES` relative to `src`. Keep the manifests in the root build rather than introducing a second target-creation layer. The generated `config.hpp` is not a source-tree `HEADERS` entry; Task 3 adds the generated file through public CMake facilities if that works.

Leave `documentation` and its images/examples in place. Task 6 replaces Boost.Test with doctest and may move converted single-source tests into the toolkit's `tests` directory. List those moves before applying them, preserve fixture paths, and retain a small custom adapter only where runtime arguments, multiple sources, or execution policy require it. Framework conversion is an explicit migration requirement, not merely a layout adjustment.

### References affected by the moves

The implementation tasks must update the following references:

| Area | Required change |
| --- | --- |
| Root `CMakeLists.txt` | Change the project name, replace `add_subdirectory(source)` with root-level `cpp_library_setup`, and supply the selected manifests and options |
| Configuration header | Change the template and generated-output paths; retain required macros and verify generated-header precedence in Task 3 |
| Library and test includes | Keep `#include <adobe/...>` unchanged; propagate `include` and the generated include root through the target instead of exposing the checkout root |
| Test sources and CMake files | Replace Boost.Test with doctest and use toolkit test integration where it fits; preserve runtime fixture paths, the JSON executable's multiple sources, and interactive-test exclusion in Task 6 |
| Documentation inputs | Replace the old root `adobe` input with `include\adobe`; retain the required `documentation` inputs through toolkit options in Task 8 |
| Consumer build scripts | Replace manual checkout-root include paths with target linkage, or with the source and generated include roots for non-CMake builds |
| Presets, editor tasks, and CI | Generate the toolkit versions in Tasks 7 and 9; do not retain old build paths or rename matrix jobs by hand |
| README and release guidance | Document the package, alias, project-scoped override, source layout, and standard commands in Task 10 |

Historical release notes and the Task 1 baseline retain their historical paths. Update live references when their owning task changes the producer; do not rewrite historical measurements to describe the migrated tree.

## Consumer configuration

After the migration is released, installed consumers use `find_package(adobe-asl CONFIG REQUIRED)` and link `adobe::asl`. Source consumers use the same alias after `add_subdirectory` or CPM acquisition. The bare `asl` build target remains available, but is not the documented installed interface.

Use explicit CPM identity rather than inferring a repository from the package or namespace:

```cmake
CPMAddPackage(
    NAME adobe-asl
    GITHUB_REPOSITORY stlab/adobe_source_libraries
    VERSION "${ASL_VERSION}"
    GIT_TAG "${ASL_REVISION}"
)
target_link_libraries(application PRIVATE adobe::asl)
```

In the consuming project, set `ASL_VERSION` to the selected migrated ASL release version and `ASL_REVISION` to its tag or immutable commit; replace `application` with your existing target. This is post-migration guidance, not a runnable example against the unmigrated preparation commit. Explicit `VERSION` also supplies CPM dependency metadata when the revision is a commit hash. Do not use a nonexistent `adobe/adobe-asl` or `stlab/adobe-asl` repository.

An embedded source build leaves ASL installation off unless explicitly enabled with `ASL_INSTALL`. The distinct switch avoids coupling independently installable packages through a shared `ADOBE_INSTALL` option. Use `CPP_LIBRARY_VERSION_asl` for an ASL-specific source-archive override, including embedded builds; the legacy `CPP_LIBRARY_VERSION` remains available when ASL is top-level.

No old-package alias or source-root include shim is required. C++17 consumers must upgrade to C++20. Existing `<adobe/...>` includes and the public `adobe` namespace remain unchanged.

## Remaining work and toolkit gaps

No upstream naming, package, repository-identity, or layout extension is required for this configuration. The 7.0.0 client CI checks out the actual repository and does not fetch a repository inferred from `adobe-asl`.

Task 3 must still verify the generated header's public file set, include precedence, installation, and version override, including build-directory placement. Selecting a candidate output path is not evidence that these work.

Task 4 must preserve the toolkit's top-level guard: only library setup runs for embedded builds, and ASL's custom tests and documentation must not generate development files in a parent project. The explicit `ASL_INSTALL` option supplies supported install opt-in.

Task 5 needs explicit dependency mappings for `stlab::copy-on-write` to `stlab-copy-on-write` and `stlab::enum-ops` to `stlab-enum-ops`, with their acquired versions. With namespace `adobe`, the generic resolver otherwise interprets either foreign `stlab::` target as package `stlab`. The public `cpp_library_map_dependency` facility handles this; verify the generated dependency metadata in Task 5 rather than adding an upstream naming API.

Task 6 replaces Boost.Test with doctest, using 7.0.0's supplied acquisition and compiled-library test support. With `SOURCES` and `BUILD_TESTING`, setup acquires doctest even without a `TESTS` list. Use `TESTS` for converted single-source tests that fit the toolkit conventions; keep custom CMake integration only for behavior it cannot express directly. Preserve cases and assertion semantics, avoid duplicate runners, and remove Boost.Test acquisition and links without removing unrelated Boost dependencies.

Use only cpp-library's supplied installed-package consumption checks. This decision adds no installed-consumer harness and makes no claim that Tasks 3 through 10 have passed.

## Evidence

The implementation facts were checked against the clean cached cpp-library tag `v7.0.0`, commit `7ba5a0471a780502395d113c44f26254dc58cd65`, not the older reference checkout used by Task 1:

- [Setup arguments, naming, roots, and top-level behavior](https://github.com/stlab/cpp-library/blob/v7.0.0/cpp-library.cmake#L166-L396).
- [Target creation, alias, include root, and header file set](https://github.com/stlab/cpp-library/blob/v7.0.0/cmake/cpp-library-setup.cmake#L62-L136).
- [Scoped and top-level version overrides](https://github.com/stlab/cpp-library/blob/v7.0.0/cmake/cpp-library-setup.cmake#L5-L15).
- [Explicit dependency mappings and foreign-namespace resolution](https://github.com/stlab/cpp-library/blob/v7.0.0/cmake/cpp-library-install.cmake#L48-L162).
- [Installation option](https://github.com/stlab/cpp-library/blob/v7.0.0/cmake/cpp-library-install.cmake#L473-L519) and [exported target namespace](https://github.com/stlab/cpp-library/blob/v7.0.0/cmake/cpp-library-install.cmake#L646-L660).
- [Generated client CI](https://github.com/stlab/cpp-library/blob/v7.0.0/templates/.github/workflows/ci.yml.in).

The ASL move inventory and affected references were checked against the fetched `origin/main` merge commit recorded in the move map. Task 1's baseline remains unchanged.
