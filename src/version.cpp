//
// Created by duhamel on 03/12/2026.
//

#include "dlt/version.h"
#include "dlt/linux/cpp.hpp"


extern "C" unsigned int dlt_version_major()
{
    return DLT_VERSION_MAJOR;
}
extern "C" unsigned int dlt_version_minor()
{
    return DLT_VERSION_MINOR;
}
extern "C" unsigned int dlt_version_patch()
{
    return DLT_VERSION_PATCH;
}