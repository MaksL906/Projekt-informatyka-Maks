#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
public:
    static constexpr float WIDTH = 640.f;
    static constexpr float HEIGHT = 480.f;

private:
    static constexpr int ILOSC_KOLUMN = 6;
    static constexpr int ILOSC_WIERSZY = 7;
    static constexpr float ROZMIAR_BLOKU_Y = 25.f;
    static constexpr float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    int m_licznikKlatek;

public:
    Game();
    void initLevel();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool czyWygrana() const;
    bool czyPrzegrana() const;

    bool zapisz(const std::string& plik) const;
    bool wczytaj(const std::string& plik);
};