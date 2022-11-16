using namespace std;
#include <iostream>
#include <string>
#include <fstream>
#include "fuggvenyek.h"
#include <vector>
#include "fuggvenyek_return.h"






int main() {
	
	fstream story;
	string question, choice_dir = "0", temp_str = "";
	int b;
	string choice ="";
	story.open("story.txt", ios::in);
	story.clear();
	story.seekg(0, ios::beg);
	vector<string> opt;
	vector<string> dir;

	


	while (choice_dir != "#"){
		searchline(story, choice_dir);
		if (story.eof()) { cout << "Hiba volt a jatek szovegfajlaval!" << endl; break; }
		segment_read( story, choice_dir, b, question, temp_str, opt, dir);
		answ(choice, dir, choice_dir, opt);
	}
	system("pause");
	story.close();
}

