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
};