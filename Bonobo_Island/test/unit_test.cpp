using namespace std;
#include <gtest/gtest.h>
#include "fuggvenyek_return.h"
#include "fuggvenyek.h"





TEST(get, option) { //leteszteli hogy a get_option az csillag elotte reszt adja-e vissza
	scen_search test1;
	EXPECT_EQ(test1.get_option("almafa*10"), "almafa");
}

TEST(get, direction) { //leteszteli hogy a get_direction az csillag utáni reszt adja-e vissza
	scen_search test2;
	EXPECT_EQ(test2.get_direction("almafa*10"), "10");
}


TEST(endof, story) { //leteszteli hogy a endofstory false értéket ad-e vissza
	Game game;
	EXPECT_FALSE(game.endofstory());
}

TEST(endof, file) { //leteszteli hogy a eof false értéket ad-e vissza
	Game game;
	EXPECT_FALSE(game.eof());
}
