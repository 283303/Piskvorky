#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Hraci.h"

#define SOUBOR_JMENA "hraci.txt"
#define SOUBOR_JMENO_SINGLE "hrac_sp.txt"
#define SOUBOR_LEADERBOARD "leaderboard.txt"
#define RADEK_SIZE 128

void odstranKonecRadku(char* text)
{
	int delka = (int)strlen(text);
	while (delka > 0 && (text[delka - 1] == '\n' || text[delka - 1] == '\r'))
	{
		text[--delka] = '\0';
	}
}

static int nactiRadekJmena(FILE* soubor, char* jmeno)
{
	char radek[RADEK_SIZE];
	size_t delka;
	int c;

	if (fgets(radek, sizeof(radek), soubor) == NULL)
	{
		return 0;
	}
	delka = strlen(radek);
	if (delka > 0 && radek[delka - 1] != '\n')
	{
		do
		{
			c = fgetc(soubor);
		} while (c != '\n' && c != EOF);    // zahodime zbytek prilis dlouheho radku
	}

	odstranKonecRadku(radek);
	if (radek[0] == '\0' || strlen(radek) >= JMENO_SIZE)
	{
		return 0;
	}

	strcpy_s(jmeno, JMENO_SIZE, radek);
	return 1;
}

int nactiJmena(char* jmeno1, char* jmeno2)
{
	FILE* soubor;
	int ok;

	if (fopen_s(&soubor, SOUBOR_JMENA, "r") != 0)       // soubor jeste neexistuje
	{
		return 0;
	}

	ok = nactiRadekJmena(soubor, jmeno1) && nactiRadekJmena(soubor, jmeno2);
	fclose(soubor);
	return ok && strcmp(jmeno1, jmeno2) != 0;
}

void ulozJmena(const char* jmeno1, const char* jmeno2)
{
	FILE* soubor;

	if (fopen_s(&soubor, SOUBOR_JMENA, "w") != 0)
	{
		fprintf(stderr, "Varovani: nepodarilo se ulozit jmena hracu.\n");
		return;
	}
	fprintf(soubor, "%s\n%s\n", jmeno1, jmeno2);
	fclose(soubor);
}

int nactiJmenoSingle(char* jmeno)
{
	FILE* soubor;
	int ok;

	if (fopen_s(&soubor, SOUBOR_JMENO_SINGLE, "r") != 0)
	{
		return 0;
	}

	ok = nactiRadekJmena(soubor, jmeno);
	fclose(soubor);
	return ok;
}

void ulozJmenoSingle(const char* jmeno)
{
	FILE* soubor;

	if (fopen_s(&soubor, SOUBOR_JMENO_SINGLE, "w") != 0)
	{
		fprintf(stderr, "Varovani: nepodarilo se ulozit jmeno hrace.\n");
		return;
	}
	fprintf(soubor, "%s\n", jmeno);
	fclose(soubor);
}

static struct t_zaznam* nactiZaznamy(int* pocet, int* chybaAlokace)
{
	FILE* soubor;
	struct t_zaznam* pole = NULL;
	struct t_zaznam* novePole;
	char radek[RADEK_SIZE];
	char* strednik1;
	char* strednik2;
	char navic;
	int vyhry, tahy;

	*pocet = 0;
	*chybaAlokace = 0;
	if (fopen_s(&soubor, SOUBOR_LEADERBOARD, "r") != 0)
	{
		return NULL;                        // zatim zadny zaznam
	}

	while (fgets(radek, sizeof(radek), soubor))     // radek ve tvaru jmeno;vyhry;tahy
	{
		odstranKonecRadku(radek);
		strednik1 = strchr(radek, ';');
		if (strednik1 == NULL)
		{
			continue;
		}
		*strednik1 = '\0';                  // konec jmena
		strednik2 = strchr(strednik1 + 1, ';');
		if (strednik2 == NULL || radek[0] == '\0' || strlen(radek) >= JMENO_SIZE)
		{
			continue;
		}
		*strednik2 = '\0';

		if (sscanf_s(strednik1 + 1, "%d%c", &vyhry, &navic, 1) != 1 ||
			sscanf_s(strednik2 + 1, "%d%c", &tahy, &navic, 1) != 1 ||
			vyhry <= 0 || tahy <= 0)
		{
			continue;                       // poskozeny nebo neplatny radek preskocime
		}

		novePole = (struct t_zaznam*)realloc(pole, (size_t)(*pocet + 1) * sizeof(struct t_zaznam));
		if (novePole == NULL)
		{
			*chybaAlokace = 1;
			break;
		}
		pole = novePole;

		strcpy_s(pole[*pocet].jmeno, JMENO_SIZE, radek);
		pole[*pocet].vyhry = vyhry;
		pole[*pocet].nejmensiTahy = tahy;
		(*pocet)++;
	}

	fclose(soubor);
	return pole;
}

static void ulozZaznamy(const struct t_zaznam* pole, int pocet)
{
	FILE* soubor;
	int i;

	if (fopen_s(&soubor, SOUBOR_LEADERBOARD, "w") != 0)
	{
		fprintf(stderr, "Varovani: nepodarilo se ulozit leaderboard.\n");
		return;
	}
	for (i = 0; i < pocet; i++)
	{
		fprintf(soubor, "%s;%d;%d\n", pole[i].jmeno, pole[i].vyhry, pole[i].nejmensiTahy);
	}
	fclose(soubor);
}

void zapisVyhru(const char* jmeno, int pocetTahu)
{
	int pocet;
	int chybaAlokace;
	int i;
	int nalezeno = 0;
	struct t_zaznam* pole = nactiZaznamy(&pocet, &chybaAlokace);
	struct t_zaznam* novePole;

	if (chybaAlokace)                                   // chranime soubor pred zkracenim
	{
		fprintf(stderr, "Varovani: nedostatek pameti pri nacitani leaderboardu.\n");
		free(pole);
		return;
	}

	for (i = 0; i < pocet; i++)
	{
		if (strcmp(pole[i].jmeno, jmeno) == 0)          // hrac uz v tabulce je
		{
			pole[i].vyhry++;
			if (pocetTahu < pole[i].nejmensiTahy)
			{
				pole[i].nejmensiTahy = pocetTahu;
			}
			nalezeno = 1;
			break;
		}
	}

	if (!nalezeno)                                      // novy hrac
	{
		novePole = (struct t_zaznam*)realloc(pole, (size_t)(pocet + 1) * sizeof(struct t_zaznam));
		if (novePole == NULL)
		{
			fprintf(stderr, "Varovani: nedostatek pameti pri ukladani vyhry.\n");
			free(pole);
			return;
		}
		pole = novePole;
		strcpy_s(pole[pocet].jmeno, JMENO_SIZE, jmeno);
		pole[pocet].vyhry = 1;
		pole[pocet].nejmensiTahy = pocetTahu;
		pocet++;
	}

	ulozZaznamy(pole, pocet);
	free(pole);
}

static void seradZaznamy(struct t_zaznam* pole, int pocet)
{
	int pruchod, i;
	struct t_zaznam temp;

	for (pruchod = 1; pruchod < pocet; pruchod++)       // bublinkove razeni
	{
		for (i = 0; i < pocet - pruchod; i++)
		{
			// lepsi je vice vyher, pri shode mene tahu
			if (pole[i].vyhry < pole[i + 1].vyhry ||
				(pole[i].vyhry == pole[i + 1].vyhry && pole[i].nejmensiTahy > pole[i + 1].nejmensiTahy))
			{
				temp = pole[i];
				pole[i] = pole[i + 1];
				pole[i + 1] = temp;
			}
		}
	}
}

void tiskLeaderboard()
{
	int pocet;
	int chybaAlokace;
	int i;
	struct t_zaznam* pole = nactiZaznamy(&pocet, &chybaAlokace);

	printf("\n=== LEADERBOARD (TOP %d) ===\n", LEADERBOARD_SIZE);
	if (chybaAlokace)
	{
		fprintf(stderr, "Varovani: nepodarilo se nacist vsechny zaznamy.\n");
	}
	if (pocet == 0)
	{
		printf("Zatim zadny zaznam.\n");
		free(pole);
		return;
	}

	seradZaznamy(pole, pocet);
	for (i = 0; i < pocet && i < LEADERBOARD_SIZE; i++)
	{
		printf("%2d. %-20s vyhry: %3d   nejmene tahu: %3d\n",
			i + 1, pole[i].jmeno, pole[i].vyhry, pole[i].nejmensiTahy);
	}
	free(pole);
}
