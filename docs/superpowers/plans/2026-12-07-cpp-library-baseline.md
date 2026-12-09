# ASL cpp-library migration baseline

Task 1 is complete for the C++20 migration scope. This baseline gives maintainers the configured target contract, test registrations, documentation inputs, workflow differences, and verification results before changing the product build.

The migration plan supersedes this baseline's earlier compatibility assumptions: this is a breaking release that replaces CI, CMake presets, and VS Code tasks with cpp-library's setup. Observed old names, matrices, registrations, styling, and configuration details are evidence, not requirements to preserve.

The [machine-readable snapshot](2026-12-07-cpp-library-baseline.json) contains the exact 46 ASL target names, 41 library compilation units, test commands and properties, configured target commands, compiler flags, 303 Doxygen template settings, and existing CI job results. Paths in that snapshot use `<SOURCE_DIR>` and `<BINARY_DIR>` placeholders.

## Revision and verification scope

The captured revisions are:

| Input | Revision |
| --- | --- |
| ASL source | `d773f04695b5df74feda622dee456027fdaf3350` |
| ASL's cpp-library 5.4.1 dependency | `9750aa5e283f3fbeb209806808802afa4a610de4` |
| cpp-library reference checkout used for migration planning | `b0b096964a93561c7dd1586fa7b0efdf5f077aab` |

Fresh local runs on 2026-12-07 used Windows x64, MSVC 19.52.37029.0, CMake 4.3.1-msvc1, and Ninja 1.13.2. Both build directories started without a CMake cache. Dependency source downloads were shared through the existing preset's CPM cache.

The migration drops C++17 support. No C++17 build was run for this baseline, and no product CMake, preset, workflow, header, or source file was changed during Task 1.

## Build and test results

The fresh local results are:

| Configuration | Configure | Build | Tests | Result |
| --- | --- | --- | --- | --- |
| C++20 Debug, MSVC x64 | Pass | Pass | 42/42 | No failures or skips |
| C++20 Release, MSVC x64 | Pass | Pass | 44/44 | No failures or skips |
| C++20 Release, `CPP_LIBRARY_VERSION=9.8.7`, tests off | Pass | Not run | 0 registered | Version override and target gating verified |

CTest used a 300-second per-test timeout; no test reached it. Release ran both `dictionary_benchmark` and `sha_benchmark`.

The [existing CI run for the exact ASL revision](https://github.com/stlab/adobe_source_libraries/actions/runs/47586776037) completed successfully on 2026-12-06. All 12 matrix jobs passed, including C++20 Release on GCC, Clang, AppleClang, and MSVC. This is historical exact-revision evidence, not a workflow triggered by Task 1.

The recorded platform coverage is:

| Compiler family | Fresh local C++20 coverage | Existing exact-revision C++20 coverage |
| --- | --- | --- |
| GCC, Linux | Not available on this Windows host | Release passed |
| Clang, Linux | Not available on this Windows host | Release passed |
| AppleClang, macOS | Not available on this Windows host | Release passed |
| MSVC, Windows | Debug and Release passed | Release passed |

The legacy matrix has four C++20 Release entries and eight C++17 entries. The migration replaces that matrix with the toolkit's standard CI rather than converting it into a bespoke eight-entry matrix. The historical results remain useful evidence, but do not define the replacement job set.

No documentation build, Pages deployment, shared-library build, or installed-package consumption test was run.

## Configured library contract

The configured ASL target is:

| Property | Observed value |
| --- | --- |
| Project | `adobe-source-libraries` |
| Library target | `asl` |
| Target type | `STATIC_LIBRARY` with this configuration |
| Artifact | `source\asl.lib` in each build directory |
| Owned targets | One library and 45 executables |
| Library compilation units | 41 `.cpp` files |
| Public include search order | Build root first, then the source root, declared as `source\..` |
| Public definitions | `ADOBE_STD_SERIALIZATION`, `BOOST_RANGE_ENABLE_CONCEPT_ASSERT=0`, `ADOBE_STD_THREAD_LOCAL` |
| MSVC public options | `/DNOMINMAX`, `/permissive-`, `/Zc:__cplusplus` |
| MSVC private options | `/W4`, `/WX` |
| Selected standard | C++20 in both configured compile groups |
| Runtime selection | Debug `/MDd`; Release `/MD` |

The direct public link requirements, in declaration order, are:

```text
Boost::system
Boost::signals2
Boost::range
Boost::multiprecision
Boost::date_time
stlab::copy-on-write
stlab::enum-ops
```

The final `${CMAKE_THREAD_LIBS_INIT}` argument expands to an empty value on this Windows host. Do not mistake that observation for a portable absence of a threading requirement.

The source also declares `ADOBE_FNV_NO_BIGINTS` for GNU and `-fconstexpr-depth=1024` plus `-ftemplate-depth=1024` for Clang/AppleClang (`source\CMakeLists.txt:24-34`). These are source-backed platform conditions, not flags exercised by the local MSVC runs.

The effective MSVC compile definitions also include the transitive Boost container, date-time, and random static-link/no-autolink definitions. The JSON snapshot records them separately from ASL's direct public definitions.

### Generated configuration header

`source\CMakeLists.txt:1-16` generates `adobe\config.hpp` in the build tree and puts that tree first on the public include path.

Both normal configurations produce:

```text
ADOBE_VERSION_MAJOR = 2
ADOBE_VERSION_MINOR = 0
ADOBE_VERSION_SUBMINOR = 5
ADOBE_VERSION = 200005
```

The encoding is `major * 100000 + minor * 100 + subminor`. A separate configure-only run with `CPP_LIBRARY_VERSION=9.8.7` produces `9`, `8`, and `7`, encoding `900807`.

The template also supplies `ADOBE_IS_DEPRECATED_ERROR`, platform-selection macros, the compiler-selection include, and the `ASL_CPP_VERSION`, `ASL_CPP_VERSION_LESS_THAN`, and `ASL_CPP_VERSION_AT_LEAST` helpers. Moving generation must preserve these facilities; dropping C++17 support does not itself authorize deleting unrelated configuration macros.

With `BUILD_TESTING=OFF`, `asl` still exists, all 45 ASL executable targets are absent, and CTest registers zero tests. The Boost include-library acquisition list still contains `test` and `program_options`; eliminating unnecessary test-only acquisition belongs to Tasks 5 and 6.

## Test-registration contract

The snapshot records every command and working directory rather than inferring them from target names.

The behavior-sensitive cases are:

| Case | Observed registration |
| --- | --- |
| `adam_smoke_test_rtd` | Runs `adam_smoke_test.exe` with the source-tree `test\adam_smoke\rtd.adm` argument, from the build-tree `test\adam_smoke` directory |
| `json` | One executable compiling both `any_json_helper.cpp` and `asl_json_helper.cpp` |
| `adam_tutorial` | Built in both configurations but not registered with CTest |
| `dictionary_benchmark` | Registered only when CTest selects Release |
| `sha_benchmark` | Registered only when CTest selects Release |
| Other tests | 42 common registrations, including the smoke test and JSON executable |

**Existing CI coverage observation:** The old workflow invokes `ctest --output-on-failure` without selecting a configuration. Against the Release build directory, that command exposes only 42 tests. `ctest -C Release` exposes and successfully runs all 44. This remains relevant if the client keeps those registrations; it does not require adding Release test jobs or custom presets to the toolkit's generated setup.

## Previously unindexed inputs

These inputs were retrieved as versioned GitHub content, not inferred from Scout search results. They remain **UNINDEXED** source evidence. Their Git blob IDs match the corresponding local Git index entries:

| Input | Git blob |
| --- | --- |
| ASL `adobe\config.hpp.in` | `8374445b0d5e10eaaf08c13b0a95076c66900931` |
| ASL `documentation\doxyfile.in` | `c3484d3695b20355575564593fabf9a04e4f33cf` |
| Reference cpp-library `templates\.github\workflows\ci.yml.in` | `e76aba3399780ca59f598a782969ca9f98c0a4c4` |

The ASL files were read at the ASL source revision recorded here; the workflow was read at the separate cpp-library reference revision. Do not attribute that reference workflow's behavior to the pinned 5.4.1 release without checking it.

### Documentation settings and assets

The Doxygen template's inputs are `documentation\structure\news.dox`, `adobe`, and these documentation directories: `asl`, `doxygen_support_files`, `examples`, `performance`, `structure`, `templates`, `tutorials`, and `widget_lib`.

Examples resolve against `documentation\examples` and the source root. Image lookup covers `documentation\asl\images`, `documentation\asl\related\images`, `documentation\doxygen_support_files\images`, `documentation\doxygen_support_files\include`, and `documentation\tutorials\images`.

The recorded settings relevant to the documentation migration include:

- The full custom alias list includes concept/requirements sections and status aliases referencing `status_info.html`; retain only aliases or equivalent rendering needed by maintained documentation.
- Input traversal is recursive, file patterns are broad, and `detail` and `implementation` are excluded.
- HTML output is in `html`, uses the light theme, and includes both `doxygen-awesome.css` and `doxygen-awesome-sidebar-only.css`. The ASL producer pins theme version 2.4.2; that theme/version is not a migration constraint.
- Extraction/preprocessing settings include `EXTRACT_ALL=YES`, `JAVADOC_AUTOBRIEF=NO`, `ENABLE_PREPROCESSING=YES`, `MACRO_EXPANSION=YES`, and `EXPAND_ONLY_PREDEF=YES`.
- Warning settings are `WARN_IF_UNDOCUMENTED=YES`, `WARN_IF_DOC_ERROR=YES`, and `WARN_AS_ERROR=FAIL_ON_WARNINGS_PRINT`; the migration prefers the shared template's policy unless a functional need justifies a delta.
- Other settings include `GENERATE_LATEX=NO`, `GENERATE_XML=NO`, `HAVE_DOT=NO`, and empty `HTML_EXTRA_FILES` and `LAYOUT_FILE` values.

The template's predefined macros include `__STDC_LIMIT_MACROS`, `ADOBE_DNG_VERSION=1070`, `DOXYGEN_ONLY=1`, `INCLUDE_ASL_SERIALIZATION=1`, and `DEBUG=1`. It also hardcodes documentation-only `ADOBE_SOURCE_Libraries_VERSION_*` values for version 1.43.0. Those values differ from the configured ASL version 2.0.5. Task 8 must explicitly derive or retire them; this baseline records the discrepancy rather than silently treating them as current version metadata.

The snapshot contains every parsed assignment, including the full aliases and continuation values. It records the template, not a generated Doxyfile or a successful documentation build.

### Reference toolkit workflow

The inspected reference client workflow generates four compiler-family jobs. Each runs the `test` preset, which configures Debug, and separately builds and installs the `default` Release preset. It does not run the suite against that Release build.

It also supplies an installed-package `find_package` configuration check, a Linux clang-tidy job, and release-published documentation deployment to Pages using `build/docs/html`. Its installed-package check is toolkit-provided; do not duplicate it with an ASL-specific consumption suite.

The reference template differs in Release test coverage and does not declare the old ASL docs job's `github-pages` environment. Neither difference is an automatic toolkit gap or a requirement to customize the replacement. Both workflows also omit explicit tag-history checkout settings, so Task 9 must verify version correctness under the standard setup rather than assume tags are present.

## Existing failures and limitations

There are no failing local build or test cases in the C++20 Debug/Release baseline.

CMake emits developer-policy warnings for CMP0102, CMP0128, CMP0156, CMP0179, CMP0181, and CMP0200 in ASL, Boost, and toolchain modules. Both builds succeed, and neither build log contains an MSVC compiler/linker warning identifier. Keep these configuration warnings distinguishable from future migration regressions; they were not suppressed or repaired in Task 1.

The first developer-environment setup reported that `vswhere.exe` was not on `PATH`, but the configured compiler was verified as Hostx64/x64. Subsequent build/setup commands included the Visual Studio Installer directory on `PATH`. This was a process-environment adjustment, not a repository workaround.

The unavailable fresh Linux/macOS runs remain baseline limitations; Task 9 validates the toolkit's generated jobs rather than reproducing every old configuration. Documentation generation/deployment belongs to Tasks 8 and 9. Neither limitation is reported as a successful test here.

## Reproduce the local baseline

From the source root in an x64 Visual Studio developer shell, run:

```powershell
cmake --preset test -B build\cpp-library-baseline-debug `
  -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_STANDARD=20
cmake --build build\cpp-library-baseline-debug --parallel 4
ctest --test-dir build\cpp-library-baseline-debug -C Debug `
  --output-on-failure --timeout 300

cmake --preset test -B build\cpp-library-baseline-release `
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=20
cmake --build build\cpp-library-baseline-release --parallel 4
ctest --test-dir build\cpp-library-baseline-release -C Release `
  --output-on-failure --timeout 300
```

For version-override and tests-off inspection, run:

```powershell
cmake --preset test -B build\cpp-library-baseline-version `
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_STANDARD=20 `
  -DBUILD_TESTING=OFF -DCPP_LIBRARY_VERSION=9.8.7
```

To inspect exact registrations, use `ctest --show-only=json-v1` with the same build directory and `-C` selection. The target snapshot was collected using CMake File API `codemodel` v2, `cache` v2, and `toolchains` v1 requests, plus `--trace-expand --trace-format=json-v1` restricted to the root and source `CMakeLists.txt` files.

Raw configure/build/test logs, CTest inventories, traces, and JUnit results are retained in the session's `files\cpp-library-baseline` directory. The checked-in-ready Markdown and JSON files preserve the baseline without relying on those machine-local logs.
