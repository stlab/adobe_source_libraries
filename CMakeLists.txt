cmake_minimum_required(VERSION 3.29)
include(cmake/CPM.cmake)

CPMAddPackage("gh:stlab/cpp-library@7.4.1")
include("${cpp-library_SOURCE_DIR}/cpp-library.cmake")
cpp_library_enable_dependency_tracking()

project(asl CXX)

################################################################################

include(CTest)

if((CPP_LIBRARY_CXX_CLANG_TIDY OR CMAKE_CXX_CLANG_TIDY) AND
    CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    # GCC module-scan flags passed by CMake are rejected by clang-tidy:
    # https://github.com/llvm/llvm-project/issues/108455
    # Remove this after verifying the clang-tidy build with scanning enabled.
    set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
endif()

file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS
    RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/include/adobe"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/adobe/*.hpp"
)
file(GLOB SOURCES CONFIGURE_DEPENDS
    RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

set(ASL_TESTS
    adam_smoke/adam_smoke_test.cpp
    algorithm_compatibility_test.cpp
    algorithm_clamp_test.cpp
    algorithm_iterator_operations_test.cpp
    algorithm_median_test.cpp
    algorithm_minmax_test.cpp
    algorithm_select_test.cpp
    any_regular_serialization_test.cpp
    any_regular_test.cpp
    arg_stream_test.cpp
    closed_hash_test.cpp
    cmath_test.cpp
    conversion_test.cpp
    copy_on_write_test.cpp
    enum_ops_test.cpp
    equal_range_test.cpp
    erase_test.cpp
    eve_smoke/eve_smoke_test.cpp
    expression_parser_test.cpp
    fnv_test.cpp
    forest_smoke_test.cpp
    forest_test.cpp
    functional_test.cpp
    json_percentage_tolerance_test.cpp
    json/json_test.cpp
    lex_stream_test.cpp
    lower_bound_test.cpp
    md5/md5_test.cpp
    n_queens_test.cpp
    name_test.cpp
    name_smoke_test.cpp
    poly/poly_test.cpp
    property_model_eval/property_model_test.cpp
    reduction_test.cpp
    selection_test.cpp
    selection_compatibility_test.cpp
    serialization_test.cpp
    serializable/serializable_test.cpp
    sha_smoke_test.cpp
    sha_vectors_test.cpp
    stable_partition_selection_test.cpp
    to_string_test.cpp
    unicode_test.cpp
    virtual_machine_test.cpp
    xml_parser_test.cpp
    zuidgen_test.cpp
)

cpp_library_setup(
    DESCRIPTION "Adobe Source Libraries is a collection of C++ libraries."
    NAMESPACE adobe
    HEADERS ${HEADERS}
    SOURCES ${SOURCES}
    TESTS ${ASL_TESTS}
    SHARED_TEST_MAIN ON
    INSTALL_OPTION ASL_INSTALL
    DOCS_INPUTS
    docs/asl
    docs/doxygen_support_files
    docs/structure
    docs/tutorials
    DOCS_EXCLUDE_SYMBOLS detail implementation
    DOCS_OPTIONS
    "LAYOUT_FILE = \"${CMAKE_CURRENT_SOURCE_DIR}/docs/structure/DoxygenLayout.xml\""
    "HTML_EXTRA_FILES = \"${CMAKE_CURRENT_SOURCE_DIR}/docs/redirects/expression_language.html\" \"${CMAKE_CURRENT_SOURCE_DIR}/docs/redirects/web_glossary.html\""
    "EXCLUDE_PATTERNS = */implementation/*"
    "EXAMPLE_PATH = \"${CMAKE_CURRENT_SOURCE_DIR}/docs/examples\" \"${CMAKE_CURRENT_SOURCE_DIR}\""
    "IMAGE_PATH = \"${CMAKE_CURRENT_SOURCE_DIR}/docs/asl/images\" \"${CMAKE_CURRENT_SOURCE_DIR}/docs/asl/related/images\" \"${CMAKE_CURRENT_SOURCE_DIR}/docs/doxygen_support_files/images\" \"${CMAKE_CURRENT_SOURCE_DIR}/docs/tutorials/images\""
    [=[ALIASES = "associated_types=\par Associated Type(s)" "complexity=\par Complexity Guarantee(s)" "definitions=\par Definitions" "description=\par Description" "details=\par Details" "differences=\par Differences" "draft=Draft" "example=\par Example" "expression_semantics=\par Expression Semantics" "false=`false`" "invariants=\par Invariants" "model_of=\par Model Of" "models=\par Type(s) Modeling this Concept" "notation=\par Notation" "notes=\par Notes" "prelim=Preliminary" "promotes_to=\par Promotes To" "rationale=\par Rationale" "refinement_of=\par Refinement Of" "release=Released" "requirements=\par Requirements" "see_also=\par See Also" "see_only=\par See" "subpar=\par \em" "template_parameters=\par Template Parameters" "true=`true`" "tutorial=\par Tutorial" "type_requirements=\par Type Requirements" "valid_expressions=\par Valid Expressions" "zwj=<i></i>"]=]
    "EXTRACT_ALL = YES"
    "EXTRACT_STATIC = YES"
    "USE_MATHJAX = YES"
)

################################################################################
# Dependencies

# Keep the generated namespace independent of the release tag's availability.
set(ASL_STLAB_ALGORITHM_VERSION 4.0.1)
CPMAddPackage(
    NAME stlab-algorithm
    GITHUB_REPOSITORY stlab/stlab-algorithm
    VERSION ${ASL_STLAB_ALGORITHM_VERSION}
    GIT_TAG 04501237fd5bdc87b4fb14524dcc1163e0276eea
    OPTIONS "CPP_LIBRARY_VERSION_stlab-algorithm ${ASL_STLAB_ALGORITHM_VERSION}"
)

# Pin the release commit and set the version independently of Git tags.
set(ASL_FOREST_VERSION 4.0.1)
CPMAddPackage(
    NAME stlab-forest
    VERSION ${ASL_FOREST_VERSION}
    GITHUB_REPOSITORY stlab/stlab-forest
    GIT_TAG be2b03e5bc176f6abdaa4f6d71854dc710110cb1
    OPTIONS "CPP_LIBRARY_VERSION_stlab-forest ${ASL_FOREST_VERSION}"
)

set(ASL_BOOST_COMPONENTS
    system signals2 range multiprecision date_time
    concept_check config core function_types fusion iterator mpl utility
)
# https://github.com/stlab/stlab-copy-on-write/releases
CPMAddPackage("gh:stlab/stlab-copy-on-write@1.1.1")

# https://github.com/stlab/stlab-enum-ops/releases
CPMAddPackage("gh:stlab/stlab-enum-ops@1.2.0")

# https://github.com/boostorg/boost/releases
CPMAddPackage(
    NAME Boost
    VERSION 1.93.0
    SYSTEM YES
    FIND_PACKAGE_ARGUMENTS CONFIG
    URL https://github.com/boostorg/boost/releases/download/boost-1.93.0/boost-1.93.0-cmake.7z
    URL_HASH SHA256=94592361d0d88ee0f623d273369e7dfaab9eb635febbc132ba86ac9ecced4553
)

function(target_link_boost target)
    foreach(component IN LISTS ASL_BOOST_COMPONENTS)
        set(install_link "$<INSTALL_INTERFACE:$<1:Boost::${component}>>")
        cpp_library_map_dependency("${install_link}"
            "Boost 1.93.0 CONFIG COMPONENTS ${component}")
        target_link_libraries(${target} PUBLIC
            "$<BUILD_INTERFACE:Boost::${component}>" "${install_link}")
    endforeach()
    cpp_library_map_dependency("$<INSTALL_INTERFACE:stlab::$<1:algorithm>>"
        "stlab-algorithm ${ASL_STLAB_ALGORITHM_VERSION}")
    cpp_library_map_dependency("$<INSTALL_INTERFACE:stlab::$<1:forest>>"
        "stlab-forest ${ASL_FOREST_VERSION}")
    target_link_libraries(${target} PUBLIC
        stlab::copy-on-write stlab::enum-ops
        $<BUILD_INTERFACE:stlab::algorithm>
        $<INSTALL_INTERFACE:stlab::$<1:algorithm>>
        $<BUILD_INTERFACE:stlab::forest>
        $<INSTALL_INTERFACE:stlab::$<1:forest>>)
endfunction(target_link_boost)

file(MAKE_DIRECTORY "${PROJECT_BINARY_DIR}/include/adobe")
configure_file(
    "${PROJECT_SOURCE_DIR}/include/adobe/config.hpp.in"
    "${PROJECT_BINARY_DIR}/include/adobe/config.hpp"
    @ONLY
)

target_sources(asl PUBLIC
    FILE_SET headers
    TYPE HEADERS
    BASE_DIRS "${PROJECT_BINARY_DIR}/include"
    FILES "${PROJECT_BINARY_DIR}/include/adobe/config.hpp"
)
target_include_directories(asl BEFORE PUBLIC
    "$<BUILD_INTERFACE:${PROJECT_BINARY_DIR}/include>"
)

target_link_boost(asl)
target_compile_definitions(asl PUBLIC
    ADOBE_STD_SERIALIZATION
    BOOST_RANGE_ENABLE_CONCEPT_ASSERT=0
)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_definitions(asl PUBLIC ADOBE_FNV_NO_BIGINTS)
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR
    CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
    if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
        target_compile_options(asl PUBLIC /clang:-fconstexpr-depth=1024)
    else()
        target_compile_options(asl PUBLIC -fconstexpr-depth=1024)
    endif()
endif()

if(MSVC)
    target_compile_definitions(asl PUBLIC NOMINMAX)
endif()

if(PROJECT_IS_TOP_LEVEL AND BUILD_TESTING)
    add_subdirectory(tests)
    foreach(test_source IN LISTS ASL_TESTS)
        get_filename_component(test_target "${test_source}" NAME_WE)
        if(TARGET "${test_target}")
            # Existing ASL tests intentionally exercise the deprecated migration adapters.
            target_compile_options("${test_target}" PRIVATE
                $<$<CXX_COMPILER_ID:MSVC>:/wd4996>
                $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wno-deprecated-declarations>)
            target_include_directories("${test_target}" PRIVATE "${PROJECT_SOURCE_DIR}/tests/support")
        endif()
    endforeach()
    if(MSVC)
        get_target_property(fnv_clang_tidy fnv_test CXX_CLANG_TIDY)
        if(fnv_clang_tidy)
            # Clang 21/22 lose Boost uint128_t's limb bound on the MSVC ABI.
            # https://github.com/llvm/llvm-project/issues/254256
            # Remove when the Windows FNV analysis passes without this exclusion.
            list(APPEND fnv_clang_tidy "--checks=-clang-analyzer-security.ArrayBound")
            set_property(TARGET fnv_test PROPERTY CXX_CLANG_TIDY "${fnv_clang_tidy}")
        endif()
    endif()
endif()
