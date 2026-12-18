#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent,
    sf::Color::Red,
    sf::Color::Yellow,
    sf::Color::Blue,
};

int main() {
    const float WIDTH  = 640.f;
    const float HEIGHT = 480.f;

    sf::RenderWindow window(
        sf::VideoMode({static_cast<unsigned int>(WIDTH), static_cast<unsigned int>(HEIGHT)}),
        "Arkanoid z blokami"
    );
    window.setFramerateLimit(60);

    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 350.f, 4.f, -4.f, 6.f);

    std::vector<Stone> bloki;
    
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }

    int licznikKlatek = 0;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            pal.moveLeft();
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            pal.moveRight();
        }

        pal.clampToBounds(WIDTH);

        pilka.move();
        pilka.collideWalls(WIDTH, HEIGHT);
        
        if (pilka.collidePaddle(pal)) {
            std::cout << "HIT PADDLE\n";
        }

        for (auto& blok : bloki) {
            if (!blok.isDestroyed()) {
                float pX = pilka.getX(), pY = pilka.getY(), pR = pilka.getRadius();
                sf::Vector2f bPos = blok.getPosition();
                sf::Vector2f bSize = blok.getSize();
                
                bool wPoziomie = (pX + pR >= bPos.x) && (pX - pR <= bPos.x + bSize.x);
                bool wPionie = (pY + pR >= bPos.y) && (pY - pR <= bPos.y + bSize.y);
                
                if (wPoziomie && wPionie) {
                    blok.trafienie();
                    pilka.bounceY();
                    break; 
                }
            }
        }

        licznikKlatek++;
        if (licznikKlatek % 10 == 0) {
            std::cout << "x=" << pilka.getX() << " y=" << pilka.getY()
                      << " vx=" << pilka.getVx() << " vy=" << pilka.getVy() << std::endl;
        }

        if (pilka.getY() - pilka.getRadius() > HEIGHT) {
            std::cout << "MISS! KONIEC GRY\n";
            window.close();
        }

        window.clear(sf::Color(20, 20, 30));
        
        pal.draw(window);
        pilka.draw(window);
        
        for (const auto& blok : bloki) {
            blok.draw(window);
        }
        
        window.display();
    }

    std::cout << "Nacisnij Enter, aby zamknac okno konsoli...";
    std::cin.get();

    return 0;
}