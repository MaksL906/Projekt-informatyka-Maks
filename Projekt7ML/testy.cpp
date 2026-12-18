#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include "GameState.h"

int liczbaBledow = 0;

void sprawdz(bool warunek, const std::string& opis) {
    std::cout << (warunek ? "[OK]   " : "[BLAD] ") << opis << "\n";
    if (!warunek) {
        liczbaBledow++;
    }
}

void testPilkaOdbijaSieOdSciany() {
    Pilka pilka(5.f, 100.f, -4.f, 4.f, 6.f);
    pilka.collideWalls(640.f, 480.f);
    sprawdz(pilka.getVx() == 4.f, "pilka po uderzeniu w lewa sciane leci w prawo");
    sprawdz(pilka.getVy() == 4.f, "lewa sciana nie zmienia ruchu w pionie");
}

void testPilkaOdbijaSieOdPaletki() {
    Paletka paletka(320.f, 440.f, 100.f, 20.f, 8.f);

    Pilka trafiona(320.f, 426.f, 4.f, 4.f, 6.f);
    sprawdz(trafiona.collidePaddle(paletka), "pilka trafia w paletke");
    sprawdz(trafiona.getVy() == -4.f, "po trafieniu w paletke pilka leci w gore");

    Pilka obok(100.f, 426.f, 4.f, 4.f, 6.f);
    sprawdz(!obok.collidePaddle(paletka), "pilka obok paletki nie odbija sie");
}

void testPaletkaNieWychodziPozaEkran() {
    Paletka paletka(10.f, 440.f, 100.f, 20.f, 8.f);
    paletka.clampToBounds(640.f);
    sprawdz(paletka.getX() == 50.f, "paletka zatrzymuje sie na lewej krawedzi");

    paletka.setPosition({635.f, 440.f});
    paletka.clampToBounds(640.f);
    sprawdz(paletka.getX() == 590.f, "paletka zatrzymuje sie na prawej krawedzi");
}

void testBlokZnikaPoTrafieniach() {
    Stone blok({0.f, 0.f}, {100.f, 25.f}, 2);
    blok.trafienie();
    sprawdz(!blok.isDestroyed(), "blok z 2 punktami zycia przetrwa 1 trafienie");
    sprawdz(blok.getFillColor() == sf::Color::Red, "blok z 1 punktem zycia jest czerwony");
    blok.trafienie();
    sprawdz(blok.isDestroyed(), "blok z 2 punktami zycia znika po 2 trafieniach");
}

void testZapisIWczytanie() {
    const std::string plik = "test_zapis.txt";

    Paletka paletka(200.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(150.f, 250.f, 4.f, -4.f, 6.f);
    std::vector<Stone> bloki;
    bloki.emplace_back(sf::Vector2f(10.f, 50.f), sf::Vector2f(100.f, 25.f), 3);

    GameState zapis;
    zapis.capture(paletka, pilka, bloki);
    sprawdz(zapis.saveToFile(plik), "gra zapisuje sie do pliku");

    Paletka paletka2(0.f, 0.f, 100.f, 20.f, 8.f);
    Pilka pilka2(0.f, 0.f, 0.f, 0.f, 6.f);
    std::vector<Stone> bloki2;

    GameState odczyt;
    sprawdz(odczyt.loadFromFile(plik), "gra wczytuje sie z pliku");
    odczyt.apply(paletka2, pilka2, bloki2, {100.f, 25.f});

    sprawdz(paletka2.getX() == 200.f, "wczytana pozycja paletki sie zgadza");
    sprawdz(pilka2.getX() == 150.f && pilka2.getY() == 250.f, "wczytana pozycja pilki sie zgadza");
    sprawdz(pilka2.getVx() == 4.f && pilka2.getVy() == -4.f, "wczytana predkosc pilki sie zgadza");
    sprawdz(bloki2.size() == 1 && bloki2[0].getHP() == 3, "wczytane bloki sie zgadzaja");

    std::remove(plik.c_str());
    sprawdz(!odczyt.loadFromFile(plik), "wczytanie nieistniejacego pliku zwraca false");
}

int main() {
    testPilkaOdbijaSieOdSciany();
    testPilkaOdbijaSieOdPaletki();
    testPaletkaNieWychodziPozaEkran();
    testBlokZnikaPoTrafieniach();
    testZapisIWczytanie();

    if (liczbaBledow == 0) {
        std::cout << "\nWszystkie testy przeszly.\n";
        return 0;
    }
    std::cout << "\nLiczba bledow: " << liczbaBledow << "\n";
    return 1;
}
