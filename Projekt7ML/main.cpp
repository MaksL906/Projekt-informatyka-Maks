#include <SFML/Graphics.hpp>
#include <iostream>
#include "Game.h"
#include "Menu.h"

enum class StanGry { Menu, Playing, Scores, Wygrana, Exiting };

int main() {
    sf::RenderWindow window(
        sf::VideoMode({static_cast<unsigned int>(Game::WIDTH), static_cast<unsigned int>(Game::HEIGHT)}),
        "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(Game::WIDTH, Game::HEIGHT);
    Game game;
    StanGry stan = StanGry::Menu;
    sf::Clock deltaClock;

    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "Blad: nie udalo sie wczytac czcionki arial.ttf!\n";
    }
    sf::Text napisWyniki(font, L"Brak wyników\nEsc - powrót do menu", 32);
    napisWyniki.setPosition({130.f, 190.f});
    sf::Text napisWygrana(font, L"Wygrana!\nEnter - powrót do menu", 32);
    napisWygrana.setPosition({130.f, 190.f});

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                stan = StanGry::Exiting;
            }

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (stan == StanGry::Menu) {
                    if (keyPressed->code == sf::Keyboard::Key::Up) {
                        menu.moveUp();
                    } else if (keyPressed->code == sf::Keyboard::Key::Down) {
                        menu.moveDown();
                    } else if (keyPressed->code == sf::Keyboard::Key::Enter) {
                        int wybor = menu.getSelectedIndex();

                        if (wybor == 0) {
                            game.initLevel();
                            stan = StanGry::Playing;
                        } else if (wybor == 1) {
                            if (game.wczytaj("zapis.txt")) {
                                stan = StanGry::Playing;
                                std::cout << "Gra wczytana!\n";
                            } else {
                                std::cout << "Blad: nie mozna wczytac pliku zapis.txt!\n";
                            }
                        } else if (wybor == 2) {
                            stan = StanGry::Scores;
                        } else if (wybor == 3) {
                            stan = StanGry::Exiting;
                        }
                    }
                } else if (stan == StanGry::Playing) {
                    if (keyPressed->code == sf::Keyboard::Key::F5 ||
                        (keyPressed->control && keyPressed->code == sf::Keyboard::Key::S)) {
                        if (game.zapisz("zapis.txt")) {
                            std::cout << "Gra zapisana!\n";
                        } else {
                            std::cout << "Blad zapisu pliku!\n";
                        }
                    } else if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        stan = StanGry::Menu;
                    }
                } else if (stan == StanGry::Scores) {
                    if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        stan = StanGry::Menu;
                    }
                } else if (stan == StanGry::Wygrana) {
                    if (keyPressed->code == sf::Keyboard::Key::Enter) {
                        stan = StanGry::Menu;
                    }
                }
            }
        }

        if (stan == StanGry::Exiting) {
            window.close();
            break;
        }

        if (stan == StanGry::Playing) {
            game.update(dt);
            if (game.czyWygrana()) {
                stan = StanGry::Wygrana;
            } else if (game.czyPrzegrana()) {
                stan = StanGry::Menu;
            }
        }

        window.clear(sf::Color(20, 20, 30));
        if (stan == StanGry::Menu) {
            menu.draw(window);
        } else if (stan == StanGry::Playing) {
            game.render(window);
        } else if (stan == StanGry::Scores) {
            window.draw(napisWyniki);
        } else if (stan == StanGry::Wygrana) {
            window.draw(napisWygrana);
        }
        window.display();
    }

    return 0;
}
