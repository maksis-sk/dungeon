# Dungeon

Jednoduchá hra v termináli (jazyk C, Windows).
Hráč `@` chodí po mape, zbiera predmety, bojuje s nepriateľmi a musí zabiť draka `D`.

## Preklad a spustenie

```
gcc hra.c -o hra.exe
hra.exe
```

## Ovládanie

`W A S D` – pohyb (vojdeš do nepriateľa = útok), `I` – inventár, `Q` – koniec.

## Prvky

| Prvok | Kde v kóde (`hra.c`) |
|---|---|
| Quality of Life | `kresli()`, `_getch()` v `main()` – ovládanie bez Enter |
| Mapa | pole `mapa`, `nacitaj_mapu()`, `pohyb()` – mapa 50×25 (labyrint, katakomby) |
| Inventár | pole `predmety` (3 typy × 5), `pridaj_predmet()`, `pouzi_predmet()`, `obrazovka_inventara()` |
| Boj | pole `typy` (5 nepriateľov), `boj()`, `najdi_nepriatela()` |
| Levely | `xp_na_level()`, `pridaj_xp()` – max 10 levelov |
