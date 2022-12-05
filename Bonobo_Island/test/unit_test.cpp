using namespace std;
#include <gtest/gtest.h>
#include "fuggvenyek_return.h"
#include "fuggvenyek.h"





TEST(get, option) {
	scen_search test1;
	EXPECT_EQ(test1.get_option("almafa*10"), "almafa");
}

TEST(get, direction) {
	scen_search test2;
	EXPECT_EQ(test2.get_direction("almafa*10"), "10");
}


TEST(endof, story) {
	Game game;
	EXPECT_FALSE(game.endofstory());
}

TEST(endof, file) {
	Game game;
	EXPECT_FALSE(game.eof());
}
