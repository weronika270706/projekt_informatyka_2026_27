#include <SFML/Graphics.hpp>
#pragma once
#include <array> //uzywamy array zmaist stderr

class Stone : public sf:: RectangleShape //Dziedziczenie
{
private:
    int m_punktyZycia; //biezaca wytrzymalosc bloku
    bool m_jestZniszczony; //flaga okreslajaca czy blok zostal zniszcony
    static const std::array<sf::Color, 4> m_colorLUT; //STATYCZNA TABLICA PZREGLODWOA LUT DO MAPOWANIA HP NA KOLOR


public:
    Stone(sf:: Vector2f startPos, sf::Vector2f rozmiar, int L);

    void trafienie();
    //Metoda do zmiany koloru
    void aktualizujKolor();

    //Gettery, czyli funkcje dostepowe
    bool isDestroyed() const
    {
        return m_jestZniszczony;
    }

    int getHp() const
    {
        return m_punktyZycia;
    }

    void draw(sf::RenderTarget& target) const
    {
        if (!m_jestZniszczony)
        {
            target.draw(*this);
        }
    }
};

inline const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, //l=0
    sf::Color::Red, //l=1
    sf::Color::Yellow, //l=2
    sf::Color::Blue, //l=3
};


inline Stone::Stone(sf::Vector2f startPos, sf::Vector2f rozmiar, int L)
{
    m_punktyZycia = L;
    m_jestZniszczony = false;
    // wywoluwanie dziedziczenia na this
    this->setPosition(startPos);
    this->setSize(rozmiar);
    //domyslny obrys
    this->setOutlineThickness(2.f);
    this->setOutlineColor(sf::Color::Black);
    aktualizujKolor();
}

inline void Stone::trafienie()
{
    if (m_jestZniszczony == true)
    {
        return;
    }
    m_punktyZycia--;
    aktualizujKolor();
    if (m_punktyZycia <= 0)
    {
        m_jestZniszczony = true;
    }
}

inline void Stone::aktualizujKolor()
{
    if (m_punktyZycia >= 0 && m_punktyZycia < 4)
    {
        this->setFillColor(m_colorLUT[m_punktyZycia]);
    }
}

