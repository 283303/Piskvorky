#include <stdio.h>
#include <stdlib.h>
#include "Plocha.h"

int vytvorPlochu(struct t_plocha* plocha, int velikost)
{
	int i;

	if (velikost < MIN_VELIKOST || velikost > MAX_VELIKOST)
	{
		return 0;
	}

	plocha->pole = (char*)malloc((size_t)velikost * velikost * sizeof(char));
	if (plocha->pole == NULL)
	{
		return 0;
	}

	plocha->velikost = velikost;
	plocha->delkaVyhry = (velikost < DELKA_VYHRY) ? velikost : DELKA_VYHRY;

	for (i = 0; i < velikost * velikost; i++)
	{
		plocha->pole[i] = PRAZDNE;
	}
	return 1;
}

void zrusPlochu(struct t_plocha* plocha)
{
	free(plocha->pole);                     // uvolneni pameti
	plocha->pole = NULL;
	plocha->velikost = 0;
	plocha->delkaVyhry = 0;
}

enum typTahu vlozTah(struct t_plocha* plocha, int x, int y, char znak)
{
	int index;

	if (x < 1 || x > plocha->velikost || y < 1 || y > plocha->velikost)
	{
		return tahMimoPlochu;
	}

	index = (y - 1) * plocha->velikost + (x - 1);   // prevod x,y na index v poli

	if (plocha->pole[index] != PRAZDNE)
	{
		return tahObsazeno;
	}

	plocha->pole[index] = znak;
	return tahOk;
}

void tiskPlochy(const struct t_plocha* plocha)
{
	int radek, sloupec;
	int n = plocha->velikost;

	printf("\n   ");                        // hlavicka s cisly sloupcu (x)
	for (sloupec = 0; sloupec < n; sloupec++)
	{
		printf(" %-2d ", sloupec + 1);
	}
	printf("\n");

	for (radek = 0; radek < n; radek++)
	{
		printf("%2d ", radek + 1);          // cislo radku (y)
		for (sloupec = 0; sloupec < n; sloupec++)
		{
			printf(" %c ", plocha->pole[radek * n + sloupec]);
			if (sloupec < n - 1)
			{
				printf("|");
			}
		}
		printf("\n");

		if (radek < n - 1)                  // vodorovna cara mezi radky
		{
			printf("   ");
			for (sloupec = 0; sloupec < n; sloupec++)
			{
				printf("---");
				if (sloupec < n - 1)
				{
					printf("+");
				}
			}
			printf("\n");
		}
	}
	printf("\n");
}

int jeVyhraVBode(const struct t_plocha* plocha, int x, int y, char znak)
{
	// 4 osy kontroly: vodorovne, svisle, 2 uhlopricky
	static const int smery[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
	int n = plocha->velikost;
	int radek = y - 1;
	int sloupec = x - 1;
	int smer, k, r, c, pocet;

	if (radek < 0 || radek >= n || sloupec < 0 || sloupec >= n)
	{
		return 0;
	}
	if (plocha->pole[radek * n + sloupec] != znak)
	{
		return 0;
	}

	for (smer = 0; smer < 4; smer++)
	{
		pocet = 1;
		// krok v kladnem smeru osy
		for (k = 1; k < plocha->delkaVyhry; k++)
		{
			r = radek + k * smery[smer][0];
			c = sloupec + k * smery[smer][1];
			if (r < 0 || r >= n || c < 0 || c >= n || plocha->pole[r * n + c] != znak)
			{
				break;
			}
			pocet++;
		}
		// krok v opacnem smeru osy
		for (k = 1; k < plocha->delkaVyhry; k++)
		{
			r = radek - k * smery[smer][0];
			c = sloupec - k * smery[smer][1];
			if (r < 0 || r >= n || c < 0 || c >= n || plocha->pole[r * n + c] != znak)
			{
				break;
			}
			pocet++;
		}
		if (pocet >= plocha->delkaVyhry)
		{
			return 1;
		}
	}
	return 0;
}

int jeVyhra(const struct t_plocha* plocha, char znak)
{
	static const int smery[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
	int n = plocha->velikost;
	int radek, sloupec, smer, k;
	int r, c;

	for (radek = 0; radek < n; radek++)
	{
		for (sloupec = 0; sloupec < n; sloupec++)
		{
			if (plocha->pole[radek * n + sloupec] != znak)
			{
				continue;                   // radu hledame jen od policka s nasim znakem
			}

			for (smer = 0; smer < 4; smer++)
			{
				for (k = 1; k < plocha->delkaVyhry; k++)
				{
					r = radek + k * smery[smer][0];
					c = sloupec + k * smery[smer][1];
					if (r < 0 || r >= n || c < 0 || c >= n || plocha->pole[r * n + c] != znak)
					{
						break;
					}
				}
				if (k == plocha->delkaVyhry)
				{
					return 1;               // dost znaku v rade
				}
			}
		}
	}
	return 0;
}

int jeRemiza(const struct t_plocha* plocha)
{
	int i;
	for (i = 0; i < plocha->velikost * plocha->velikost; i++)
	{
		if (plocha->pole[i] == PRAZDNE)
		{
			return 0;                       // je jeste volne policko
		}
	}
	return 1;
}
