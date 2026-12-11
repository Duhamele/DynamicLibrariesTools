add_subdirectory(linux)



add_library(libdtl SHARED version.cpp
        linux/cpp/mangle.cpp)