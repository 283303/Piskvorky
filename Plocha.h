#pragma once

#define MIN_VELIKOST 3          // nejmensi povolena velikost plochy
#define MAX_VELIKOST 10         // nejvetsi povolena velikost plochy
#define DELKA_VYHRY 5           // kolik znaku v rade vyhrava (u mensich ploch cela radka)
#define PRAZDNE ' '             // znak prazdneho policka

struct t_plocha
{
	int   velikost;             // pocet radku i sloupcu
	int   delkaVyhry;           // kolik znaku v rade je potreba k vyhre
	char* pole;                 // dynamicke pole velikost x velikost
};

enum typTahu { tahMimoPlochu, tahObsazeno, tahOk };

int vytvorPlochu(struct t_plocha* plocha, int velikost);
void zrusPlochu(struct t_plocha* plocha);
enum typTahu vlozTah(struct t_plocha* plocha, int x, int y, char znak);
void tiskPlochy(const struct t_plocha* plocha);
int jeVyhraVBode(const struct t_plocha* plocha, int x, int y, char znak);
int jeVyhra(const struct t_plocha* plocha, char znak);
int jeRemiza(const struct t_plocha* plocha);
