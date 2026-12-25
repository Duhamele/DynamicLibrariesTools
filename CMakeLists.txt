cmake_minimum_required(VERSION 3.15)
project(DynamicLibrariesTools
        VERSION 0.1.0


        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)



include_directories(include)



add_compile_options(-freflection)





add_compile_definitions(DLT_VERSION_MAJOR=0)
add_compile_definitions(DLT_VERSION_MINOR=1)
add_compile_definitions(DLT_VERSION_PATCH=0)


add_subdirectory(src)
include(CTest)
enable_testing()
add_subdirectory(tests)



