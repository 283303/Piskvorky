#pragma once

#define JMENO_SIZE 21           // delka jmena vcetne koncove nuly
#define LEADERBOARD_SIZE 10     // kolik nejlepsich hracu se zobrazuje

struct t_zaznam
{
	char jmeno[JMENO_SIZE];
	int  vyhry;
	int  nejmensiTahy;          // nejmensi pocet tahu, za ktery hrac vyhral
};

void odstranKonecRadku(char* text);
int nactiJmena(char* jmeno1, char* jmeno2);
void ulozJmena(const char* jmeno1, const char* jmeno2);
int nactiJmenoSingle(char* jmeno);
void ulozJmenoSingle(const char* jmeno);
void zapisVyhru(const char* jmeno, int pocetTahu);
void tiskLeaderboard();
