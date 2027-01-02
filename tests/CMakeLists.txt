function(asl_add_test_program target)
    add_executable(${target} ${ARGN})
    target_include_directories(${target} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/support")
    # These legacy test programs also exercise deprecated migration adapters.
    target_compile_options(${target} PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/wd4996>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wno-deprecated-declarations>)

    cpp_library_apply_development_policy(TARGET ${target} OWNER asl)

    target_link_libraries(${target} PRIVATE asl)
    cpp_library_copy_runtime_dlls(${target})
endfunction()

target_sources(json_test PRIVATE
    json/any_json_helper.cpp
    json/asl_json_helper.cpp
)
target_include_directories(json_test PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")

set(property_model_sources
    property_model_eval/adam_test_parser.cpp
    property_model_eval/queryable_sheet.cpp
    property_model_eval/iomanip_flat.cpp
)
target_sources(property_model_test PRIVATE ${property_model_sources})

asl_add_test_program(adam_tutorial adam_tutorial/main.cpp)
asl_add_test_program(check_md5 md5/check_md5.cpp)
asl_add_test_program(property_model_eval
    property_model_eval/pmeval.cpp
    ${property_model_sources}
)
target_link_libraries(property_model_eval PRIVATE Boost::program_options)

asl_add_test_program(sha_benchmark sha/bench.cpp)
asl_add_test_program(dictionary_benchmark dictionary_benchmark/main.cpp)
asl_add_test_program(zuidgen zuidgen/main.cpp)
