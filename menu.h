#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Menu {
private:
    sf::Font m_font;
    std::vector<sf::Text> m_opcje;
    int m_wybranaOpcja;

public:
    Menu(float szerokosc, float wysokosc);
    void draw(sf::RenderTarget& target);
    void moveUp();
    void moveDown();
    int getSelectedItem() const { return m_wybranaOpcja; }
};