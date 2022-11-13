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

string get_direction(string x) {
	string temp = "";
	char current_letter = 'a';
	int var = 0;
	for (int i = 0; i < x.length(); i++) {
		current_letter = x[var];
		if (current_letter == '*') {
			var += 1;
			for (int j = var; j < x.length(); j++)
			{
				temp += x[var];
				var += 1;
			}
			break;
		}
		var += 1;
	}
	return temp;

}

string optionscount(fstream& text) {
	string opcount = "";
	getline(text, opcount);
	return opcount;
}

void segment_read(fstream& lines, string& question, string& option_one, string& option_two, string& dir_one, string& dir_two) {
	string temp_string1 = "", temp_string2 = "";
	getline(lines, question);
	getline(lines, temp_string1);
	getline(lines, temp_string2);
	option_one = get_option(temp_string1);
	option_two = get_option(temp_string2);
	dir_one = get_direction(temp_string1);
	dir_two = get_direction(temp_string2);
}
