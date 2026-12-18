#include "Game.h"
#include "GameState.h"
#include <iostream>
#include <algorithm>

Game::Game()
    : m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(320.f, 350.f, 4.f, -4.f, 6.f),
      m_licznikKlatek(0)
{
    initLevel();
}

void Game::initLevel() {
    m_paletka.setPosition({320.f, 440.f});
    m_pilka.reset({320.f, 350.f}, {4.f, -4.f});
    m_bloki.clear();

    for (int y = 0; y < ILOSC_WIERSZY; ++y) {
        for (int x = 0; x < ILOSC_KOLUMN; ++x) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(
                sf::Vector2f(posX, posY),
                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                L
            );
        }
    }
}

void Game::update(sf::Time dt) {
    (void)dt;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);

    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    for (auto& blok : m_bloki) {
        if (!blok.isDestroyed()) {
            float pX = m_pilka.getX(), pY = m_pilka.getY(), pR = m_pilka.getRadius();
            sf::Vector2f bPos = blok.getPosition();
            sf::Vector2f bSize = blok.getSize();

            bool wPoziomie = (pX + pR >= bPos.x) && (pX - pR <= bPos.x + bSize.x);
            bool wPionie = (pY + pR >= bPos.y) && (pY - pR <= bPos.y + bSize.y);

            if (wPoziomie && wPionie) {
                blok.trafienie();
                m_pilka.bounceY();
                break;
            }
        }
    }

    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
            [](const Stone& s) { return s.isDestroyed(); }),
        m_bloki.end()
    );

    m_licznikKlatek++;
    if (m_licznikKlatek % 10 == 0) {
        std::cout << "x=" << m_pilka.getX() << " y=" << m_pilka.getY()
                  << " vx=" << m_pilka.getVx() << " vy=" << m_pilka.getVy() << std::endl;
    }

    if (czyPrzegrana()) {
        std::cout << "MISS! KONIEC GRY\n";
    }
}

bool Game::czyWygrana() const {
    return m_bloki.empty();
}

bool Game::czyPrzegrana() const {
    return m_pilka.getY() - m_pilka.getRadius() > HEIGHT;
}

bool Game::zapisz(const std::string& plik) const {
    GameState state;
    state.capture(m_paletka, m_pilka, m_bloki);
    return state.saveToFile(plik);
}

bool Game::wczytaj(const std::string& plik) {
    GameState state;
    if (!state.loadFromFile(plik)) {
        return false;
    }
    state.apply(m_paletka, m_pilka, m_bloki, {ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y});
    return true;
}

void Game::render(sf::RenderTarget& target) {
    m_paletka.draw(target);
    m_pilka.draw(target);

    for (const auto& blok : m_bloki) {
        blok.draw(target);
    }
}
