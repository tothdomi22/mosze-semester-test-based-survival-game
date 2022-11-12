void searchline(fstream& text, string number) {
	string temp, temp_nr;
	int nr;
	int i, j=0;
	text.clear();
	text.seekg(0, ios::beg);
	while (!text.eof()) {
		nr = 0, i = 1;
		temp_nr = "";
		getline(text, temp);
		while (temp[i] != ']' and temp[0] == '[') {
			temp_nr += temp[i];
			i++;
		}
		if (temp_nr == number) {
			/*text.clear();
			text.seekg(0, ios::beg);
			for (int k = 0; k < j; k++) {
				getline(text, temp);
			}*/
			break;
		}
		j++;
	}
}

string get_option(string x) {
    string final = "";
    char current_letter = 'a';
    int var = 0;
    for (int i = 0; i < x.length(); i++) {
        current_letter = x[var];
        if (current_letter != '*') {
            final += current_letter;
        }
        else {
            break;
        }
        var += 1;
    }
    return final;
}
