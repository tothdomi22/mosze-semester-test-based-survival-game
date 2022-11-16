using namespace std;
#include <gtest/gtest.h>
#include "fuggvenyek_return.h"





TEST(get, option) {
	EXPECT_EQ(get_option("almafa*10"), "almafa");
}

TEST(get, direction) {
	EXPECT_EQ(get_direction("almafa*10"), "10");
}
