#include <SFML/Graphics.hpp>
#pragma once
#include "paletka.h"
#include "pilka.h"
#include "Stone.h"
#include <vector>
#include <fstream>
#include <string>
#include "game.h"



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
        file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";

        // Zapis Piłki
        file << "BALL " << ballPosition.x << " " << ballPosition.y << " "
             << ballVelocity.x << " " << ballVelocity.y << "\n";

        // Zapis liczby bloków
        file << "BLOCKS_COUNT " << blocks.size() << "\n";

        // Zapis bloków
        for (const auto& block : blocks) {
            file << block.x << " " << block.y << " " << block.hp << "\n";
        }

        file.close();
        return true;
    }

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;

        std::string label;

        if (file >> label >> paddlePosition.x >> paddlePosition.y) {
        }
        if (file >> label >> ballPosition.x >> ballPosition.y >> ballVelocity.x >> ballVelocity.y) {
        }
        int blocksCount;
        file >> label >> blocksCount;

        blocks.clear();
        for (int i = 0; i < blocksCount; ++i) {
            float x, y;
            int hp;
            file >> x >> y >> hp;
            blocks.push_back({x, y, hp});
        }
        file.close();
        return true;
    }

    void apply(Paletka& p, Pilka& b, std::vector<Stone>& stones) {
        p.setPosition(paddlePosition);

        b.reset(ballPosition, ballVelocity);

        stones.clear();
        sf::Vector2f size(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y);
        for (const auto& data : blocks) {
            stones.emplace_back(sf::Vector2f(data.x, data.y), size, data.hp);
        }
    }
};