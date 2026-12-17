#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <string>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"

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
    void capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones);
    bool saveToFile(const std::string& filename);
};

inline void GameState::capture(const Paletka& p, const Pilka& b, const std::vector<Stone>& stones){

    

     paddlePosition = sf::Vector2f({p.getX(), p.getY()});
    ballPosition   = sf::Vector2f({b.getX(), b.getY()});
    ballVelocity   = sf::Vector2f({b.getVx(), b.getVy()});

    blocks.clear();
    for (const auto& s : stones)
    {
        if (!s.isDestroyed())
            blocks.push_back({s.getPosition().x, s.getPosition().y, s.getHP()});
    }
}
inline bool GameState::saveToFile(const std::string& filename)
{
    std::ofstream file(filename);
if (!file.is_open()) return false;

    file << "PADDLE " << paddlePosition.x << " " << paddlePosition.y << "\n";
    file << "BALL " << ballPosition.x << " " << ballPosition.y << " "  << ballVelocity.x << " " << ballVelocity.y << "\n";
    file << "BLOCKS_COUNT " << blocks.size() << "\n";

    for (const auto& block : blocks) {
    file << block.x << " " << block.y << " " << block.hp << "\n";
}

file.close();
return true;
         
}