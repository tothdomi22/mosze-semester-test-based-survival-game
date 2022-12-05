using namespace std;
#include <iostream>
#include <string>
#include <fstream>
#include "fuggvenyek.h"
#include <vector>
#include "fuggvenyek_return.h"

int main() {
	Game game;
	game.open("story.txt"); //sztori fájl megnyitása
	game.gamesession(); //játék elindítása
	system("pause");
	game.close(); //sztori fájl bezárása
}
