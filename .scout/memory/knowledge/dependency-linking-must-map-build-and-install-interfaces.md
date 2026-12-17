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
  - "CMakeLists.txt:109-145"
  - "CMakeLists.txt:164"
  - "tests/CMakeLists.txt:43"
  - "include/adobe/copy_on_write.hpp:13-26"
relationships:
  - type: extends
    target: "CMake build: cpp-library client with globbed sources and generated config.hpp"
tags: ["dependencies", "boost", "target-link-boost", "asl-boost-components", "cpp-library-map-dependency", "copy-on-write", "enum-ops", "install"]
tier: knowledge
source: inferred
---

# Dependency linking must map build and install interfaces

ASL's public dependencies are Boost 1.93.0 (CPM archive with SHA256, `SYSTEM YES`), stlab-copy-on-write 1.1.1, and stlab-enum-ops 1.2.0, linked PUBLIC by the `target_link_boost(asl)` function in CMakeLists.txt. Each link is written twice: `$<BUILD_INTERFACE:Boost::x>` for in-tree builds and an `$<INSTALL_INTERFACE:...>` expression registered with `cpp_library_map_dependency(... "Boost 1.93.0 CONFIG COMPONENTS x")` so the installed package's config emits the right `find_dependency`. Enabled by `cpp_library_enable_dependency_tracking()`.

To use a new Boost library from asl, add its component to `ASL_BOOST_COMPONENTS`; adding only a `target_link_libraries` breaks installed consumers. Test-only programs may link extra Boost targets directly (property_model_eval links Boost::program_options). Bumping a version means updating both the CPMAddPackage and the mapped version string. `adobe::copy_on_write<T>` is now just an alias for `stlab::copy_on_write<T>`, and the old enum_ops header was replaced by stlab enum-ops.

Aliases / also known as: target_link_boost, ASL_BOOST_COMPONENTS, cpp_library_map_dependency, Boost, stlab-copy-on-write, stlab-enum-ops, install interface
