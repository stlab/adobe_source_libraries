# Adobe Source Libraries

[![Build and Tests][ci-badge]][ci-link]
[![Documentation][docs-badge]][docs-link]
[![License][license-badge]][license-link]

ASL provides peer-reviewed and portable C++ source libraries. The libraries are intended to be widely useful, leveraging and extending both the C++ Standard Library and the Boost Libraries.

[ci-badge]: https://github.com/stlab/adobe_source_libraries/actions/workflows/ci.yml/badge.svg
[ci-link]: https://github.com/stlab/adobe_source_libraries/actions/workflows/ci.yml
[docs-badge]: https://img.shields.io/badge/docs-github%20pages-blue
[docs-link]: https://stlab.github.io/adobe_source_libraries/
[license-badge]: https://img.shields.io/badge/license-BSL%201.0-blue.svg
[license-link]: https://github.com/stlab/adobe_source_libraries/blob/main/LICENSE

## Using ASL

ASL requires C++20 or later. To use an installed package, link the
`adobe::asl` target:

```cmake
find_package(adobe-asl CONFIG REQUIRED)
target_link_libraries(application PRIVATE adobe::asl)
```

For a source dependency, give CPM the package and repository names explicitly:

```cmake
CPMAddPackage(
    NAME adobe-asl
    GITHUB_REPOSITORY stlab/adobe_source_libraries
    VERSION ASL_VERSION
    GIT_TAG ASL_REVISION
)
target_link_libraries(application PRIVATE adobe::asl)
```

Replace `ASL_VERSION` and `ASL_REVISION` with a compatible release version and
its tag or immutable commit, and replace `application` with your target.
The same `adobe::asl` target is available after `add_subdirectory`.

## Migrating to C++20

The C++20 release removes C++17 support and the previous build presets,
VS Code tasks, and CI workflows. Use the generated cpp-library tooling instead.
Tests use doctest rather than Boost.Test.

Public headers move from the checkout's `adobe` directory to `include/adobe`;
headers that remain keep their `#include <adobe/...>` spellings and the `adobe`
namespace. Deprecated headers and APIs listed here are removed.
Link `adobe::asl` rather than adding the checkout root to the include path.
For non-CMake builds, include both the source `include` directory and the
build's generated `include` directory, with the generated directory first.

Update uses of the removed headers and APIs:

| Removed header or API | Replacement |
| --- | --- |
| `<adobe/function.hpp>`, `adobe::function` | `std::function` from `<functional>` |
| `<adobe/enum_ops.hpp>`, `ADOBE_DEFINE_BITSET_OPS`, `ADOBE_DEFINE_ARITHMETIC_OPS` | `<stlab/enum_ops.hpp>` with `stlab_enable_bitmask_enum` or `stlab_enable_arithmetic_enum` customization declarations returning `std::true_type` |
| `<adobe/algorithm/pin.hpp>`, `pin`, `pin_safe` | `clamp`, `clamp_unordered` from `<adobe/algorithm/clamp.hpp>`; change argument order from `(min, x, max)` to `(x, min, max)` |
| `<adobe/container/std_fwd.hpp>` | Include the standard container headers directly: `<deque>`, `<list>`, `<map>`, `<set>`, or `<vector>` |
| `adobe::element<I, T>` | `std::tuple_element<I, T>` |
| `adobe::transposer`, `adobe::f_transpose` | `adobe::transpose` from `<adobe/functional.hpp>` |
| `adobe::construct(p)`, `adobe::construct(p, x)` | `adobe::construct_at(p)`, `adobe::construct_at(p, x)` from `<adobe/memory.hpp>` |
| `adobe::name_t::fast_sort` | `adobe::name_t::fast_compare{}`; ordering compares pointers rather than hashes and is not lexicographical |
| `format_stream_error(std::istream&, const stream_error_t&)` | `format_stream_error(const stream_error_t&)` from `<adobe/istream_fwd.hpp>` |

`<adobe/thread_id.hpp>`, `<adobe/sheet.hpp>`, and `ADOBE_IS_DEPRECATED_ERROR`
are removed without replacements. The first two headers contained disabled
implementations or concept-only declarations.

Set `CPP_LIBRARY_VERSION_asl` when building a source archive without Git
version information. When ASL is the top-level project, the legacy
`CPP_LIBRARY_VERSION` override is also supported.

## Building

```bash
cmake --preset default
cmake --build --preset default
```

To build and run the tests:

```bash
cmake --preset test
cmake --build --preset test
ctest --preset test
```

To build and install ASL:

```bash
cmake --preset install
cmake --build --preset install
cmake --install build/install --prefix INSTALL_PREFIX
```

Replace `INSTALL_PREFIX` with the installation directory. The install preset
prefers installed dependencies before fetching sources. Embedded builds leave
installation disabled unless you set `ASL_INSTALL=ON`.

To build the documentation, install Doxygen 1.13.1 or later and run:

```bash
cmake --preset docs
cmake --build --preset docs
```

Open `build/docs/html/index.html` to browse the site. Formula rendering uses
MathJax from jsDelivr and requires network access. The toolkit's layout uses a
Reference index at `topics.html`; older links to `modules.html` need updating.

Documentation sources, examples, and image assets are in `docs/`. Its
`index.html` redirects to the generated local site in `build/docs/html/`.

The documentation includes undocumented API members using Doxygen's
`EXTRACT_ALL` setting. Doxygen therefore disables undocumented-member warnings.
Documentation syntax warnings remain enabled and fail the build; the toolkit
disables layout-file warnings because its layout uses Doxygen defaults for
omitted entries.

The `init` preset overwrites toolkit-managed files, including the CI workflow.
Save local changes before running it, then restore the `.worktrees/` entry in
`.gitignore`, the SHA-vector whitespace attribute in `.gitattributes`, and the
`github-pages` environment in the CI workflow's `docs` job. The environment
enforces deployment protection rules; see
[cpp-library issue 69](https://github.com/stlab/cpp-library/issues/69).

## Slack

A Slack team has been set up to discuss all things ASL. If you would like an invitation, please open an issue with your email address.
