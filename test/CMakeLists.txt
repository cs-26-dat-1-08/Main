add_executable(test_osmlib test_osmlib.c)
target_link_libraries(test_osmlib mtest osmlib)
# Add root as a directory
target_compile_definitions(test_osmlib PUBLIC TEST_RESOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

add_executable(test_algorithms test_algorithms.c)
target_link_libraries(test_algorithms mtest algorithms osmlib)
# Add root as a directory
target_compile_definitions(test_algorithms PUBLIC TEST_RESOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

# Add test cases to CTest (our test framework has a nice macro for that).
discover_tests(test_osmlib test_algorithms)
