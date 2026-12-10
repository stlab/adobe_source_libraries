# quite long pure perf benchmarck. not sure we want to run it automatically
asl_add_custom_test(
    NAME dictionary_benchmark
    RELEASE_ONLY
    SOURCES main.cpp
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
)

