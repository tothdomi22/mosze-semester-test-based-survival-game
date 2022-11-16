#include <vector>
#include <windows.h>

void searchline(fstream& story, string number) {
	string temp, temp_nr;
	int i;
	story.clear();
	story.seekg(0, ios::beg);
	while (!story.eof()) {
		i = 1;
		temp_nr = "";
		getline(story, temp);
		while (temp[0] == '[' and temp[i] != ']') {
			temp_nr += temp[i];
			i++;
		}
		if (temp_nr == number) {
			break;
		}
	}
}

string get_option(string x) {
	string sfinal = "";
	char current_letter = 'a';
	int var = 0;
	for (int i = 0; i < x.length(); i++) {
		current_letter = x[var];
		if (current_letter != '*') {
			sfinal += current_letter;
		}
		else {
			break;
		}
		var += 1;
	}
	return sfinal;
}

string get_direction(string x) {
	string temp = "";
	char current_letter = 'a';
	int var = 0;
	for (int i = 0; i < x.length(); i++) {
		current_letter = x[var];
		if (current_letter == '*') {
			var += 1;
			for (int j = var; j < x.length(); j++){
				temp += x[var];
				var += 1;
			}
			break;
		}
		var += 1;
	}
	return temp;

}

int optionscount(fstream& text) {
	int num;
	string opcount = "";
	getline(text, opcount);
	num = stoi(opcount);
	return num;
}


void segment_read(fstream& story, string& choice_dir, int& b, string& question, string& temp_str, vector<string>& opt, vector<string>& dir) {
	//searchline(story, choice_dir);
	b = optionscount(story);
	getline(story, question);
	for (int k = 0; k < question.length(); k++){
		cout << question[k];
		Sleep(18);
	}
	cout << endl << endl;
	//cout << question << endl << endl;
	for (int i = 0; i < b; i++) {
		temp_str = "";
		getline(story, temp_str);
		opt.push_back(get_option(temp_str));
		dir.push_back(get_direction(temp_str));
		for (int j = 0; j < opt[i].length(); j++){
			cout << opt[i][j];
			Sleep(25);
		}
		cout << endl;
		//cout << opt[i] << endl;6
	}
}


void answ(string& choice, vector<string>& dir, string& choice_dir, vector<string>& opt) {
	string azonvalasza = "Az on valasza: ", keremijonbehelyes = "Kerem irjon be egy helyes valaszt!: ";
	cout << endl;
	for (int j = 0; j < azonvalasza.length(); j++){
		cout << azonvalasza[j];
		Sleep(25);
	}
	//cout << endl <<"Az on valasza: ";
	cin >> choice;
	bool helyes = false;
	while (!helyes) {
		for (int j = 0; j < dir.size(); j++) {
			if (choice == to_string(j + 1)) {
				helyes = true;
				break;
			}
		}
		if (helyes == false) {
			for (int j = 0; j < keremijonbehelyes.length(); j++){
				cout << keremijonbehelyes[j];
				Sleep(25);
			}
			//cout << "kerem irjon be egy helyes valaszt!: ";
			cin >> choice;
		}
	}
	choice_dir = dir[stoi(choice) - 1];
	opt.clear();
	dir.clear();
	cout << endl << "______________________________________________________" << endl << endl;
}
