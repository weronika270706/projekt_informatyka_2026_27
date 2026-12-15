#include <SFML/Graphics.hpp>
#pragma once
#include "paletka.h"
#include "pilka.h"
#include "Stone.h"
#include <vector>
#include "GameState.h"


class Game {
    private:
    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_pauza = false;
    GameState m_zapis;

    void processEvents();
    void update(sf::Time dt);
    void render();

    public:
    Game();
    void run();
};