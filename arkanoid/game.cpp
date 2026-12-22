#include <iostream>
#include <algorithm>
#include "game.h"

const std::array<sf::Color, 4> Stone::m_colorLUT = {
    sf::Color::Transparent, // L = 0
    sf::Color::Red,         // L = 1
    sf::Color::Yellow,      // L = 2
    sf::Color::Blue         // L = 3
};

    const float WIDTH = 640.f; 
    const float HEIGHT = 480.f; 
    
Game::Game() :
    m_paletka(320.f, 440.f, 100.f, 20.f, 8.f),   // x, y, szer, wys, predkosc 
    m_pilka(320.f, 300.f, 4.f, 3.f, 8.f),
    m_gameOver(false)
{
        const int ILOSC_KOLUMN = 6;
        const int ILOSC_WIERSZY = 7;
        const float ROZMIAR_BLOKU_Y = 25.f;
        const float ROZMIAR_BLOKU_X = (WIDTH - (ILOSC_KOLUMN - 1)*2.f) / ILOSC_KOLUMN;

    for(int y=0; y<ILOSC_WIERSZY; y++){
        for(int x=0; x<ILOSC_KOLUMN; x++){
        
            float posX = x * (ROZMIAR_BLOKU_X + 2.f);
            float posY = y * (ROZMIAR_BLOKU_Y +2.f) + 50.f;
            
            int L = (y < 1) ? 3 : (y < 3) ? 2 : 1;

            m_bloki.emplace_back(sf::Vector2f(posX, posY),
                                sf::Vector2f(ROZMIAR_BLOKU_X, ROZMIAR_BLOKU_Y),
                                L);
        }
    }
}
void Game::update(sf::Time dt){
     //sterowanie klawiatura
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            m_paletka.moveLeft();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            m_paletka.moveRight();
        m_paletka.clampToBounds(WIDTH);

        //ruch pilki
        m_pilka.move();
        m_pilka.collideWalls(WIDTH, HEIGHT);
        if (m_pilka.collidePaddle(m_paletka))
            std::cout << "HIT PADDLE\n";

        //kolizja z blokami
        float r = m_pilka.getRadius();
        sf::FloatRect pilkaBox({m_pilka.getX() - r, m_pilka.getY() - r}, {2.f * r, 2.f * r});
        for (auto& blok : m_bloki)
        {
            if (!blok.isDestroyed() && blok.getGlobalBounds().findIntersection(pilkaBox))
            {
                blok.trafienie();
                m_pilka.bounceY();
                break;
            }
        }

        m_bloki.erase(std::remove_if(m_bloki.begin(), m_bloki.end(),
            [](const Stone& s) { return s.isDestroyed(); }), m_bloki.end());

        //sprawdzenie przegranej
        if (m_pilka.getY() - m_pilka.getRadius() > HEIGHT)
        {
            std::cout << "MISS! KONIEC GRY\n";
            m_gameOver = true;
        }
    }
void Game::render(sf::RenderTarget& target){
     //rysowanie
        m_paletka.draw(target);
        m_pilka.draw(target);
        for (auto& blok : m_bloki)
            blok.draw(target);
}
