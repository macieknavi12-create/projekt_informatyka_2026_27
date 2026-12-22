#include <iostream>
#include "game.h"
#include "Menu.h"
#include "GameState.h"

enum class AppState { Menu, Playing, Scores, Exiting };

int main()
{
    sf::RenderWindow window(sf::VideoMode({640, 480}), "Arkanoid");
    window.setFramerateLimit(60);
    Menu menu(window.getSize().x, window.getSize().y);
    Game game;
    AppState currentState = AppState::Menu;
    sf::Clock deltaClock;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (currentState == AppState::Menu)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Up)
                    {
                        myDelay(250);
                        menu.przesunG();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Down)
                    {
                        myDelay(250);
                        menu.przesunD();
                    }

                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 0)
                    {
                        game = Game();
                        currentState = AppState::Playing;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 1)
                    {
                        GameState state;
                        if (state.loadFromFile("zapis.txt"))
                        {
                            state.apply(game.getPaletka(), game.getPilka(), game.getBloki());
                            currentState = AppState::Playing;
                        }
                        else
                        {
                            std::cout << "Nie mozna wczytac zapis.txt\n";
                        }
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 2)
                    {
                        std::cout << "Najlepsze wyniki..." << std::endl;
                        currentState = AppState::Scores;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Enter && menu.getSelectedItem() == 3)
                    {
                        currentState = AppState::Exiting;
                    }
                }
                else if (currentState == AppState::Playing)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = AppState::Menu;
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scancode::F5)
                    {
                        GameState state;
                        state.capture(game.getPaletka(), game.getPilka(), game.getBloki());
                        state.saveToFile("zapis.txt");
                        std::cout << "Gra zapisana!\n";
                    }
                }
                else if (currentState == AppState::Scores)
                {
                    if (keyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    {
                        currentState = AppState::Menu;
                    }
                }
            }
        }

        if (currentState == AppState::Exiting)
            window.close();

        sf::Time dt = deltaClock.restart();
        if (currentState == AppState::Playing)
        {
            game.update(dt);
            if (game.isGameOver())
            {
                game = Game();
                currentState = AppState::Menu;
            }
        }

        window.clear();
        if (currentState == AppState::Menu)
            menu.draw(window);
        else if (currentState == AppState::Playing)
            game.render(window);
        window.display();
    }

    return 0;
}
