---
title: "Public dependency targets and cpp-library tracking"
entity_type: discovery
confidence: 0.75
created: 2026-12-17T17:53:48Z
last_accessed: 2026-12-17T17:53:48Z
last_reinforced: 2026-12-17T17:53:48Z
access_count: 1
sources:
  - "CMakeLists.txt:4-6"
  - "CMakeLists.txt:103-151"
  - "tests/CMakeLists.txt:30-34"
  - "include/adobe/copy_on_write.hpp:13-26"
  - "https://github.com/stlab/cpp-library/blob/v7.4.1/cmake/cpp-library-install.cmake#L40-L96"
relationships:
  - type: extends
    target: "CMake build: cpp-library client with globbed sources and generated config.hpp"
tags: ["dependencies", "boost", "target-link-libraries", "public-dependencies", "asl-boost-components", "cpp-library-tracking", "copy-on-write", "enum-ops", "stlab-algorithm", "stlab-forest"]
tier: knowledge
source: inferred
---

# Public dependency targets and cpp-library tracking

ASL exposes its dependencies through direct `PUBLIC` links on `asl`. Maintainers use this page to keep those targets and dependency pins consistent.

`ASL_BOOST_COMPONENTS` becomes `ASL_BOOST_TARGETS`, a list of `Boost::` targets. `target_link_libraries(asl PUBLIC ...)` links that list with `stlab::copy-on-write`, `stlab::enum-ops`, `stlab::algorithm`, and `stlab::forest`. Consumers of `adobe::asl` receive these transitive dependencies.

`cpp_library_enable_dependency_tracking()` runs before `project()`. cpp-library 7.4.1 generates package requirements from public target links and dependency metadata. These targets need no separate `BUILD_INTERFACE`/`INSTALL_INTERFACE` links or ASL-specific dependency mappings.

## Update dependency declarations

For dependency changes, edit the corresponding declarations in `CMakeLists.txt`:

- Add Boost components used by ASL to `ASL_BOOST_COMPONENTS`. When updating Boost, update the CPM `VERSION`, archive `URL`, and `URL_HASH` together.
- For Forest, keep `ASL_FOREST_VERSION` and `GIT_TAG` on the version and commit of the same release. The version variable supplies the CPM package version and `CPP_LIBRARY_VERSION_stlab-forest`, which controls the generated namespace.
- For Algorithm, keep `ASL_STLAB_ALGORITHM_VERSION` and `GIT_TAG` consistent in the same way. The version variable supplies `CPP_LIBRARY_VERSION_stlab-algorithm`.

Test programs can link extra Boost targets directly; `property_model_eval` links `Boost::program_options`. Configure and build the `test` preset, then run `ctest --preset test` to verify dependency changes.

`adobe::copy_on_write<T>` is an alias for `stlab::copy_on_write<T>`. The old Adobe enum-ops header was replaced by stlab-enum-ops.

Aliases / also known as: target_link_libraries, PUBLIC dependencies, ASL_BOOST_COMPONENTS, ASL_BOOST_TARGETS, cpp_library_enable_dependency_tracking, Boost, stlab-copy-on-write, stlab-enum-ops, stlab-algorithm, stlab-forest
