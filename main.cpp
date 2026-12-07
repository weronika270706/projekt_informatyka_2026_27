#include <SFML/Graphics.hpp>
#include <iostream>
#include "Paletka.h"
#include "Pilka.h"
#include "Stone.h"
#include <vector>

int main() {
    const float WIDTH = 640.f;
    const float HEIGHT = 480.f;

    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Arkanoid test");
    window.setFramerateLimit(60);

    Paletka pal(320.f, 440.f, 100.f, 20.f, 8.f);
    Pilka pilka(320.f, 200.f, 4.f, 3.f, 8.f);

    std::vector<Stone> bloki;
    const int ILOSC_KOLUMN = 6;
    const int ILOSC_WIERSZY = 7;
    const float ROZMIAR_BLOKU_Y = 25.f;
    const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1) * 2.f) / ILOSC_KOLUMN;

    for (int y = 0; y < ILOSC_WIERSZY; y++) {
        for (int x = 0; x < ILOSC_KOLUMN; x++) {
            float posX = x * (ROZMIAR_BLOKU_X + 2.f); //DWA PIKSELE NA PRZERWE
            float posY = y * (ROZMIAR_BLOKU_Y + 2.f) + 50.f;
            int zycie = 0;
            if (y == 0)
                zycie = 1;
            if (y >= 1)
                zycie = 2;
            if (y >= 2)
                zycie = 3;
            if (y >= 3)
                zycie = 4;
            bloki.emplace_back(sf::Vector2f(posX, posY), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), zycie);
        }
    }


    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            pal.moveLeft();
            }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            pal.moveRight();
            }
        pal.clampToBounds(WIDTH);

        pilka.move();
        pilka.collideWalls(WIDTH, HEIGHT);
        if (pilka.collidePaddle(pal)) {
            std::cout << "HIT PADDLE\n";
        }



        if (pilka.getY() - pilka.getRadius() > HEIGHT ) {
            std::cout << "MISS! KONIEC GRY\n";
            window.close();
        }

        window.clear(sf::Color(20, 20, 30));
        for (auto& stone : bloki) {
            stone.draw(window);
        }
        pal.draw(window);
        pilka.draw(window);
        window.display();
    }

    return 0;
}