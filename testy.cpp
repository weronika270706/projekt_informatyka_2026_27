#include <iostream>
#include <cassert>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "Stone.h"
#include "GameState.h"

void testStone() {
    Stone s(sf::Vector2f(0.f, 0.f), sf::Vector2f(100.f, 25.f), 2);
    assert(s.getHp() == 2);
    assert(!s.isDestroyed());

    s.trafienie();
    assert(s.getHp() == 1);
    assert(!s.isDestroyed());

    s.trafienie();
    assert(s.getHp() == 0);
    assert(s.isDestroyed());

    s.trafienie();
    assert(s.getHp() == 0);

    std::cout << "testStone OK\n";
}

void testPaletka() {
    Paletka p(100.f, 500.f, 100.f, 20.f, 8.f);
    p.moveLeft();
    assert(p.getX() == 92.f);
    p.moveRight();
    assert(p.getX() == 100.f);

    Paletka lewa(10.f, 500.f, 100.f, 20.f, 8.f);
    lewa.clampToBounds(800.f);
    assert(lewa.getX() == 50.f);

    Paletka prawa(790.f, 500.f, 100.f, 20.f, 8.f);
    prawa.clampToBounds(800.f);
    assert(prawa.getX() == 750.f);

    std::cout << "testPaletka OK\n";
}

void testPilka() {
    Pilka b(100.f, 100.f, 4.f, 3.f, 8.f);
    b.move();
    assert(b.getX() == 104.f);
    assert(b.getY() == 103.f);

    b.bounceX();
    assert(b.getVx() == -4.f);
    b.bounceY();
    assert(b.getVy() == -3.f);

    Pilka sciana(5.f, 100.f, -4.f, 3.f, 8.f);
    sciana.collideWalls(800.f, 600.f);
    assert(sciana.getVx() == 4.f);
    assert(sciana.getX() == 8.f);

    Paletka p(100.f, 500.f, 100.f, 20.f, 8.f);
    Pilka nadPaletka(100.f, 485.f, 0.f, 3.f, 8.f);
    assert(nadPaletka.collidePaddle(p));
    assert(nadPaletka.getVy() < 0.f);

    std::cout << "testPilka OK\n";
}

void testGameState() {
    Paletka p(300.f, 560.f, 100.f, 20.f, 8.f);
    Pilka b(200.f, 250.f, 4.f, -3.f, 8.f);
    std::vector<Stone> bloki;
    bloki.emplace_back(sf::Vector2f(0.f, 50.f), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), 3);
    bloki.emplace_back(sf::Vector2f(133.f, 77.f), sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y), 1);

    GameState zapis;
    zapis.capture(p, b, bloki);
    assert(zapis.saveToFile("test_zapis.txt"));

    GameState odczyt;
    assert(odczyt.loadFromFile("test_zapis.txt"));

    Paletka p2(0.f, 0.f, 100.f, 20.f, 8.f);
    Pilka b2(0.f, 0.f, 0.f, 0.f, 8.f);
    std::vector<Stone> bloki2;
    odczyt.apply(p2, b2, bloki2);

    assert(p2.getX() == 300.f && p2.getY() == 560.f);
    assert(b2.getX() == 200.f && b2.getY() == 250.f);
    assert(b2.getVx() == 4.f && b2.getVy() == -3.f);
    assert(bloki2.size() == 2);
    assert(bloki2[0].getHp() == 3);
    assert(bloki2[1].getHp() == 1);
    assert(bloki2[1].getPosition().x == 133.f && bloki2[1].getPosition().y == 77.f);

    GameState brak;
    assert(!brak.loadFromFile("nie_istnieje.txt"));

    std::cout << "testGameState OK\n";
}

int main() {
    testStone();
    testPaletka();
    testPilka();
    testGameState();
    std::cout << "Wszystkie testy OK\n";
    return 0;
}