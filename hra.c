// Dungeon - hrac (@) musi prejst mapu a zabit draka (D)
// Prvky: QoL, Mapa, Inventar, Boj, Levely
// preklad: gcc hra.c -o hra.exe

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>   // _getch()

#define W 50
#define H 25
#define MAX_INV 10
#define MAX_NEPRIATELOV 30
#define MAX_LEVEL 10

// PRVOK: MAPA
// # stena, P hrac, ) zbran, [ brnenie, ! elixir, s g o G D nepriatelia
// pred dverami a pred predmetmi stoja nepriatelia, treba ich zabit
// k drakovi sa da prejst len cez golema (G)
// vpravo hore je labyrint, dole su katakomby
char mapa[H][W + 1] = {
    "##################################################",
    "#........#.....#.....#...#..[..##...s!#.........##",
    "#.P......#.....#.)...#...#.....##.#.###.###.######",
    "#.......s......#.#####...#...!.##.#.....#[#.....##",
    "#.....!..#......s.....g...s....##.#######g#####.##",
    "#........#...........############...#.....#.....##",
    "#........#.....g.....#.........####.#.#.###.###.##",
    "###############.######........g...#...#.#...#!#.##",
    "#........#.#!#.......#...!.....##.#####.#.###.#.##",
    "#.[.#....#.#.#.......#.........##...#)o.#.#...#.##",
    "#...#...s...s.........o....###.####.#####.#.###.##",
    "#####....#...........#.....#)#.##.........#.....##",
    "#........#...........#......g..###################",
    "#........######.################.................#",
    "#....#####s....o.....#......#[##....[.......!....#",
    "#.#..#...#.###.......#......#.##.................#",
    "#.#..#.!.#...#......o........s..o.............!..#",
    "#.####...#.).#....[..#..!......#........G........#",
    "#s....g..#...#.......#.........#########.#########",
    "####.###########################.................#",
    "#...s.....!.#...........#....).#...#.........#...#",
    "#.....#.....#..g..#.....#..o...#........D........#",
    "#.....#..s..#.....#..s..#......#...#.........#...#",
    "#..!..#.........[.#..........!.#.................#",
    "##################################################",
};

// PRVOK: INVENTAR - predmety
#define ZBRAN   0
#define BRNENIE 1
#define ELIXIR  2

typedef struct {
    char meno[20];
    int typ;
    int sila;   // +utok / +obrana / +zivoty
} Predmet;

Predmet predmety[15] = {
    // zbrane
    {"Noz",            ZBRAN, 1},
    {"Dyka",           ZBRAN, 2},
    {"Mec",            ZBRAN, 4},
    {"Sekera",         ZBRAN, 6},
    {"Excalibur",      ZBRAN, 9},
    // brnenia
    {"Kozena vesta",   BRNENIE, 1},
    {"Kruzkove brnenie", BRNENIE, 2},
    {"Stit",           BRNENIE, 3},
    {"Platove brnenie", BRNENIE, 4},
    {"Dracie brnenie", BRNENIE, 6},
    // elixiry
    {"Bylinkovy caj",  ELIXIR, 5},
    {"Maly elixir",    ELIXIR, 10},
    {"Elixir",         ELIXIR, 20},
    {"Velky elixir",   ELIXIR, 35},
    {"Zazracny elixir", ELIXIR, 100},
};

// PRVOK: BOJ - nepriatelia
typedef struct {
    char meno[20];
    char znak;
    int zivoty;
    int utok;
    int obrana;
    int xp;
} TypNepriatela;

TypNepriatela typy[5] = {
    {"Skorpion",  's',  8,  3, 0,   5},
    {"Goblin",    'g', 14,  5, 1,  10},
    {"Ork",       'o', 28,  9, 3,  25},
    {"Golem",     'G', 40, 10, 6,  40},
    {"Drak",      'D', 100, 12, 4, 100},
};

// nepriatel na mape
typedef struct {
    int x, y;
    int typ;
    int zivoty;
} Nepriatel;

Nepriatel nepriatelia[MAX_NEPRIATELOV];
int pocet_nepriatelov = 0;

// hrac
int hrac_x, hrac_y;
int zivoty = 30, max_zivoty = 30;
int utok = 4, obrana = 1;
int level = 1, xp = 0;
int zbran = -1;     // -1 = nic
int brnenie = -1;
int inventar[MAX_INV];
int pocet_predmetov = 0;

int vyhra = 0;
char sprava[200] = "Vitaj! Najdi a zabi draka (D).";

// PRVOK: LEVELY
int xp_na_level(void)
{
    return level * 10;
}

void pridaj_xp(int kolko)
{
    xp += kolko;
    while (xp >= xp_na_level() && level < MAX_LEVEL) {
        xp -= xp_na_level();
        level++;
        max_zivoty += 5;
        utok += 2;
        obrana += 1;
        zivoty = max_zivoty;
        strcat(sprava, " LEVEL UP!");
    }
}

// PRVOK: INVENTAR
void pridaj_predmet(int predmet)
{
    if (pocet_predmetov >= MAX_INV) {
        sprintf(sprava, "Inventar je plny!");
        return;
    }
    inventar[pocet_predmetov] = predmet;
    pocet_predmetov++;
    sprintf(sprava, "Nasiel si: %s", predmety[predmet].meno);
}

// posunie predmety dolava
void odstran_predmet(int k)
{
    for (int i = k; i < pocet_predmetov - 1; i++) {
        inventar[i] = inventar[i + 1];
    }
    pocet_predmetov--;
}

void pouzi_predmet(int k)
{
    int p = inventar[k];

    if (predmety[p].typ == ZBRAN) {
        int stara = zbran;
        zbran = p;
        if (stara == -1) odstran_predmet(k);
        else inventar[k] = stara;
        sprintf(sprava, "Vzal si do ruky: %s", predmety[p].meno);
    }
    else if (predmety[p].typ == BRNENIE) {
        int stare = brnenie;
        brnenie = p;
        if (stare == -1) odstran_predmet(k);
        else inventar[k] = stare;
        sprintf(sprava, "Oblieko si: %s", predmety[p].meno);
    }
    else if (predmety[p].typ == ELIXIR) {
        zivoty += predmety[p].sila;
        if (zivoty > max_zivoty) zivoty = max_zivoty;
        odstran_predmet(k);
        sprintf(sprava, "Vypil si %s. Zivoty: %d", predmety[p].meno, zivoty);
    }
}

void obrazovka_inventara(void)
{
    while (1) {
        system("cls");
        printf("===== INVENTAR =====\n\n");
        printf("Zbran:   %s\n", zbran == -1 ? "-" : predmety[zbran].meno);
        printf("Brnenie: %s\n\n", brnenie == -1 ? "-" : predmety[brnenie].meno);

        if (pocet_predmetov == 0) printf("(prazdny)\n");
        for (int i = 0; i < pocet_predmetov; i++) {
            Predmet p = predmety[inventar[i]];
            if (p.typ == ZBRAN)   printf("%d) %s  (+%d utok)\n", i, p.meno, p.sila);
            if (p.typ == BRNENIE) printf("%d) %s  (+%d obrana)\n", i, p.meno, p.sila);
            if (p.typ == ELIXIR)  printf("%d) %s  (+%d zivotov)\n", i, p.meno, p.sila);
        }
        printf("\n%s\n", sprava);
        printf("\nStlac cislo predmetu na pouzitie, alebo I na navrat.\n");

        char c = _getch();
        if (c == 'i' || c == 'I') return;
        if (c >= '0' && c <= '9' && c - '0' < pocet_predmetov) {
            pouzi_predmet(c - '0');
        }
    }
}

// PRVOK: BOJ
int celkovy_utok(void)
{
    if (zbran == -1) return utok;
    return utok + predmety[zbran].sila;
}

int celkova_obrana(void)
{
    if (brnenie == -1) return obrana;
    return obrana + predmety[brnenie].sila;
}

int najdi_nepriatela(int x, int y)
{
    for (int i = 0; i < pocet_nepriatelov; i++) {
        if (nepriatelia[i].x == x && nepriatelia[i].y == y && nepriatelia[i].zivoty > 0)
            return i;
    }
    return -1;
}

void boj(int i)
{
    TypNepriatela t = typy[nepriatelia[i].typ];

    // hrac
    int dmg = celkovy_utok() - t.obrana + rand() % 3;
    if (dmg < 1) dmg = 1;
    nepriatelia[i].zivoty -= dmg;

    if (nepriatelia[i].zivoty <= 0) {
        mapa[nepriatelia[i].y][nepriatelia[i].x] = '.';
        sprintf(sprava, "Zabil si: %s! +%d XP.", t.meno, t.xp);
        pridaj_xp(t.xp);
        if (t.znak == 'D') vyhra = 1;
        return;
    }

    // nepriatel
    int dmg2 = t.utok - celkova_obrana() + rand() % 3;
    if (dmg2 < 1) dmg2 = 1;
    zivoty -= dmg2;

    sprintf(sprava, "Udrel si %s za %d (ma %d HP). %s ta udrel za %d.",
            t.meno, dmg, nepriatelia[i].zivoty, t.meno, dmg2);
}

// PRVOK: MAPA - pohyb
void nacitaj_mapu(void)
{
    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            char c = mapa[y][x];
            if (c == 'P') {
                hrac_x = x;
                hrac_y = y;
                mapa[y][x] = '.';
            }
            for (int t = 0; t < 5; t++) {
                if (c == typy[t].znak) {
                    nepriatelia[pocet_nepriatelov].x = x;
                    nepriatelia[pocet_nepriatelov].y = y;
                    nepriatelia[pocet_nepriatelov].typ = t;
                    nepriatelia[pocet_nepriatelov].zivoty = typy[t].zivoty;
                    pocet_nepriatelov++;
                }
            }
        }
    }
}

void pohyb(int dx, int dy)
{
    int nx = hrac_x + dx;
    int ny = hrac_y + dy;

    if (mapa[ny][nx] == '#') return;

    int n = najdi_nepriatela(nx, ny);
    if (n != -1) {
        boj(n);
        return;
    }

    hrac_x = nx;
    hrac_y = ny;

    // predmet
    char c = mapa[ny][nx];
    if (c == ')' || c == '[' || c == '!') {
        if (pocet_predmetov < MAX_INV) mapa[ny][nx] = '.';
        if (c == ')') pridaj_predmet(rand() % 5);
        if (c == '[') pridaj_predmet(5 + rand() % 5);
        if (c == '!') pridaj_predmet(10 + rand() % 5);
    }
}

// PRVOK: QUALITY OF LIFE - kreslenie
void kresli(void)
{
    system("cls");

    for (int y = 0; y < H; y++) {
        for (int x = 0; x < W; x++) {
            if (x == hrac_x && y == hrac_y) printf("@");
            else printf("%c", mapa[y][x]);
        }
        printf("\n");
    }

    printf("\nZivoty: %d/%d   Utok: %d   Obrana: %d\n",
           zivoty, max_zivoty, celkovy_utok(), celkova_obrana());
    printf("Level: %d   XP: %d/%d\n", level, xp, xp_na_level());
    printf("Zbran: %s   Brnenie: %s\n",
           zbran == -1 ? "-" : predmety[zbran].meno,
           brnenie == -1 ? "-" : predmety[brnenie].meno);
    printf("\n%s\n", sprava);
    printf("\n[WASD] pohyb   [I] inventar   [Q] koniec\n");
}

int main(void)
{
    system("mode con cols=60 lines=36");   // vacsie okno konzoly
    srand(time(NULL));
    nacitaj_mapu();

    while (1) {
        kresli();

        if (zivoty <= 0) {
            printf("\n*** GAME OVER ***\n");
            _getch();
            break;
        }
        if (vyhra) {
            printf("\n*** VYHRAL SI! Drak je mrtvy. ***\n");
            _getch();
            break;
        }

        char c = _getch();   // bez Enter
        if (c == 'w' || c == 'W') pohyb(0, -1);
        if (c == 's' || c == 'S') pohyb(0, 1);
        if (c == 'a' || c == 'A') pohyb(-1, 0);
        if (c == 'd' || c == 'D') pohyb(1, 0);
        if (c == 'i' || c == 'I') obrazovka_inventara();
        if (c == 'q' || c == 'Q') break;
    }
    return 0;
}
