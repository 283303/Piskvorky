// Piskvorky.cpp : Hlavni modul konzolove hry Piskvorky

#include "Piskvorky.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>              // tolower, isspace
#include <time.h>               // time

#include "Plocha.h"
#include "Hraci.h"
#include "Pocitac.h"

#define VSTUP_SIZE 64

static void vymazVstup()
{
	int c;
	do
	{
		c = getchar();
	} while (c != '\n' && c != EOF);        // zahodi zbytek radku
}

static int nactiRadek(char* buffer, int velikost)
{
	size_t delka;

	if (fgets(buffer, velikost, stdin) == NULL)
	{
		return 0;
	}
	delka = strlen(buffer);
	if (delka > 0 && buffer[delka - 1] != '\n')
	{
		vymazVstup();                       // vstup byl delsi nez buffer
	}
	odstranKonecRadku(buffer);
	return 1;
}

static void orezMezery(char* text)
{
	char* start = text;
	size_t delka;

	while (*start != '\0' && isspace((unsigned char)*start))
	{
		start++;
	}
	if (start != text)
	{
		memmove(text, start, strlen(start) + 1);
	}
	delka = strlen(text);
	while (delka > 0 && isspace((unsigned char)text[delka - 1]))
	{
		text[--delka] = '\0';
	}
}

static int stejneJmenoBezVelikosti(const char* a, const char* b)
{
	while (*a != '\0' && *b != '\0')
	{
		if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
		{
			return 0;
		}
		a++;
		b++;
	}
	return *a == '\0' && *b == '\0';
}

static int nactiVolbu()
{
	char radek[VSTUP_SIZE];
	char znak, navic;

	if (!nactiRadek(radek, sizeof(radek)))
	{
		return EOF;
	}
	if (sscanf_s(radek, " %c %c", &znak, 1, &navic, 1) != 1)
	{
		return '\0';                        // prazdny nebo viceznakovy vstup
	}
	return tolower((unsigned char)znak);
}

static int nactiJmeno(const char* vyzva, char* jmeno)
{
	int i;

	do
	{
		printf("%s", vyzva);
		if (!nactiRadek(jmeno, JMENO_SIZE))
		{
			return 0;
		}
		orezMezery(jmeno);
		for (i = 0; jmeno[i] != '\0'; i++)
		{
			if (jmeno[i] == ';')
			{
				jmeno[i] = '_';             // strednik je oddelovac v souboru
			}
		}
		if (jmeno[0] == '\0')
		{
			printf("Jmeno nesmi byt prazdne.\n");
		}
	} while (jmeno[0] == '\0');
	return 1;
}

static int nactiVelikost()
{
	char radek[VSTUP_SIZE];
	char navic;
	int velikost;
	int platne = 0;

	do
	{
		printf("Velikost hraciho pole (%d az %d): ", MIN_VELIKOST, MAX_VELIKOST);
		if (!nactiRadek(radek, sizeof(radek)))
		{
			return 0;
		}
		if (sscanf_s(radek, " %d %c", &velikost, &navic, 1) == 1 &&
			velikost >= MIN_VELIKOST && velikost <= MAX_VELIKOST)
		{
			platne = 1;
		}
		else
		{
			printf("Zadejte cele cislo od %d do %d.\n", MIN_VELIKOST, MAX_VELIKOST);
		}
	} while (!platne);
	return velikost;
}

static int nactiSouradnice(int* x, int* y)
{
	char radek[VSTUP_SIZE];
	char navic;

	if (!nactiRadek(radek, sizeof(radek)))
	{
		return KONEC_VSTUPU;
	}
	// povoluje format "x,y", "x , y" i "x y", odmita znaky za cisly
	if (sscanf_s(radek, " %d , %d %c", x, y, &navic, 1) == 2 ||
		sscanf_s(radek, " %d %d %c", x, y, &navic, 1) == 2)
	{
		return 1;
	}
	return 0;
}

static int nactiHrace(char(*jmena)[JMENO_SIZE], int pocitac)
{
	char predchozi[2][JMENO_SIZE];
	int volba;

	if (pocitac)                            // single-player: nacteme nebo zadame jmeno hrace
	{
		if (nactiJmenoSingle(predchozi[0]) && !stejneJmenoBezVelikosti(predchozi[0], "Pocitac"))
		{
			printf("Predchozi hrac: %s\n", predchozi[0]);
			printf("Nacist toto jmeno? (A/N): ");
			volba = nactiVolbu();
			if (volba == EOF)
			{
				return 0;
			}
			if (volba == 'a')
			{
				strcpy_s(jmena[0], JMENO_SIZE, predchozi[0]);
				strcpy_s(jmena[1], JMENO_SIZE, "Pocitac");
				return 1;
			}
		}

		do
		{
			if (!nactiJmeno("Jmeno hrace: ", jmena[0]))
			{
				return 0;
			}
			if (stejneJmenoBezVelikosti(jmena[0], "Pocitac"))
			{
				printf("Jmeno 'Pocitac' je rezervovano pro soupere.\n");
			}
		} while (stejneJmenoBezVelikosti(jmena[0], "Pocitac"));

		strcpy_s(jmena[1], JMENO_SIZE, "Pocitac");
		ulozJmenoSingle(jmena[0]);
		return 1;
	}

	if (nactiJmena(predchozi[0], predchozi[1]))     // nabidneme jmena z minule hry
	{
		printf("Predchozi hra: %s a %s\n", predchozi[0], predchozi[1]);
		printf("Nacist tato jmena? (A/N): ");
		volba = nactiVolbu();
		if (volba == EOF)
		{
			return 0;
		}
		if (volba == 'a')
		{
			strcpy_s(jmena[0], JMENO_SIZE, predchozi[0]);
			strcpy_s(jmena[1], JMENO_SIZE, predchozi[1]);
			return 1;
		}
	}

	if (!nactiJmeno("Jmeno 1. hrace: ", jmena[0]))
	{
		return 0;
	}
	do
	{
		if (!nactiJmeno("Jmeno 2. hrace: ", jmena[1]))
		{
			return 0;
		}
		if (strcmp(jmena[0], jmena[1]) == 0)
		{
			printf("Jmena se musi lisit.\n");
		}
	} while (strcmp(jmena[0], jmena[1]) == 0);

	ulozJmena(jmena[0], jmena[1]);
	return 1;
}

static int odehrajKolo(struct t_plocha* plocha, char(*jmena)[JMENO_SIZE], const char* znaky,
	int zacina, int pocitac, int* tahyVitez)
{
	int naTahu = zacina;                    // index hrace na tahu (0 nebo 1)
	int tahy[2] = { 0, 0 };                 // pocet tahu kazdeho hrace
	int x, y;
	int stavVstupu;

	while (1)
	{
		tiskPlochy(plocha);
		printf("Na tahu je %s (%c)\n", jmena[naTahu], znaky[naTahu]);

		if (pocitac && naTahu == 1)
		{
			if (!tahPocitace(plocha, znaky[1], znaky[0], &x, &y))
			{
				return REMIZA;
			}
			printf("Pocitac hraje: %d,%d\n", x, y);
		}
		else
		{
			printf("Zadejte souradnice x,y (sloupec,radek): ");
			stavVstupu = nactiSouradnice(&x, &y);
			if (stavVstupu == KONEC_VSTUPU)
			{
				return KONEC_VSTUPU;
			}
			if (stavVstupu == 0)
			{
				printf("Neplatny vstup, zadejte napriklad 2,3 nebo 2 3.\n");
				continue;
			}
		}

		switch (vlozTah(plocha, x, y, znaky[naTahu]))
		{
		case tahMimoPlochu:
			printf("Policko je mimo plochu, zadejte cisla 1 az %d.\n", plocha->velikost);
			continue;
		case tahObsazeno:
			printf("Policko je jiz obsazene.\n");
			continue;
		case tahOk:
			break;
		}
		tahy[naTahu]++;

		if (jeVyhraVBode(plocha, x, y, znaky[naTahu]))
		{
			tiskPlochy(plocha);
			*tahyVitez = tahy[naTahu];
			return naTahu;
		}
		if (jeRemiza(plocha))
		{
			tiskPlochy(plocha);
			return REMIZA;
		}
		naTahu = 1 - naTahu;                // druhy hrac
	}
}

int main()
{
	char jmena[2][JMENO_SIZE];
	char znaky[2];
	struct t_plocha plocha = { 0, 0, NULL };
	int volba, velikost;
	int pocitac = 0;
	int zacina, vitez;
	int tahy = 0;
	int vybrano = 0;
	int konec = 0;

	srand((unsigned int)time(NULL));        // inicializace nahodnych cisel
	printf("=== PISKVORKY ===\n");

	while (!vybrano)
	{
		printf("\nM: Multi-player   S: Hra proti pocitaci   L: Leaderboard   Q: Konec\n");
		volba = nactiVolbu();
		switch (volba)
		{
		case 'm':
			pocitac = 0;
			vybrano = 1;
			break;
		case 's':
			pocitac = 1;
			vybrano = 1;
			break;
		case 'l':
			tiskLeaderboard();
			break;
		case 'q':
		case EOF:
			return 0;
		default:
			printf("Neplatna volba. Zadejte M, S, L nebo Q.\n");
			break;
		}
	}

	if (!nactiHrace(jmena, pocitac))
	{
		return 0;
	}

	while (!konec)
	{
		velikost = nactiVelikost();
		if (velikost == 0)
		{
			break;
		}
		if (!vytvorPlochu(&plocha, velikost))
		{
			printf("Nepodarilo se vytvorit hraci plochu.\n");
			break;
		}

		zacina = rand() % 2;                // nahodne zvolime zacinajiciho hrace
		znaky[zacina] = 'X';
		znaky[1 - zacina] = 'O';
		printf("\nZacina %s (%c).\n", jmena[zacina], znaky[zacina]);
		printf("K vyhre je potreba %d znaku v rade.\n", plocha.delkaVyhry);

		vitez = odehrajKolo(&plocha, jmena, znaky, zacina, pocitac, &tahy);
		zrusPlochu(&plocha);

		switch (vitez)
		{
		case KONEC_VSTUPU:
			konec = 1;
			continue;
		case REMIZA:
			printf("Remiza!\n");
			break;
		default:
			printf("Vyhral %s (%c) na %d tahu!\n", jmena[vitez], znaky[vitez], tahy);
			if (!(pocitac && vitez == 1))   // vyhry pocitace se do tabulky nezapisuji
			{
				zapisVyhru(jmena[vitez], tahy);
			}
			break;
		}

		vybrano = 0;
		while (!vybrano)
		{
			printf("\nD: Dalsi kolo   L: Leaderboard   Q: Konec\n");
			volba = nactiVolbu();
			switch (volba)
			{
			case 'd':
				vybrano = 1;
				break;
			case 'l':
				tiskLeaderboard();
				break;
			case 'q':
			case EOF:
				konec = 1;
				vybrano = 1;
				break;
			default:
				printf("Neplatna volba. Zadejte D, L nebo Q.\n");
				break;
			}
		}
	}
	return 0;
}
