# cpp-library client conversion implementation plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Convert ASL to a conventional cpp-library client for a breaking release, replacing bespoke client tooling and identifying only the upstream work required after reasonable client adaptation.

**Architecture:** Use cpp-library's standard setup, CI, CMake presets, VS Code tasks, and documentation infrastructure as the target. Adapt ASL's naming, layout, and build configuration where a small client change avoids additional toolkit machinery. Keep ASL-specific library requirements and meaningful test behavior; extend cpp-library only for a demonstrated remaining capability gap.

**Tech stack:** CMake, CPM, C++20, Boost.Test, Doxygen, GitHub Actions.

**Spec:** Fully convert ASL to a cpp-library client, drop C++17 support, replace CI/presets/VS Code tasks with the toolkit's setup, and allow minor client reconfiguration in this breaking release. Task 1 is complete. This revision updates the plan before Task 2; it does not begin implementation.

## Global constraints

- Replace legacy CI, CMake presets, and VS Code tasks with cpp-library's generated versions. Their old names, commands, matrices, paths, and configuration details are not compatibility requirements.
- Permit small client naming, layout, target/package, and build-configuration changes that simplify adoption. Do not add compatibility aliases or upstream options merely to preserve old client invocations.
- Keep the repository identity `stlab/adobe_source_libraries`; repository renaming and unrelated C++ API redesign are not implied by a breaking build/tooling release.
- Drop C++17 support as part of the migration and require C++20. Capture the baseline in C++20; remove obsolete C++17 presets and CI entries in their owning migration tasks.
- Use a CMake minimum supported by the selected toolkit and required features; the old 3.29 minimum is not a compatibility constraint.
- Keep generated configuration/version information correct, including `CPP_LIBRARY_VERSION` overrides and the macros required by ASL headers.
- Keep meaningful library/test behavior, required runtime inputs, multi-source test coverage, and the exclusion of interactive programs from automated execution. Test target names and registration details may change where justified.
- Do not add or run installed-package consumption tests beyond those provided by cpp-library. Extend its existing tests when necessary; do not create an ASL-specific installed consumer suite.
- Do not add a wholesale test-framework rewrite or a new shared-library ABI to this migration. Straightforward layout changes that enable standard toolkit use are allowed.
- Review generated-file diffs for unintended source/data loss and actual correctness issues, not to carry forward every old customization. Prefer regenerable defaults over client-specific copies.

## Review focus

The owning tasks must check these failure modes:

1. Generated configuration headers are missing or shadowed by stale headers: Tasks 3 and 4.
2. Client adaptation breaks embedded builds or generates development files in a parent project: Tasks 2, 4, and 7.
3. Package-name inference loses Boost components or misidentifies `stlab::` dependencies: Task 5.
4. Test integration loses meaningful cases or required runtime inputs: Task 6.
5. Standard generated tooling fails to build the client or publish usable documentation: Tasks 7 through 9.

## Evidence and scope

The inspected ASL checkout is `d773f04695b5df74feda622dee456027fdaf3350`. Its cpp-library pin is `5.4.1`; its only direct public cpp-library call is `cpp_library_set_version()` in the root build. The attached cpp-library checkout is `b0b096964a93561c7dd1586fa7b0efdf5f077aab`. Capabilities described here refer to that checkout, not necessarily ASL's pinned release.

The main evidence is:

| Area | ASL evidence | cpp-library evidence |
| --- | --- | --- |
| Bootstrap and dependencies | `CMakeLists.txt:1-85` | `cpp-library.cmake:47-79` |
| Target and layout conventions | `source\CMakeLists.txt:1-51` | `cpp-library.cmake:208-295`; `cmake\cpp-library-setup.cmake:91-136` |
| Test behavior | `test\CMakeLists.txt:4-56`; `test\json\CMakeLists.txt:1`; `test\adam_smoke\CMakeLists.txt:9` | `cpp-library.cmake:83-156` |
| Documentation | `CMakeLists.txt:93-135`; `.github\workflows\doxygen.yml:1-43` | `cmake\cpp-library-docs.cmake:20-108` |
| Presets and template ownership | `CMakePresets.json:1-202` | `templates\CMakePresets.json:1-105`; `cmake\cpp-library-setup.cmake:140-175` |
| CI coverage | `.github\matrix.json:1-85`; `.github\workflows\adobe_source_libraries.yml:1-90` | `cmake\cpp-library-ci.cmake:28-38` |
| Package dependencies and tests | `source\CMakeLists.txt:44-51` | `cmake\cpp-library-install.cmake:120-229`; `tests\install\README.md:19-51` |

### Task 1 baseline and previously unindexed inputs

The [Task 1 baseline](2026-12-07-cpp-library-baseline.md) and its [machine-readable snapshot](2026-12-07-cpp-library-baseline.json) record the configured contract, successful local C++20 Debug/Release results, and historical CI evidence for the exact source revision.

Scout excludes ASL's `adobe\config.hpp.in` and `documentation\doxyfile.in`, and cpp-library's `templates\.github\workflows\ci.yml.in`. Task 1 read their exact versioned GitHub contents and matched the Git blob IDs against the local checkouts. The baseline labels that evidence UNINDEXED.

The inspected reference workflow tests Debug but only builds/installs Release, and omits the old ASL documentation job's deployment environment. The old ASL workflow also skips both Release-only benchmarks without explicit CTest configuration selection. These are baseline observations, not requirements to reproduce the old setup or automatic toolkit defects. Adopt the standard workflow and investigate only failures or genuine missing capabilities. Recheck templates against the toolkit revision selected for implementation.

## Approach

Prefer standard toolkit conventions plus small ASL changes over new cpp-library compatibility APIs. Task 2 first chooses a practical client naming/layout configuration, including conventional `include\adobe` and `src` locations where straightforward. Existing CMake targets and package names may change; document the resulting consumer migration rather than automatically retaining aliases.

The previous plan treated identity/layout overrides and a generated-header API as required upstream work. That conclusion is withdrawn. Evaluate existing public CMake and toolkit facilities against the adapted client before proposing an extension. A difference from the old ASL layout or tooling is not itself a gap.

The Task 1 baseline is comparison evidence for detecting functional losses, not a compatibility specification. In particular, matching its target names, test count, CI matrix, preset names, editor commands, Doxygen styling, and deployment configuration is not an acceptance criterion.

## Tasks

### Task 1: Capture the compatibility baseline

**Owner:** ASL. **Depends on:** none.

**Status:** Complete for the authorized C++20 scope; see the [baseline report](2026-12-07-cpp-library-baseline.md). Fresh local results are 42/42 Debug tests and 44/44 Release tests. The report distinguishes successful historical CI from unrun platform/configuration combinations.

**Files:** `CMakeLists.txt`, `source\CMakeLists.txt`, `test\CMakeLists.txt`, `CMakePresets.json`, `.github\matrix.json`, and the three previously unindexed inputs recorded in the baseline.

- [x] Record the configured target names, public include directories, compile definitions, link dependencies, and CTest registrations before editing the product build.
- [x] Read the unindexed configuration/header/workflow inputs through an authorized source interface. Record version macros, documentation settings/assets, and generated workflow jobs as comparison evidence.
- [x] Record clean C++20 Debug and Release build/test results with the existing build configuration. Use the existing `test` preset and explicit `CMAKE_CXX_STANDARD=20` and build-type overrides in separate build directories.
- [x] Separate existing failures from migration regressions; record any platform or tool limitations rather than silently reducing coverage.

**Acceptance:** A reproducible baseline records the existing public target, generated version header, and all registered tests in C++20 Debug and Release. Inventory the legacy matrix and distinguish executed results from platform limitations. The baseline does not bind the replacement tooling to the old matrix or configuration.

### Task 2: Choose a conventional client naming and layout configuration

**Owner:** ASL. **Depends on:** Task 1.

**Files:** `CMakeLists.txt`, `source\CMakeLists.txt`, header/source manifests, and affected client references. Any moved paths must be listed in the Task 2 design before applying moves.

**Known convention, not a confirmed gap:** Setup derives the target from `PROJECT_NAME`, the package from `NAMESPACE` plus the cleaned project name, headers from `include\<namespace>`, and sources from `src`. ASL need not preserve its existing independent naming and layout.

- [ ] Choose concrete project, namespace, target/alias, package, header-root, and source-root values that fit the existing toolkit with the smallest practical client change.
- [ ] Prefer conventional source/header locations when adopting them is mechanical. List affected includes, documentation inputs, tests, and consumer configuration; avoid unrelated source/API redesign.
- [ ] Resolve the fixed repository name through explicit CPM configuration if needed, rather than requiring the toolkit to infer package identity from an incompatible shorthand.
- [ ] Record consumer-facing changes and any actual remaining blocker for Tasks 3 and 4. Do not implement toolkit target/package/header-base overrides solely to retain the old setup.

**Acceptance:** The client configuration, affected paths, and consumer migration are explicit. Existing public facilities are the default solution; any proposed upstream extension explains why reasonable client reconfiguration cannot solve the requirement more simply.

### Task 3: Resolve generated public headers with existing facilities first

**Owner:** ASL; cpp-library only for a demonstrated unresolved capability. **Depends on:** Task 2.

**Files:** Client configuration-header generation and target setup. Upstream setup/install files and existing tests are in scope only if validation establishes a toolkit defect or necessary missing facility.

**Potential integration issue:** The setup argument list has no generated-header input, but that does not prove a new API is needed. A conventional source include root can be disjoint from a binary-tree include root, and public CMake file-set operations may extend the existing installed header set.

- [ ] Evaluate generating `adobe\config.hpp` in a binary-tree include directory and adding it to the existing `headers` file set with public `target_sources` operations after setup.
- [ ] Verify file-set base directories remain valid for in-tree and out-of-tree builds, installation includes the final header set, and exports do not contain build-machine paths.
- [ ] Verify generated-header precedence, required configuration macros, and a non-default `CPP_LIBRARY_VERSION` using the client build and cpp-library's existing test infrastructure.
- [ ] Add a minimal upstream change only if the existing facilities fail a necessary case. Reproduce that failure in the appropriate existing toolkit test before changing the implementation; do not add an independent installed-consumer harness.

**Acceptance:** The adapted client builds and installs its required generated header using supported facilities. Any upstream change has a reproduced necessity, not just a preference for a new convenience API.

### Task 4: Move ASL target creation to cpp-library

**Owner:** ASL. **Depends on:** The configuration and generated-header solution selected in Tasks 2 and 3.

**Files:** `CMakeLists.txt`, `source\CMakeLists.txt`, and `adobe\config.hpp.in`.

- [ ] Select a cpp-library release with the required standard setup and templates. If a necessary upstream fix is unavailable in a release, use a reviewed immutable commit until release.
- [ ] Call `cpp_library_enable_dependency_tracking()` before `project()`. Keep ASL dependency acquisition after `project()`.
- [ ] Apply the client naming/layout configuration from Task 2 and replace manual library creation with `cpp_library_setup`. Update directly dependent client references to the selected target names and paths.
- [ ] Generate `config.hpp` after the project version is available and integrate it using the solution validated in Task 3.
- [ ] Declare C++20 as the target's minimum requirement while preserving caller-selected higher standards.
- [ ] Retain only the serialization, thread-local, Boost.Range, and compiler settings still required for correct C++20 builds, with appropriate public/private scopes. Prefer toolkit/toolchain defaults over historical local policy.
- [ ] Remove the redundant target-creation and versioning plumbing only after the setup path covers it.

**Acceptance:** C++20 builds use the selected conventional target and include configuration. Consumer changes are documented. Embedded builds do not enable ASL development infrastructure or generate repository files; deliberate install opt-in remains possible.

### Task 5: Make dependency exports accurate

**Owner:** ASL; cpp-library fixes only if its existing mapping/tracking APIs prove insufficient. **Depends on:** Task 4.

**Files:** `CMakeLists.txt`, `source\CMakeLists.txt`, and affected test CMake files.

- [ ] Link public dependencies as imported targets, including `Threads::Threads` rather than `${CMAKE_THREAD_LIBS_INIT}`.
- [ ] Keep required Boost components and test-only dependencies scoped correctly. Reevaluate the existing Boost acquisition workaround against the selected dependency/tool versions rather than preserving it automatically.
- [ ] Verify the actual installed package names for copy-on-write and enum-ops. Use `cpp_library_map_dependency` when namespaced targets do not imply those package names.
- [ ] Check the generated package config for complete version/component requirements and no test-only dependencies, absolute local paths, or unverified dependencies.
- [ ] Resolve the legacy `${Boost_THREAD_LIBRARY}` references in the benchmark and zuidgen targets against their actual needs rather than assuming that variable is populated.
- [ ] Check installation enabled/disabled and parent-project opt-in using cpp-library's existing installation tests and ASL build/install commands only.

**Acceptance:** The ASL installation/export step succeeds, and generated dependency metadata matches actual linked requirements. A passing configure with deferred unverified dependencies is not sufficient.

### Task 6: Integrate the existing test suite without changing frameworks

**Owner:** ASL. **Depends on:** Task 4; coordinate dependency changes with Task 5.

**Files:** Existing test CMake files and any mechanically relocated paths selected in Task 2.

- [ ] Retain a thin ASL test adapter for Boost.Test and existing custom executables. Do not feed this suite into the toolkit's doctest-specific `TESTS` list.
- [ ] Use `cpp_library_copy_runtime_dlls` for custom executables where applicable instead of duplicating runtime deployment logic.
- [ ] Retain the JSON tests' multi-source coverage and ensure smoke tests still find required input files. Target names, working directories, and registration plumbing may change.
- [ ] Keep interactive programs out of automated execution. Decide how benchmarks fit the standard client test setup; old Release-only registration is not a requirement on generated CI or presets.
- [ ] Compare meaningful test cases with Task 1 and run the adapted suite in Debug and Release locally. Explain intentional registration differences; do not require identical test names/counts. Verify `BUILD_TESTING=OFF` excludes test targets and test-only acquisition.

**Acceptance:** The adapted suite exercises the same meaningful library behavior, including Windows execution and required runtime inputs. No doctest dependency is introduced solely to wrap Boost tests.

**Not an upstream requirement:** The doctest helper need not reproduce every legacy ASL test-registration option. Use a small client adapter with public CMake facilities where that is simpler.

### Task 7: Replace CMake presets and VS Code tasks with toolkit templates

**Owner:** ASL. **Depends on:** Task 4.

**Files:** `CMakePresets.json`, `.vscode\tasks.json`, and the formatter, Git, and editor files selected by `cmake\cpp-library-setup.cmake:148-158`.

- [ ] Replace `CMakePresets.json` and `.vscode\tasks.json` with the selected cpp-library templates, including their standard names, paths, and commands. Do not merge back legacy tasks or presets for compatibility.
- [ ] Let the client's C++20 requirement govern toolkit configurations; remove obsolete C++17 and bespoke analysis/debug entry points rather than recreating them.
- [ ] Adapt client references to the standard `default`, `test`, `docs`, `clang-tidy`, `init`, and `install` entry points. Treat benchmark selection as a client test-integration decision, not a reason to preserve the old preset set.
- [ ] Review other generated formatter, Git, and editor files for correctness and necessary repository housekeeping without retaining old customizations by default.
- [ ] Regenerate in an isolated worktree, review for unintended source/data loss, and run the generated preset/task commands. Confirm embedded configuration copies no templates.

**Acceptance:** Standard generated presets and VS Code tasks work for ASL and can be regenerated without reconstructing a bespoke configuration. Any unavoidable client-specific adjustment is small, documented, and justified by function rather than familiarity.

**Not an upstream requirement:** Selective template refresh or a custom overlay system is not needed merely to retain old ASL configuration.

### Task 8: Replace local documentation infrastructure

**Owner:** ASL. **Depends on:** Tasks 1, 4, and 7.

**Files:** `CMakeLists.txt:93-135`, `documentation\doxyfile.in`, documentation assets identified in Task 1, and the docs preset.

- [ ] Use the baseline inventory to identify documentation content, assets, and macros actually needed for correct rendering. Do not treat every old style or template setting as a requirement.
- [ ] Use the toolkit's shared template and defaults. Express only necessary ASL content/semantic settings through `DOCS_INPUTS`, `DOCS_OPTIONS`, and `DOCS_EXCLUDE_SYMBOLS`; retire obsolete customizations.
- [ ] Use the supported `docs\Doxyfile` override only for a demonstrated requirement those options cannot express; record any resulting upstream gap precisely.
- [ ] Remove duplicate Doxygen discovery, theme acquisition, template configuration, and `docs` target creation.
- [ ] Build with Doxygen 1.13.1 or newer. Check representative API, guide, image, and example pages; document intentional navigation/URL changes where needed for the breaking release.

**Acceptance:** `cmake --preset docs` and `cmake --build --preset docs` generate the intended site without dropping content or silently disabling warning checks.

**Already supported upstream:** Additional inputs and Doxygen assignments are public options. Do not file a generic documentation-customization gap; isolate any remaining unsupported behavior after trying those interfaces.

### Task 9: Replace bespoke CI with cpp-library's generated workflow

**Owner:** ASL; cpp-library only for demonstrated client-template limitations. **Depends on:** Tasks 5 through 8.

**Files:** `.github\workflows\adobe_source_libraries.yml`, `.github\workflows\doxygen.yml`, `.github\matrix.json`, `scripts\flatten_json.py`, and generated `.github\workflows\ci.yml`.

- [ ] Generate `.github\workflows\ci.yml` from the selected cpp-library revision and use its compiler matrix, configurations, triggers, analysis, install checks, and documentation jobs as the replacement.
- [ ] Remove the old build and Doxygen workflows, legacy matrix data, and flattening script after checking remaining callers. Do not recreate the old matrix or add eight compatibility jobs.
- [ ] Adapt ASL's build/test integration and repository settings to the standard workflow. The absence of old Release test jobs, benchmark registration, or an identical deployment environment is not itself an upstream gap.
- [ ] Verify C++20 builds, functional test execution, installation, documentation output, and version detection under the generated jobs. Keep package-manager/source-archive `CPP_LIBRARY_VERSION` overrides working.
- [ ] Configure Pages access and minimum necessary permissions for the standard deployment path. Add an upstream fix only for an actual failure or missing capability that cannot be handled by a small client/repository adjustment.

**Acceptance:** The generated cpp-library CI passes for ASL without parallel legacy workflows or bespoke compatibility machinery. Validate deployment with an appropriate authorized GitHub event; do not publish a release merely to test this migration.

### Task 10: Update guidance and close the migration

**Owner:** ASL. **Depends on:** Tasks 4 through 9.

**Files:** `readme.md`, release guidance where applicable, and remaining build/tooling files made redundant by the migration.

- [ ] Document the breaking release: C++20 minimum, selected target/package names, any include/layout changes, standard preset/task commands, and removal of old client tooling.
- [ ] Document explicit CPM configuration if the package and repository names differ. Update the CI badge and build/developer guidance for the generated workflow and templates.
- [ ] Remove redundant helpers, comments, and configuration; retain only ASL-specific code/dependency requirements and the necessary test adapter.
- [ ] Run the standard default/test/docs/install paths and generated CI. Use cpp-library's supplied tests for installed-package consumption.
- [ ] Compare with Task 1 to detect functional losses, not to enforce historical tooling compatibility. Verify required version/configuration macros and top-level versus embedded behavior.
- [ ] Record intentional changes and any genuine upstream issue/release dependencies. Do not leave a required capability broken or a proven blocker unresolved.

**Acceptance:** ASL is a conventional cpp-library client with working standard tooling, verified library behavior, and clear breaking-release migration guidance.

## Execution order

Task 1 is complete. Use Tasks 2 and 3 to minimize client and toolkit changes before Task 4; they do not automatically require upstream commits or a new release. If they establish a necessary toolkit change, land and pin that change before the client depends on it. Replace presets/tasks and CI in Tasks 7 and 9, then finish the release guidance and verification in Task 10.

Commit each independently verified deliverable separately when authorized. Task 1 records the baseline only; it does not authorize starting Task 2, commits, pushes, repository renaming, or release publication.
