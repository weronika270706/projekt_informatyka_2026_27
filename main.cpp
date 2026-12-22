/*
Temat projektu: Gra Arkanoid
Zakres: gra dla jednego gracza, bez przeciwnikow. Gracz steruje paletka
i odbija pilke, ktora zbija bloki. Bloki maja od 1 do 3 zyc. Kazde trafienie
w blok daje 1 punkt, punkty nie sa odejmowane. Gracz przegrywa, gdy pilka
spadnie ponizej okna, a wygrywa po zbiciu wszystkich blokow.
*/

#include <SFML/Graphics.hpp>
#include <iostream>
#include "game.h"
#include "Menu.h"
#include "GameState.h"

enum class AppState { Menu, Playing, Scores, Exiting };

int sumaHP(const std::vector<Stone>& bloki) {
    int suma = 0;
    for (const auto& blok : bloki) {
        suma += blok.getHp();
    }
    return suma;
}

int main() {

    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game;
    const int START_HP = sumaHP(game.getBloki());
    AppState currentState = AppState::Menu;
    sf::Clock deltaClock;
    bool pauza = false;
    GameState zapis;

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == AppState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        menu.moveUp();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.moveDown();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 0) {
                        game = Game();
                        pauza = false;
                        currentState = AppState::Playing;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1) {
                        GameState wczytanie;
                        if (wczytanie.loadFromFile("zapis.txt")) {
                            wczytanie.apply(game.getPaletka(), game.getPilka(), game.getBloki());
                            currentState = AppState::Playing;
                        } else {
                            std::cout << "Blad wczytywania!\n";
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2) {
                        window.close();
                    }
                }
                else if (currentState == AppState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        window.close();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::P) {
                        pauza = !pauza;
                        if (pauza) {
                            zapis.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                            std::cout << "PAUZA - zapisano stan gry\n";
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::S) {
                        GameState zapisPliku;
                        zapisPliku.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                        if (zapisPliku.saveToFile("zapis.txt")) {
                            std::cout << "Gra zapisana!\n";
                        } else {
                            std::cout << "Blad zapisu!\n";
                        }
                    }
                }
            }
        }

        if (currentState == AppState::Playing && !pauza) {
            game.update(dt);
            if (game.getPilka().getY() - game.getPilka().getRadius() > HEIGHT) {
                std::cout << "Wynik: " << START_HP - sumaHP(game.getBloki()) << "\n";
                currentState = AppState::Menu;
            }
            if (game.getBloki().empty()) {
                std::cout << "WYGRANA!\n";
                std::cout << "Wynik: " << START_HP - sumaHP(game.getBloki()) << "\n";
                currentState = AppState::Menu;
            }
        }

        window.clear(sf::Color(20, 20, 30));
        if (currentState == AppState::Menu)
            menu.draw(window);
        else if (currentState == AppState::Playing)
            game.render(window);
        window.display();
    }

    return 0;
}
