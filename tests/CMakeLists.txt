add_subdirectory(lib)



add_executable(test_add test_add.cpp)
target_compile_definitions(test_add PUBLIC LIB_FILE=$<TARGET_FILE:lib_test_add>)
target_include_directories(test_add PUBLIC lib/add)
add_dependencies(test_add lib_test_add)