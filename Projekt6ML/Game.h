#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

class Game {
private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    int m_licznikKlatek;

public:
    static constexpr float WIDTH = 640.f;
    static constexpr float HEIGHT = 480.f;

    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool czyPrzegrana() const;
};