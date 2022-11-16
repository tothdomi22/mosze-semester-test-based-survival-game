#pragma once

using namespace std;
#include <iostream>
#include <string>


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
			for (int j = var; j < x.length(); j++) {
				temp += x[var];
				var += 1;
			}
			break;
		}
		var += 1;
	}
	return temp;

}