#include "Menu.h"
#include <iostream>

Menu::Menu(float szerokosc, float wysokosc)
    : m_wybranaOpcja(0) {
    if (!m_font.openFromFile("/System/Library/Fonts/Supplemental/Arial.ttf")) {
        std::cout << "Nie udalo sie wczytac czcionki!\n";
    }

    const std::vector<std::string> NAZWY = {"Nowa gra", "Wczytaj gre", "Wyjscie"};
    const float ODSTEP = wysokosc / (NAZWY.size() + 1);

    for (int i = 0; i < (int)NAZWY.size(); i++) {
        sf::Text tekst(m_font, NAZWY[i], 40);
        sf::FloatRect granice = tekst.getLocalBounds();
        tekst.setOrigin({granice.position.x + granice.size.x / 2, granice.position.y + granice.size.y / 2});
        tekst.setPosition({szerokosc / 2, ODSTEP * (i + 1)});
        tekst.setFillColor(sf::Color::White);
        m_opcje.push_back(tekst);
    }
    m_opcje[m_wybranaOpcja].setFillColor(sf::Color::Cyan);
}

void Menu::moveUp() {
    if (m_wybranaOpcja > 0) {
        m_opcje[m_wybranaOpcja].setFillColor(sf::Color::White);
        m_wybranaOpcja--;
        m_opcje[m_wybranaOpcja].setFillColor(sf::Color::Cyan);
    }
}

void Menu::moveDown() {
    if (m_wybranaOpcja < (int)m_opcje.size() - 1) {
        m_opcje[m_wybranaOpcja].setFillColor(sf::Color::White);
        m_wybranaOpcja++;
        m_opcje[m_wybranaOpcja].setFillColor(sf::Color::Cyan);
    }
}

void Menu::draw(sf::RenderTarget& target) {
    for (auto& tekst : m_opcje) {
        target.draw(tekst);
    }
}