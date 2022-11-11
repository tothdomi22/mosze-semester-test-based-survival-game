#include <iostream>
#include <fstream>
using namespace std;





int main() {

	fstream story;
	story.open("story.txt", ios::in);
	story.clear();
	story.seekg(0, ios::beg);

	while (true)
	{
		break;
	}

	story.close();
}
