

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.17.0
)

FetchContent_MakeAvailable(googletest)
include(GoogleTest)



add_subdirectory(lib)

add_executable(test_base test.cpp)

add_executable(test_add test_add.cpp)
target_compile_definitions(test_add PUBLIC LIB_FILE="$<TARGET_FILE:lib_test_add>")
target_include_directories(test_add PUBLIC lib/add)
add_dependencies(test_add lib_test_add)


add_executable(test_string test_string.cpp)
target_link_libraries(test_string
        PRIVATE
        GTest::gtest_main)
gtest_discover_tests(test_string)