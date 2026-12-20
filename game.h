#include <SFML/Graphics.hpp>
#pragma once
#include "paletka.h"
#include "pilka.h"
#include "Stone.h"
#include <vector>


class Game {
private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;

public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    const Paletka& getPaletka() const { return m_paletka; }
    const Pilka& getPilka() const { return m_pilka; }
    const std::vector<Stone>& getBloki() const { return m_bloki; }

    Paletka& getPaletka() { return m_paletka; }
    Pilka& getPilka() { return m_pilka; }
    std::vector<Stone>& getBloki() { return m_bloki; }
};