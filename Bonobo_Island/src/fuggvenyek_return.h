#pragma once
using namespace std;
#include <iostream>
#include <string>


class scen_search
{
	string go_sfinal;
	char go_current_letter;
	int go_var;
	string gd_temp;
	char gd_current_letter;
	int gd_var;
public:
	string get_option(string x) { //a beolvasott sorból az opció kinyerése
		go_sfinal = "";
		go_current_letter = 'a';
		go_var = 0;
		for (int i = 0; i < x.length(); i++) { //a sor hosszáig futó ciklus
			go_current_letter = x[go_var]; //az adott karakter tárolása
			if (go_current_letter != '*') { //megnézzük, hogy az adott karakter nem '*'-e
				go_sfinal += go_current_letter; //ha nem akkor hozzáadjuk a stringhez
			}
			else { //ha pedig igen akkor véget ér a ciklus
				break;
			}
			go_var += 1;
		}
		return go_sfinal; //visszaadjuk a sort a '*' előtti részig
	}
	string get_direction(string x) { //a beolvasott sorból a direction-ök kinyerése
		gd_temp = "";
		gd_current_letter = 'a';
		gd_var = 0;
		for (int i = 0; i < x.length(); i++) { //a sor hosszáig futó ciklus
			gd_current_letter = x[gd_var]; //az adott karakter tárolása
			if (gd_current_letter == '*') { //megnézzük, hogy az adott karakter '*'-e
				gd_var += 1; //ha igen akkor ugrunk egyet mert a '*'-ot nem akarjuk tárolni
				for (int j = gd_var; j < x.length(); j++) { //majd hozzáadjuk a '*' utáni részt egy stringhez
					gd_temp += x[gd_var];
					gd_var += 1;
				}
				break;
			}
			gd_var += 1;
		}
		return gd_temp; //visszaadjuk a sor '*' utáni részét
	}
};
