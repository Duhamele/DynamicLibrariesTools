//
// Created by duhamel on 25/12/2026.
//

#include "dlt/linux/cpp.hpp"

#include <gtest/gtest.h>
using namespace dlt::ats;
const std::string_view test_output[8]={to_string(4),to_string(89),to_string(26),
        to_string(486),to_string(5),to_string(759),to_string(29),to_string(10)};
TEST(test_interne, test_int_to_string)
{
    int test_intput[8]={4,89,26,486,5,759,29,10};


    for (int i=0;i<8;i++)
    {
        GTEST_ASSERT_EQ(std::to_string(test_intput[i]),test_output[i]);

    }
}