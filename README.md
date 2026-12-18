# Arkanoid – projekt semestralny

**Autor:** Maksymilian Lau

Projekt z Etapu I: gra zręcznościowa Arkanoid napisana obiektowo w C++ z użyciem biblioteki SFML 3.1.0. Repozytorium zawiera kolejne etapy pracy z zajęć. **Wersja końcowa gry jest w folderze `Projekt7ML`.**

## Postęp prac

| Data zajęć | Folder | Co zostało zrobione |
|---|---|---|
| 27.10.2026 | `Lab2` | Struktury w języku C: pomiary ze stacji pogodowych, obliczanie energii z próbek mocy |
| 03.11.2026 | `Lab3` | Pierwsze klasy `Pilka` i `Paletka`, ruch i granice ekranu, wynik w konsoli |
| 10.11.2026 | `Projekt4ML` | Okno SFML, rysowanie piłki i paletki, sterowanie, odbicia |
| 17.11.2026 | `Projekt5ML` | Klasa `Stone` (dziedziczenie po `sf::RectangleShape`), plansza 7x6 bloków |
| 24.11.2026 | `Projekt6ML` | Klasa `Game`, menu główne i stany gry |
| 01.12.2026 | `Projekt7ML` | Zapis i odczyt gry (`GameState`), ekran wygranej, testy klas |


## Sterowanie (Projekt7ML)

| Klawisz | Działanie |
|---|---|
| Strzałki góra/dół, Enter | Wybór opcji w menu |
| A / D lub strzałki lewo/prawo | Ruch paletki |
| F5 lub Ctrl+S | Zapis gry do pliku `zapis.txt` |
| Esc | Powrót do menu |

Niebieskie bloki wymagają 3 trafień, żółte 2, a czerwone 1. Zbicie wszystkich bloków oznacza wygraną, a utrata piłki kończy grę.

## Podział na klasy (Projekt7ML)

| Plik | Odpowiedzialność |
|---|---|
| `main.cpp` | Okno, pętla główna, obsługa klawiszy i stany programu |
| `Game` | Przebieg rozgrywki: plansza, ruch, kolizje z blokami, wygrana i przegrana |
| `Paletka` | Położenie i ruch paletki, pilnowanie granic ekranu |
| `Pilka` | Ruch piłki, odbicia od ścian i paletki |
| `Stone` | Pojedynczy blok: punkty życia i kolor |
| `Menu` | Wyświetlanie menu i wybór opcji |
| `GameState` | Zapis stanu gry do pliku i jego odczyt |
| `testy.cpp` | Automatyczne testy klas, działające bez otwierania okna |

## Kompilacja (Windows)

Potrzebne są MinGW-w64 (g++) oraz SFML 3.1.0. Nie ma ich w repozytorium ze względu na rozmiar.

1. W folderze projektu uruchom `run.bat`. Powstanie plik `sfml-app.exe`.
2. Skopiuj pliki `.dll` z `SFML-3.1.0/bin` oraz biblioteki MinGW z `mingw64/bin` obok `sfml-app.exe`.
3. Uruchom `sfml-app.exe`.

## Testy

W folderze `Projekt7ML` uruchom `testy.bat`. Sprawdzane są odbicia piłki, granice ruchu paletki, niszczenie bloków oraz zapis i odczyt gry.
