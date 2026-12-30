---
title: "Dependency linking must map build and install interfaces"
entity_type: discovery
confidence: 0.75
created: 2026-12-17T17:53:48Z
last_accessed: 2026-12-17T17:53:48Z
last_reinforced: 2026-12-17T17:53:48Z
access_count: 1
sources:
  - "CMakeLists.txt:6"
  - "CMakeLists.txt:109-147"
  - "CMakeLists.txt:149-167"
  - "CMakeLists.txt:186"
  - "tests/CMakeLists.txt:43-47"
  - "include/adobe/copy_on_write.hpp:13-26"
relationships:
  - type: extends
    target: "CMake build: cpp-library client with globbed sources and generated config.hpp"
tags: ["dependencies", "boost", "target-link-boost", "asl-boost-components", "cpp-library-map-dependency", "copy-on-write", "enum-ops", "stlab-algorithm", "stlab-forest", "install"]
tier: knowledge
source: inferred
---

# Dependency linking must map build and install interfaces

`target_link_boost(asl)` links Boost, stlab-copy-on-write, stlab-enum-ops, stlab-algorithm, and stlab-forest publicly. Boost, Algorithm, and Forest use separate `BUILD_INTERFACE` and `INSTALL_INTERFACE` links. `cpp_library_map_dependency` maps each install link to the package name and version for the generated `find_dependency` call. `cpp_library_enable_dependency_tracking()` enables this tracking.

Add Boost components used by ASL to `ASL_BOOST_COMPONENTS` so the build links and package dependencies stay in sync. Test programs can link extra Boost targets directly; for example, `property_model_eval` links `Boost::program_options`. When updating Boost, update both the CPM archive declaration and the mapped version.

When updating Forest, set `ASL_FOREST_VERSION` and `GIT_TAG` to the version and commit of the same release. The version variable sets the CPM package version, the generated namespace version, and the mapped package requirement. Algorithm uses the same pattern with `ASL_STLAB_ALGORITHM_VERSION`.

`adobe::copy_on_write<T>` is an alias for `stlab::copy_on_write<T>`. The old Adobe enum-ops header was replaced by stlab-enum-ops.

Aliases / also known as: target_link_boost, ASL_BOOST_COMPONENTS, cpp_library_map_dependency, Boost, stlab-copy-on-write, stlab-enum-ops, stlab-algorithm, stlab-forest, install interface
