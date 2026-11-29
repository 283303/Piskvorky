#include <stdlib.h>
#include "Pocitac.h"

static int najdiVyherniTah(struct t_plocha* plocha, char znak, int* x, int* y)
{
	int n = plocha->velikost;
	int radek, sloupec, index;
	int vyhra;

	for (radek = 0; radek < n; radek++)
	{
		for (sloupec = 0; sloupec < n; sloupec++)
		{
			index = radek * n + sloupec;
			if (plocha->pole[index] == PRAZDNE)
			{
				plocha->pole[index] = znak;             // zkusmo vlozime znak
				vyhra = jeVyhraVBode(plocha, sloupec + 1, radek + 1, znak);
				plocha->pole[index] = PRAZDNE;          // a hned vratime zpet
				if (vyhra)
				{
					*x = sloupec + 1;
					*y = radek + 1;
					return 1;
				}
			}
		}
	}
	return 0;
}

static int ohodnotSmer(const struct t_plocha* plocha, int radek, int sloupec, char znak)
{
	static const int smery[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
	int n = plocha->velikost;
	int smer, k, r, c;
	int skore = 0;

	for (smer = 0; smer < 4; smer++)
	{
		int delka = 1;
		int otevreneKonce = 0;

		for (k = 1; k < plocha->delkaVyhry; k++)
		{
			r = radek + k * smery[smer][0];
			c = sloupec + k * smery[smer][1];
			if (r < 0 || r >= n || c < 0 || c >= n)
			{
				break;
			}
			if (plocha->pole[r * n + c] == znak)
			{
				delka++;
			}
			else
			{
				if (plocha->pole[r * n + c] == PRAZDNE)
				{
					otevreneKonce++;
				}
				break;
			}
		}

		for (k = 1; k < plocha->delkaVyhry; k++)
		{
			r = radek - k * smery[smer][0];
			c = sloupec - k * smery[smer][1];
			if (r < 0 || r >= n || c < 0 || c >= n)
			{
				break;
			}
			if (plocha->pole[r * n + c] == znak)
			{
				delka++;
			}
			else
			{
				if (plocha->pole[r * n + c] == PRAZDNE)
				{
					otevreneKonce++;
				}
				break;
			}
		}

		if (delka > 1)
		{
			// delsi rady a otevrene konce maji vyrazne vyssi vahu (blokuje napr. _XXX_)
			int zaklad = delka * delka * delka;
			skore += zaklad * (1 + otevreneKonce);
		}
	}
	return skore;
}

int tahPocitace(struct t_plocha* plocha, char znakPocitac, char znakSoupere, int* x, int* y)
{
	int n = plocha->velikost;
	int stred = n / 2;
	int radek, sloupec;
	int nejlepsiSkore = -1;
	int pocetNejlepsich = 0;
	int vyber;

	if (najdiVyherniTah(plocha, znakPocitac, x, y))     // 1. mohu vyhrat v tomto tahu
	{
		return 1;
	}
	if (najdiVyherniTah(plocha, znakSoupere, x, y))     // 2. musim zablokovat souperovu vyhru
	{
		return 1;
	}
	if (plocha->pole[stred * n + stred] == PRAZDNE)     // 3. obsadim stred
	{
		*x = stred + 1;
		*y = stred + 1;
		return 1;
	}

	// 4. heuristicke ohodnoceni volnych policek (utok + obrana proti otevrenym radam)
	for (radek = 0; radek < n; radek++)
	{
		for (sloupec = 0; sloupec < n; sloupec++)
		{
			int skoreUtok, skoreObrana, celkem;
			if (plocha->pole[radek * n + sloupec] != PRAZDNE)
			{
				continue;
			}
			skoreUtok = ohodnotSmer(plocha, radek, sloupec, znakPocitac);
			skoreObrana = ohodnotSmer(plocha, radek, sloupec, znakSoupere);
			celkem = skoreUtok * 2 + skoreObrana * 3;   // mirna priorita obrany

			if (celkem > nejlepsiSkore)
			{
				nejlepsiSkore = celkem;
				pocetNejlepsich = 1;
			}
			else if (celkem == nejlepsiSkore)
			{
				pocetNejlepsich++;
			}
		}
	}

	if (pocetNejlepsich == 0)                           // plocha je plna
	{
		*x = 0;
		*y = 0;
		return 0;
	}

	vyber = rand() % pocetNejlepsich;
	for (radek = 0; radek < n; radek++)
	{
		for (sloupec = 0; sloupec < n; sloupec++)
		{
			int skoreUtok, skoreObrana, celkem;
			if (plocha->pole[radek * n + sloupec] != PRAZDNE)
			{
				continue;
			}
			skoreUtok = ohodnotSmer(plocha, radek, sloupec, znakPocitac);
			skoreObrana = ohodnotSmer(plocha, radek, sloupec, znakSoupere);
			celkem = skoreUtok * 2 + skoreObrana * 3;

			if (celkem == nejlepsiSkore)
			{
				if (vyber == 0)
				{
					*x = sloupec + 1;
					*y = radek + 1;
					return 1;
				}
				vyber--;
			}
		}
	}
	return 0;
}
