#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <vector>
#include "paletka.h"
#include "pilka.h"
#include "stone.h"

class Game{
    private:
    sf::RenderWindow m_window;
    sf::Clock m_deltaClock;
    Paletka m_paletka;
    Pilka m_pilka;
    std::vector<Stone> m_bloki;

    void processEvents();
    void update(sf::Time dt);
    void render();
    public:
    Game();
    void run();


};