#include <iostream>
#include <string>
#include <fstream>
using namespace std;
#include "fuggvenyek.h"





int main() {
	
	fstream story;
	string question, option_one, option_two, choice = "1", dir_one, dir_two, choice_dir="1";
	story.open("story.txt", ios::in);
	story.clear();
	story.seekg(0, ios::beg);

	while (choice_dir != "#")
	{
		searchline(story, choice_dir);
		segment_read(story, question, option_one, option_two, dir_one, dir_two);
		cout << endl << question << endl << endl << option_one << endl << option_two << endl << "A valasztasod: ";
		cin >> choice;
		if (choice !="1" and choice!="2") {
			cout << "ez nem volt opcio. Probald ujra:";
			cin >> choice;
		}
		if (choice=="1") {
			choice_dir = dir_one;
		}
		else {
			choice_dir = dir_two;
		}
	}

	story.close();
}
