//
// Created by duhamel on 18/12/2026.
//

#include <dlfcn.h>
#include "dlt/linux/cpp.hpp"
#include "class_add.h"
int main()
{


    void * handle=dlopen(LIB_FILE, RTLD_LAZY);
    std::string_view name=dlt::ats::mangled_name(^^namespace_add::class_add::test_add);

    int (*func)(int,int)=reinterpret_cast<int(*)(int, int)>(dlsym(handle,name.data()));
    int a=func(1,2);
    int b=func(2,3);
}