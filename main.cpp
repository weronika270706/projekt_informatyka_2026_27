#include <SFML/Graphics.hpp>
#include <iostream>
#include "game.h"
#include "Menu.h"

enum class GameState { Menu, Playing, Scores, Exiting };

int main() {
    const float WIDTH = 800.f;
    const float HEIGHT = 600.f;

    sf::RenderWindow window(sf::VideoMode({(unsigned)WIDTH, (unsigned)HEIGHT}), "Arkanoid");
    window.setFramerateLimit(60);

    Menu menu(window.getSize().x, window.getSize().y);
    Game game;
    GameState currentState = GameState::Menu;
    sf::Clock deltaClock;

    while (window.isOpen()) {
        sf::Time dt = deltaClock.restart();

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (currentState == GameState::Menu) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up) {
                        menu.moveUp();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down) {
                        menu.moveDown();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 0) {
                        currentState = GameState::Playing;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2) {
                        window.close();
                    }
                }
                else if (currentState == GameState::Playing) {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
                        window.close();
                    }
                }
            }
        }

        if (currentState == GameState::Playing) {
            game.update(dt);
        }

        window.clear(sf::Color(20, 20, 30));
        if (currentState == GameState::Menu)
            menu.draw(window);
        else if (currentState == GameState::Playing)
            game.render(window);
        window.display();
    }

    return 0;
}