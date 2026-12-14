#include <SFML/Graphics.hpp>
#pragma once
#include "paletka.h"
#include "pilka.h"
#include "Stone.h"
#include <vector>


class Game {
    private:
    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;

    void processEvents();
    void update(sf::Time dt);
    void render();

    public:
    Game();
    void run();
};