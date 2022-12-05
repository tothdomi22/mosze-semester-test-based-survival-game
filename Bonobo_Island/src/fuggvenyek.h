#pragma once
#include <vector>
#include <windows.h>
#include "fuggvenyek_return.h"
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

class Game
{
	fstream story; //ebbe lesz a sztori tárolva
	scen_search G;
	string question, choice_dir = "0", temp_str = "";
	int b;
	string choice = "";
	vector<string> opt; //vektor az opciók tárolására
	vector<string> dir; //vektor a direction-ök tárolására

public:

	bool eof() { //hogy megnézzük, hogy elértünk-e a fájl végére
		return story.eof();
	}
	bool endofstory() { //hogy megnézzük, hogy véget ért-e a történet 
		if (choice_dir != "#") { return false; } //hogyha a direction # akkor a történet végéhez értünk
		else { return true; }
	}
	void close() { //a fájl bezárása
		story.close();
	}
	void open(string filename) { //a fájl megnyitása
		story.open(filename, ios::in);
		story.clear();
		story.seekg(0, ios::beg);
	}
	void searchline() { //a sorkereső függvény
		string temp, temp_nr;
		int sl_i;
		story.clear(); //korábbi eof() törlése
 		story.seekg(0, ios::beg); //vissza sor elejére
		while (!story.eof()) { //addig fut amíg el nem értünk a fájl végéig
			sl_i = 1;
			temp_nr = "";
			getline(story, temp); //sor beolvasása
			while (temp[0] == '[' && temp[sl_i] != ']') { //megnézzük, hogy a sor első eleme '['-e
				temp_nr += temp[sl_i]; //beolvassuk a temp_nr-be a [] közötti számot
				sl_i++;
			}
			if (temp_nr == choice_dir) { //megnézzük, hogy a temp_nr az a szám-e amilyen szcenáriót keresünk
				break;
			}
		}
	}
	int optionscount() { //tárolja hogy a szcenárióhoz hány opció van írva
		int oc_num;
		string oc_opcount = "";
		getline(story, oc_opcount); //beolvassuk a sort
		oc_num = stoi(oc_opcount); //int-é átalakítjuk
		return oc_num;
	}

	void segment_read() { //a már megkeresett szcenárió feldolgozására szolgáló függvény
		b = optionscount(); //itt hívjuk meg azt a függvényt ami eltárolja hogy hány opciónk lesz, ami majd kelleni fog a vektoroknál
		getline(story, question); //beolvassuk és a tároljuk a kérdést
		for (int sr_k = 0; sr_k < question.length(); sr_k++) { //kiírjuk a kérdést
			cout << question[sr_k];
			Sleep(18);
		}
		cout << endl << endl;
		for (int sr_i = 0; sr_i < b; sr_i++) { //ez a ciklus fogja a vektorokba betölteni az opciókat és direction-ket, az előbb említett optionscount() segítségével
			temp_str = "";
			getline(story, temp_str); //első sor beolvasása
			opt.push_back(G.get_option(temp_str)); //get_option segítségével az opció eltárolása a vektorban
			dir.push_back(G.get_direction(temp_str)); //get_direction segítségével az direction eltárolása a vektorban
			for (int sr_j = 0; sr_j < opt[sr_i].length(); sr_j++) { //opctiók kiírása
				cout << opt[sr_i][sr_j];
				Sleep(25);
			}
			cout << endl;
		}
	}
	void answ() { //a válasz tárolására és feldolgozására szolgáló függvény
		string azonvalasza = "Az on valasza: ", keremijonbehelyes = "Kerem irjon be egy helyes valaszt!: "; //két sablon string
		cout << endl;
		for (int aw_j = 0; aw_j < azonvalasza.length(); aw_j++) { //"az on valasza" kiírása
			cout << azonvalasza[aw_j];
			Sleep(25);
		}
		getline(cin, choice); //válasz bekérése
		bool helyes = false;
		while (!helyes) { //válasz helyességének leellenőrzése
			for (int aw2_j = 0; aw2_j < dir.size(); aw2_j++) {
				if (choice == to_string(aw2_j + 1)) { //megnézzük hogy a válasz megtalálható a vektor indexei között, így ha nincs annyi opció vagy nem számot írt be
					helyes = true;
					break;
				}
			}
			if (helyes == false) {
				for (int aw3_j = 0; aw3_j < keremijonbehelyes.length(); aw3_j++) { //sablon kiírása
					cout << keremijonbehelyes[aw3_j];
					Sleep(25);
				}
				getline(cin, choice); //új válasz bekérés
			}
		}
		choice_dir = dir[stoi(choice) - 1];
		opt.clear();
		dir.clear();
		cout << endl << "______________________________________________________" << endl << endl;
	}


	void gamesession() { //a játék fő ciklusa
		while (!endofstory()) { //megnézzük hogy véget ért-e a sztori
			searchline(); //szcenárió megkeresése
			if (eof()) { cout << "Hiba volt a jatek szovegfajlaval!" << endl; break; } //ha eof() hibát kapunk a searchline után az azt jelenti, hogy nincs olyan szcenárió, ahova az egyik opció küldene így véget ér a programunk
			segment_read(); //megkeresett szcenárió feldolgozása
			answ(); //válaszfeldolgozásos rész
		}
	}
};
