#include "game.h"
#include <iostream>
#include <optional>
#include <algorithm>

const float WIDTH = 640.f;
const float HEIGHT = 480.f;

Game::Game()
    : m_window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Arkanoid test"),
      m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),
      m_pilka(320.f, 300.f, 4.f, 3.f, 8.f) {
      m_window.setFramerateLimit(60);

    // generowanie poziomu
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int L = 0;
            if (y == 0)
                L = 1;
            if (y >= 1)
                L = 2;
            if (y >= 2)
                L = 3;
            m_bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), L);
        }
    }
}

void Game::run() {
    while (m_window.isOpen()) {
        sf::Time dt = m_deltaClock.restart();
        processEvents();
        if (!m_pauza) {
            update(dt);
        }
        render();
    }
}

void Game::processEvents() {
    while (const std::optional event = m_window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            m_window.close();
        }
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (keyPressed->scancode == sf::Keyboard::Scancode::P) {
                m_pauza = !m_pauza;   // przełącz pauzę
                if (m_pauza) {
                    m_zapis.capture(m_paletka, m_pilka, m_bloki);  // zrób "zdjęcie"
                    std::cout << "PAUZA - zapisano stan gry\n";
                }
            }
            //zapis gry do pliku po naciśnięciu S
            if (keyPressed->scancode == sf::Keyboard::Scancode::S) {
                GameState zapis;
                zapis.capture(m_paletka, m_pilka, m_bloki);
                if (zapis.saveToFile("zapis.txt")) {
                    std::cout << "Gra zapisana!\n";
                } else {
                    std::cout << "Blad zapisu!\n";
                }
            }
        }
    }
}

void Game::update(sf::Time dt) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
        m_paletka.moveLeft();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
        m_paletka.moveRight();
    }
    m_paletka.clampToBounds(WIDTH);

    m_pilka.move();
    m_pilka.collideWalls(WIDTH, HEIGHT);
    if (m_pilka.collidePaddle(m_paletka)) {
        std::cout << "HIT PADDLE\n";
    }

    // kolizja piłki z blokami
    sf::FloatRect pilkaBounds({m_pilka.getX() - m_pilka.getRadius(), m_pilka.getY() - m_pilka.getRadius()},
                              {2.f * m_pilka.getRadius(), 2.f * m_pilka.getRadius()});
    for (auto& stone : m_bloki) {
        if (stone.getGlobalBounds().findIntersection(pilkaBounds)) {
            stone.trafienie();
            m_pilka.bounceY();
            break; // najwyżej jedno trafienie w klatce
        }
    }

    // Usuwanie zniszczonych blokow
    m_bloki.erase(
        std::remove_if(m_bloki.begin(), m_bloki.end(),
                       [](const Stone& s) { return s.isDestroyed(); }),
        m_bloki.end()
    );

    if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT) {
        std::cout << "MISS! KONIEC GRY\n";
        m_window.close();
    }
}

void Game::render() {
    m_window.clear(sf::Color(20, 20, 30));
    for (auto& stone : m_bloki) {
        stone.draw(m_window);
    }
    m_paletka.draw(m_window);
    m_pilka.draw(m_window);
    m_window.display();
}