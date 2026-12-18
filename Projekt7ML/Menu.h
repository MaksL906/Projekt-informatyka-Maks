#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>

class Menu {
private:
    static constexpr int MAX_LICZBA_POZIOMOW = 4;
    sf::Font m_font;
    std::vector<sf::Text> m_items;
    int m_selectedIndex;

public:
    Menu(float width, float height) : m_selectedIndex(0) {
        if (!m_font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
            std::cerr << "Blad: nie udalo sie wczytac czcionki arial.ttf!\n";
        }

        std::vector<std::wstring> napisy = {
            L"Nowa gra",
            L"Wczytaj grę",
            L"Wyniki",
            L"Wyjście"
        };

        for (int i = 0; i < MAX_LICZBA_POZIOMOW; ++i) {
            m_items.emplace_back(m_font, napisy[i], 32);
            m_items[i].setFillColor(i == 0 ? sf::Color::Red : sf::Color::White);
            m_items[i].setPosition({
                width / 2.f - 90.f,
                height / (MAX_LICZBA_POZIOMOW + 1) * (i + 1)
            });
        }
    }

    void moveUp() {
        m_items[m_selectedIndex].setFillColor(sf::Color::White);
        m_selectedIndex = (m_selectedIndex - 1 + MAX_LICZBA_POZIOMOW) % MAX_LICZBA_POZIOMOW;
        m_items[m_selectedIndex].setFillColor(sf::Color::Red);
    }

    void moveDown() {
        m_items[m_selectedIndex].setFillColor(sf::Color::White);
        m_selectedIndex = (m_selectedIndex + 1) % MAX_LICZBA_POZIOMOW;
        m_items[m_selectedIndex].setFillColor(sf::Color::Red);
    }

    int getSelectedIndex() const {
        return m_selectedIndex;
    }

    void draw(sf::RenderWindow& window) const {
        for (const auto& item : m_items) {
            window.draw(item);
        }
    }
};