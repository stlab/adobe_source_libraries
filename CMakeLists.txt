cmake_minimum_required(VERSION 3.29)
include(cmake/CPM.cmake)

# cpp-library 7.0.0 omits mapped install dependencies:
# https://github.com/stlab/cpp-library/pull/68
# Use a release containing the fix after verifying installed dependency metadata.
CPMAddPackage(
    NAME cpp-library
    VERSION 7.0.0
    GITHUB_REPOSITORY stlab/cpp-library
    GIT_TAG 4ea68da3fd0cdb42af9505fe93b66f0e1a1b0559
)
include("${cpp-library_SOURCE_DIR}/cpp-library.cmake")
cpp_library_enable_dependency_tracking()

project(asl CXX)

################################################################################

if(PROJECT_IS_TOP_LEVEL)
    include(CTest)
endif()

if(WIN32)
    set(CMAKE_OBJECT_PATH_MAX 500)
endif()

################################################################################
# Dependencies

option(ASL_INSTALL "Install ASL" ${PROJECT_IS_TOP_LEVEL})

set(ASL_BOOST_COMPONENTS
    system signals2 range multiprecision date_time
    concept_check config core function_types fusion iterator mpl utility
)
# https://github.com/stlab/copy-on-write/releases
CPMAddPackage("gh:stlab/copy-on-write@1.1.1")

# https://github.com/stlab/enum-ops/releases
CPMAddPackage(gh:stlab/enum-ops@1.2.0)

# https://github.com/boostorg/boost/releases
if(PROJECT_IS_TOP_LEVEL)
    # Avoid Boost.Locale's CMake 4.5 source_group error in standalone builds.
    # https://github.com/boostorg/locale/issues/274
    # Remove this restriction after upgrading to Boost 1.93 and verifying configuration.
    set(BOOST_INCLUDE_LIBRARIES
        "system;signals2;range;multiprecision;date_time;program_options"
        CACHE STRING "Boost libraries used by ASL")
endif()

CPMAddPackage(
    NAME Boost
    VERSION 1.91.0
    FIND_PACKAGE_ARGUMENTS CONFIG
    URL https://github.com/boostorg/boost/releases/download/boost-1.91.0-1/boost-1.91.0-1-cmake.7z
    URL_HASH SHA256=29c7d4f4ac36ad853b6765d03571ea60d90286775df026b4efd9f3281131972b
    OPTIONS
    "BOOST_ENABLE_CMAKE ON"
    "CMAKE_CXX_CLANG_TIDY ;"
)

function(target_link_boost target)
    foreach(component IN LISTS ASL_BOOST_COMPONENTS)
        set(install_link "$<INSTALL_INTERFACE:$<1:Boost::${component}>>")
        cpp_library_map_dependency("${install_link}"
            "Boost 1.91.0 CONFIG COMPONENTS ${component}")
        target_link_libraries(${target} PUBLIC
            "$<BUILD_INTERFACE:Boost::${component}>" "${install_link}")
    endforeach()
    set(install_link "$<INSTALL_INTERFACE:$<1:stlab::copy-on-write>>")
    cpp_library_map_dependency("${install_link}" "stlab-copy-on-write 1.1.1 CONFIG")
    target_link_libraries(${target} PUBLIC
        "$<BUILD_INTERFACE:stlab::copy-on-write>" "${install_link}")
    set(install_link "$<INSTALL_INTERFACE:$<1:stlab::enum-ops>>")
    cpp_library_map_dependency("${install_link}" "stlab-enum-ops 1.2.0 CONFIG")
    target_link_libraries(${target} PUBLIC
        "$<BUILD_INTERFACE:stlab::enum-ops>" "${install_link}")
endfunction(target_link_boost)

file(GLOB_RECURSE HEADERS CONFIGURE_DEPENDS
    RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/include/adobe"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/adobe/*.hpp"
)
# Keep pin.hpp public; its version-gated deprecation error makes standalone
# verification inappropriate.
set_source_files_properties(
    "${CMAKE_CURRENT_SOURCE_DIR}/include/adobe/algorithm/pin.hpp"
    PROPERTIES SKIP_LINTING ON
)
file(GLOB SOURCES CONFIGURE_DEPENDS
    RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

set(ASL_TESTS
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
    expression_parser_test.cpp
    fnv_test.cpp
    forest_smoke_test.cpp
    forest_test.cpp
    functional_test.cpp
    json_percentage_tolerance_test.cpp
    lex_stream_test.cpp
    lower_bound_test.cpp
    n_queens_test.cpp
    name_test.cpp
    name_smoke_test.cpp
    poly/poly_test.cpp
    reduction_test.cpp
    selection_test.cpp
    serialization_test.cpp
    sha_smoke_test.cpp
    sha_vectors_test.cpp
    stable_partition_selection_test.cpp
    to_string_test.cpp
    unicode_test.cpp
    virtual_machine_test.cpp
    xml_parser_test.cpp
)

function(asl_apply_test_options target)
    target_include_directories(${target} PRIVATE "${PROJECT_SOURCE_DIR}/tests/support")

    if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        target_compile_options(${target} PRIVATE /W4 /WX)
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND WIN32)
        target_compile_options(${target} PRIVATE
            /W4 /WX /EHsc /DNOMINMAX
            -Wno-unused-variable
            -Wno-unknown-pragmas
            -Wno-uninitialized
            -Wno-return-type
            -Wno-unused-function
            -Wno-unused-local-typedefs
            -Wno-unused-parameter
        )
    else()
        target_compile_options(${target} PRIVATE
            -Wno-unused-variable
            -Wno-unknown-pragmas
            -Wno-uninitialized
            -Wno-return-type
            -Wno-unused-function
            -Wno-unused-local-typedefs
            -Wno-unused-parameter
        )
    endif()

    if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        target_compile_options(${target} PRIVATE -Wno-unused-comparison)
    endif()
endfunction()

cpp_library_setup(
    DESCRIPTION "Adobe Source Libraries is a collection of C++ libraries."
    NAMESPACE adobe
    HEADERS ${HEADERS}
    SOURCES ${SOURCES}
    TESTS ${ASL_TESTS}
    REQUIRES_CPP_VERSION 20
    ENABLE_THREADS ON
    INSTALL_OPTION ASL_INSTALL
    DOCS_INPUTS
        documentation/asl
        documentation/doxygen_support_files
        documentation/performance
        documentation/structure
        documentation/templates
        documentation/tutorials
        documentation/widget_lib
    DOCS_EXCLUDE_SYMBOLS detail implementation
    DOCS_OPTIONS
        "EXCLUDE_PATTERNS = */implementation/*"
        "EXAMPLE_PATH = \"${CMAKE_CURRENT_SOURCE_DIR}/documentation/examples\" \"${CMAKE_CURRENT_SOURCE_DIR}\""
        "IMAGE_PATH = \"${CMAKE_CURRENT_SOURCE_DIR}/documentation/asl/images\" \"${CMAKE_CURRENT_SOURCE_DIR}/documentation/asl/related/images\" \"${CMAKE_CURRENT_SOURCE_DIR}/documentation/doxygen_support_files/images\" \"${CMAKE_CURRENT_SOURCE_DIR}/documentation/doxygen_support_files/include\" \"${CMAKE_CURRENT_SOURCE_DIR}/documentation/tutorials/images\""
        [=[ALIASES = "associated_types=\par Associated Type(s)" "complexity=\par Complexity Guarantee(s)" "definitions=\par Definitions" "description=\par Description" "details=\par Details" "differences=\par Differences" "draft=Draft" "example=\par Example" "expression_semantics=\par Expression Semantics" "false=`false`" "invariants=\par Invariants" "model_of=\par Model Of" "models=\par Type(s) Modeling this Concept" "notation=\par Notation" "notes=\par Notes" "prelim=Preliminary" "promotes_to=\par Promotes To" "rationale=\par Rationale" "refinement_of=\par Refinement Of" "release=Released" "requirements=\par Requirements" "see_also=\par See Also" "see_only=\par See" "subpar=\par \em" "template_parameters=\par Template Parameters" "true=`true`" "tutorial=\par Tutorial" "type_requirements=\par Type Requirements" "valid_expressions=\par Valid Expressions" "zwj=<i></i>"]=]
        "EXTRACT_ALL = YES"
        "EXTRACT_STATIC = YES"
        "WARN_IF_DOC_ERROR = YES"
        "USE_MATHJAX = YES"
        "JAVADOC_AUTOBRIEF = NO"
        "MACRO_EXPANSION = YES"
        "EXPAND_ONLY_PREDEF = YES"
        "PREDEFINED = __STDC_LIMIT_MACROS ADOBE_DNG_VERSION=1070 DOXYGEN_ONLY=1 INCLUDE_ASL_SERIALIZATION=1 DEBUG=1"
)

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
if(ASL_INSTALL)
    # A parent can supply cpp-library 7.0.0, which omits mapped dependencies:
    # https://github.com/stlab/cpp-library/pull/68
    # Remove this check once supported parent toolkits include the fix and
    # installation metadata has been verified.
    function(asl_verify_install_dependencies)
        set(config "${PROJECT_BINARY_DIR}/adobe-aslConfig.cmake")
        if(NOT EXISTS "${config}")
            message(FATAL_ERROR "ASL installation requires a generated adobe-aslConfig.cmake")
        endif()
        file(READ "${config}" config_contents)
        list(JOIN ASL_BOOST_COMPONENTS " " boost_components)
        foreach(required_call IN ITEMS
                "find_dependency(Threads)"
                "find_dependency(Boost 1.91.0 COMPONENTS ${boost_components} CONFIG)"
                "find_dependency(stlab-copy-on-write 1.1.1 CONFIG)"
                "find_dependency(stlab-enum-ops 1.2.0 CONFIG)")
            string(FIND "${config_contents}" "${required_call}" position)
            if(position EQUAL -1)
                message(FATAL_ERROR
                    "ASL installation requires cpp-library support for mapped install-interface dependencies; missing ${required_call}. Use a cpp-library revision with exact-expression dependency mapping.")
            endif()
        endforeach()
    endfunction()
    cmake_language(DEFER CALL asl_verify_install_dependencies)
endif()
target_compile_definitions(asl PUBLIC
    ADOBE_STD_SERIALIZATION
    ADOBE_STD_THREAD_LOCAL
    BOOST_RANGE_ENABLE_CONCEPT_ASSERT=0
)

if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    target_compile_definitions(asl PUBLIC ADOBE_FNV_NO_BIGINTS)
endif()

if(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" OR
   CMAKE_CXX_COMPILER_ID STREQUAL "AppleClang")
    target_compile_options(asl PUBLIC -fconstexpr-depth=1024 -ftemplate-depth=1024)
endif()

if(MSVC)
    target_compile_definitions(asl PUBLIC NOMINMAX)
    target_compile_options(asl PUBLIC /permissive- /Zc:__cplusplus)
endif()

if(PROJECT_IS_TOP_LEVEL AND BUILD_TESTING)
    foreach(test_source IN LISTS ASL_TESTS)
        get_filename_component(test_target "${test_source}" NAME_WE)
        if(TARGET "${test_target}")
            asl_apply_test_options("${test_target}")
        endif()
    endforeach()
    add_subdirectory(test)
endif()
