#include "dlt/version.h"
//
// Created by duhamel on 07/12/2026.
//
#include <iostream>
#include "dlt/linux/cpp.hpp"
extern "C" void foo();
void  bar();
int main()
{

   auto ab=std::meta::is_const_type(^^int  *const )?"True":"False";
    std::cout << " "<<ab<<" "<<std::meta::identifier_of(^^bar) << std::endl;
    //std::cout << dlt::ats::symbol_func<^^foo><< std::endl;
}
