#include <SFML/Graphics.hpp>
#pragma once
#include "paletka.h"
#include "pilka.h"
#include "Stone.h"
#include <vector>
#include <fstream>
#include <string>


struct BlockData {
    float x, y;
    int hp;
};

class GameState {
    private:
    sf::Vector2f paddlePosition;
    sf::Vector2f ballPosition;
    sf::Vector2f ballVelocity;
    std::vector<BlockData> blocks;

    public:
    void capture(const Paletka& paletka, const Pilka& pilka, const std::vector<Stone>& stones) {
        paddlePosition = {paletka.getX(), paletka.getY()};
        ballPosition = {pilka.getX(), pilka.getY()};
        ballVelocity = {pilka.getVx(), pilka.getVy()};

        blocks.clear();
        for (const auto& stone : stones) {
            BlockData Data;
            Data.x = stone.getPosition().x;
            Data.y = stone.getPosition().y;
            Data.hp = stone.getHp();
            blocks.push_back(Data);
        }
    }
    bool saveToFile(const std::string& filename) {
        std::ofstream file(filename);
        if (!file.is_open()) return false;

        // Zapis Paletki
        file << paddlePosition.x << " " << paddlePosition.y << "\n";

        // Zapis Piłki
        file << ballPosition.x << " " << ballPosition.y << " "
             << ballVelocity.x << " " << ballVelocity.y << "\n";

        // Zapis liczby bloków
        file << blocks.size() << "\n";

        // Zapis bloków
        for (const auto& block : blocks) {
            file << block.x << " " << block.y << " " << block.hp << "\n";
        }

        file.close();
        return true;
    }
};