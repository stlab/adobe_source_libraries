if(CMAKE_CXX_CLANG_TIDY AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    # GCC module-scan flags passed by CMake are rejected by clang-tidy:
    # https://github.com/llvm/llvm-project/issues/108455
    # Remove this after verifying the clang-tidy build with scanning enabled.
    set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
endif()

function(asl_add_custom_test)
    set(options NO_CTEST RELEASE_ONLY)
    set(oneValueArgs NAME TEST_NAME WORKING_DIRECTORY)
    set(multiValueArgs SOURCES ARGS LINK_LIBRARIES)
    cmake_parse_arguments(asl_custom "${options}" "${oneValueArgs}"
        "${multiValueArgs}" ${ARGN})

    add_executable(${asl_custom_NAME} ${asl_custom_SOURCES})
    asl_apply_test_options(${asl_custom_NAME})
    target_link_libraries(${asl_custom_NAME} PRIVATE asl ${asl_custom_LINK_LIBRARIES})
    cpp_library_copy_runtime_dlls(${asl_custom_NAME})

    if(NOT asl_custom_NO_CTEST)
        if(asl_custom_TEST_NAME)
            set(test_name "${asl_custom_TEST_NAME}")
        else()
            set(test_name "${asl_custom_NAME}")
        endif()

        if(asl_custom_RELEASE_ONLY)
            add_test(NAME "${test_name}" COMMAND ${asl_custom_NAME}
                ${asl_custom_ARGS} CONFIGURATIONS Release)
        else()
            add_test(NAME "${test_name}" COMMAND ${asl_custom_NAME} ${asl_custom_ARGS})
        endif()
        if(asl_custom_WORKING_DIRECTORY)
            file(MAKE_DIRECTORY "${asl_custom_WORKING_DIRECTORY}")
            set_tests_properties("${test_name}" PROPERTIES
                WORKING_DIRECTORY "${asl_custom_WORKING_DIRECTORY}")
        endif()
    endif()
endfunction()

asl_add_custom_test(
    NAME adam_smoke_test
    TEST_NAME adam_smoke_test_rtd
    SOURCES adam_smoke/adam_smoke_test.cpp
    ARGS "${CMAKE_CURRENT_SOURCE_DIR}/adam_smoke/rtd.adm"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/adam_smoke"
)

asl_add_custom_test(
    NAME adam_tutorial
    NO_CTEST
    SOURCES adam_tutorial/main.cpp
)

asl_add_custom_test(
    NAME eve_smoke
    SOURCES eve_smoke/main.cpp
    ARGS "${CMAKE_CURRENT_SOURCE_DIR}/eve_smoke/default.eve"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/eve_smoke_work"
)

asl_add_custom_test(
    NAME json
    SOURCES
        json/any_json_helper.cpp
        json/asl_json_helper.cpp
        json/doctest_main.cpp
    LINK_LIBRARIES doctest::doctest
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/json_work"
)
target_include_directories(json PRIVATE "${PROJECT_SOURCE_DIR}/tests")

asl_add_custom_test(
    NAME check_md5
    SOURCES md5/check_md5.cpp
    ARGS aa42bedacf55a7377a2218da00cd8b1b "${CMAKE_CURRENT_SOURCE_DIR}/md5/binary_test"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/md5"
)

asl_add_custom_test(
    NAME property_model_eval
    SOURCES
        property_model_eval/pmeval.cpp
        property_model_eval/adam_test_parser.cpp
        property_model_eval/queryable_sheet.cpp
        property_model_eval/iomanip_flat.cpp
    ARGS
        "${CMAKE_CURRENT_SOURCE_DIR}/property_model_eval/default.pme"
        "${CMAKE_CURRENT_SOURCE_DIR}/property_model_eval/minmax.pme"
        "${CMAKE_CURRENT_SOURCE_DIR}/property_model_eval/pm_tut.pme"
    LINK_LIBRARIES Boost::program_options
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/property_model_eval_work"
)

asl_add_custom_test(
    NAME sha_benchmark
    RELEASE_ONLY
    SOURCES sha/bench.cpp
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/sha"
)

add_subdirectory(dictionary_benchmark)
add_subdirectory(zuidgen)
