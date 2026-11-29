# Scenár obhajoby projektu Piškvorky (BPC-PC1T · 5 minút)

Tento dokument dopĺňa prezentáciu [Prezentace_Piskvorky.pptx](file:///c:/agneti/Piskvorky/Prezentace_Piskvorky.pptx) (každá snímka má rovnaké poznámky aj priamo v **Poznámkach lektora / Speaker Notes** v PowerPointe).

> **Pred obhajobou:** Na snímke 1 doplň svoje meno do poľa `[Doplňte svoje meno]` a maj vopred otvorený terminál v zložke s `Piskvorky.exe`, aby si nestrácal čas pri živej ukážke.

---

## Časový harmonogram (presne 5:00)

| Čas | Trvanie | Snímka | Hlavná pointa |
| :---: | :---: | :--- | :--- |
| **0:00 – 0:20** | 20 s | 1. Titulná snímka | Predstavenie projektu a osnova obhajoby |
| **0:20 – 0:55** | 35 s | 2. Zadanie a funkcie | Všetky 4 parametre + bonusová AI + kritériá BPC-PC1T |
| **0:55 – 1:40** | 45 s | 3. Architektúra | 3 moduly (`Plocha`, `Hraci`, `Pocitac`), zapuzdrenie cez `static`, 0 globálnych premenných |
| **1:40 – 2:25** | 45 s | 4. Dátové štruktúry & pamäť | 2D → 1D indexovanie `(y-1)*n + (x-1)`, bezpečný `realloc` cez `novePole` |
| **2:25 – 3:15** | 50 s | 5. Algoritmy & AI | `jeVyhraVBode` v `O(delkaVyhry)` + 4-úrovňový rozhodovací strom AI (`ohodnotSmer`) |
| **3:15 – 4:40** | 1:25 | 6. Vstupy + **Živá ukážka** | 25 s validácia vstupov + **60 s živé demo** v termináli |
| **4:40 – 5:00** | 20 s | 7. Zhrnutie & otázky | Zhrnutie podľa kritérií a pozvanie na otázky |

---

## Plán živej ukážky (60 sekúnd na snímke 6)

1. Spusti `Piskvorky.exe` → krátko ukáž hlavné menu (`M`, `S`, `L`, `Q`).
2. Zvoľ **`S` (Hra proti počítaču)** → ukáž uloženie/načítanie mena hráča.
3. Zadaj plochu **`3`** (alebo `5`), ukáž **jeden neplatný vstup** (napr. `2,3abc` alebo prázdny Enter), že program nespadne a znova sa opýta.
4. Odohraj rýchle 3–4 ťahy proti AI (ukáž, že AI blokuje hrozby / hrá rozumne).
5. Po ukončení kola stlač **`L`** → zobraz **Leaderboard (TOP 10)** a ukonči cez `Q`.

---

## Najčastejšie otázky skúšajúceho a stručné odpovede

1. **Prečo používate 1D pole namiesto 2D `char**`?**
   - Stačí jedna alokácia `malloc` a jedno `free` — menšie riziko memory leaku, dáta sú súvislo v pamäti a prevod `(y - 1) * n + (x - 1)` je triviálny a rýchly.
2. **Prečo robíte `realloc` do pomocného ukazovateľa `novePole`?**
   - Ak by `realloc` vrátil `NULL`, pri priamom priradení `pole = realloc(pole, ...)` by sa stratil pôvodný ukazovateľ (memory leak). Navyše príznak `chybaAlokace` zabráni prepísaniu `leaderboard.txt` neúplnými dátami.
3. **Ako presne funguje kontrola výhry?**
   - Funkcia `jeVyhraVBode` po každom ťahu skontroluje iba 4 osi (vodorovná, zvislá, 2 uhlopriečky) prechádzajúce práve vloženým políčkom `(x, y)` v kladnom aj zápornom smere → zložitosť `O(delkaVyhry)` namiesto `O(n²)`.
4. **Ako funguje umelá inteligencia na väčších plochách (5×5–10×10)?**
   - V 4 krokoch: (1) výhra v 1 ťahu, (2) blok výhry v 1 ťahu, (3) stred plochy, (4) heuristika `ohodnotSmer`, ktorá hodnotí dĺžku súvislých radov a otvorené konce (s miernou prioritou obrany `3×` vs. útok `2×`), takže blokuje aj otvorené trojice `_XXX_`.
5. **Prečo nemáte použité `union`?**
   - Všetky atribúty `t_plocha` aj `t_zaznam` potrebujem čítať súčasne; použitie únie by len znížilo čitateľnosť bez technického prínosu.
6. **Prečo porovnávate `nejmensiTahy` v jednom rebríčku naprieč rôznymi veľkosťami plochy?**
   - Zadanie špecifikuje jeden TOP 10 rebríček; primárnym kritériom zoradenia je počet výhier a `nejmensiTahy` rozhoduje pri zhode. Štruktúru `t_zaznam` možno ľahko rozšíriť o rozmer plochy.
