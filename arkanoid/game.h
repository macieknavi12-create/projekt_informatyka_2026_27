#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"

class Game{
    private:
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;
    bool m_gameOver;

    public:
    Game();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);
    bool isGameOver() const { return m_gameOver; }

    Paletka& getPaletka() { return m_paletka; }
    Pilka& getPilka() { return m_pilka; }
    std::vector<Stone>& getBloki() { return m_bloki; }
};
