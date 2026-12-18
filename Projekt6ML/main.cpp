#include <SFML/Graphics.hpp>
#include <iostream>
#include "Game.h"
#include "Menu.h"

enum class GameState { Menu, Playing, Scores, Exiting };

int main() {
    sf::RenderWindow window(
        sf::VideoMode({static_cast<unsigned int>(Game::WIDTH), static_cast<unsigned int>(Game::HEIGHT)}),
        "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(Game::WIDTH, Game::HEIGHT);
    Game game;
    GameState currentState = GameState::Menu;
    sf::Clock deltaClock;

    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "Blad: nie udalo sie wczytac czcionki arial.ttf!\n";
    }
    sf::Text napisWyniki(font, L"Brak wyników\nEsc - powrót do menu", 32);
    napisWyniki.setPosition({130.f, 190.f});

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                currentState = GameState::Exiting;
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == GameState::Menu) {
                    if (keyPressed->code == sf::Keyboard::Key::Up) {
                        menu.moveUp();
                    } else if (keyPressed->code == sf::Keyboard::Key::Down) {
                        menu.moveDown();
                    } else if (keyPressed->code == sf::Keyboard::Key::Enter) {
                        int wybor = menu.getSelectedIndex();

                        if (wybor == 0) {
                            game = Game();
                            currentState = GameState::Playing;
                        } else if (wybor == 1) {
                            currentState = GameState::Scores;
                        } else if (wybor == 2) {
                            currentState = GameState::Exiting;
                        }
                    }
                } else if (currentState == GameState::Playing || currentState == GameState::Scores) {
                    if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        currentState = GameState::Menu;
                    }
                }
            }
        }

        if (currentState == GameState::Exiting) {
            window.close();
            break;
        }

        if (currentState == GameState::Playing) {
            game.update(dt);
            if (game.czyPrzegrana()) {
                currentState = GameState::Menu;
            }
        }

        window.clear(sf::Color(20, 20, 30));
        if (currentState == GameState::Menu) {
            menu.draw(window);
        } else if (currentState == GameState::Playing) {
            game.render(window);
        } else if (currentState == GameState::Scores) {
            window.draw(napisWyniki);
        }
        window.display();
    }

    return 0;
}
