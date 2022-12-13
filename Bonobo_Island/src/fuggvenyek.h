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
	scenSearch G;
	string question, choice_dir = "0", temp_str = "";
	int b;
	string choice = "";
	vector<string> opt; //vektor az opciók tárolására
	vector<string> dir; //vektor a direction-ök tárolására
	string gameStartAnsw;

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
	void TypeWriter(string x) { //a mondat karakterenkenti kiirasara szolgalo fuggveny
		for (int tw1 = 0; tw1 < x.length(); tw1++) { //string vegeig futo for loop
			cout << x[tw1]; //kiirja az adott karaktert
			Sleep(25); //var 25 ms-t
		}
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
		TypeWriter(question);
		cout << endl << endl;
		for (int sr_i = 0; sr_i < b; sr_i++) { //ez a ciklus fogja a vektorokba betölteni az opciókat és direction-ket, az előbb említett optionscount() segítségével
			temp_str = "";
			getline(story, temp_str); //első sor beolvasása
			opt.push_back(G.get_option(temp_str)); //get_option segítségével az opció eltárolása a vektorban
			dir.push_back(G.get_direction(temp_str)); //get_direction segítségével az direction eltárolása a vektorban
			TypeWriter(opt[sr_i]);
			cout << endl;
		}
	}
	void answ() { //a válasz tárolására és feldolgozására szolgáló függvény
		string azonvalasza = "Az on valasza: ", keremijonbehelyes = "Kerem irjon be egy helyes valaszt!: "; //két sablon string
		cout << endl;
		TypeWriter(azonvalasza);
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
				TypeWriter(keremijonbehelyes);
				getline(cin, choice); //új válasz bekérés
			}
		}
		choice_dir = dir[stoi(choice) - 1];
		opt.clear();
		dir.clear();
		cout << endl << "______________________________________________________" << endl << endl;
	}
	void gameStart() { //jatek elinditasahoz szukseges fuggveny
		string gameStartString = "Udvozoljuk jatekunkban! Kerem irja be a start szot a jatek elkezdesehez, ha ki szeretne lepni irja be az exit szot!";
		string gameStartHelytelen = "Kerem irjon be egy helyes valaszt!: ";
		string gameStartAzonvalasza = "Az on valasza: ";
		gameStartAnsw = "";
		TypeWriter(gameStartString); //kiirja az utatsitast
		while (gameStartAnsw != "start" && gameStartAnsw != "exit") { //input ellenorzes
			cout << endl;
			TypeWriter(gameStartAzonvalasza);
			getline(cin, gameStartAnsw);
			if (gameStartAnsw != "start" && gameStartAnsw != "exit") { //he helytelen akkor a sablon szoveg kiirasa
				cout << endl;
				TypeWriter(gameStartHelytelen);
			}
		}
		cout << endl;
	}

	void gamesession() { //a játék fő ciklusa
		gameStart();
		while (!endofstory() && gameStartAnsw!="exit") { //megnézzük hogy véget ért-e a sztori
			searchline(); //szcenárió megkeresése
			if (eof()) { cout << "Hiba volt a jatek szovegfajlaval!" << endl; break; } //ha eof() hibát kapunk a searchline után az azt jelenti, hogy nincs olyan szcenárió, ahova az egyik opció küldene így véget ér a programunk
			segment_read(); //megkeresett szcenárió feldolgozása
			answ(); //válaszfeldolgozásos rész
		}
	}
};
