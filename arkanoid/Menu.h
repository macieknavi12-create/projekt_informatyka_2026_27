#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>

#define MAX_LICZBA_POZIOMOW 4


class Menu
{

private:
	sf::Font font;
	sf::Text tytul;
	std::vector <sf::Text>menu;//tablica elementow Text
	int selectedItem = 0;


public:
	Menu(float width, float height);
	~Menu() {};
	void przesunG();//przesun do gory
	void przesunD();//przesun w dol
	int getSelectedItem() { return selectedItem; }//zwroc poziom menu
	void draw(sf::RenderWindow &window);//rysuj menu w oknie
};


inline Menu::Menu(float width, float height) : tytul(font)
{	//laduj czcionke
    
    
	if (!font.openFromFile("arial.ttf"))
	{
		return;
	}
	tytul.setString("ARKANOID");
	tytul.setCharacterSize(48);
	tytul.setStyle(sf::Text::Bold | sf::Text::Underlined);
	tytul.setFillColor(sf::Color(220, 20, 60));
	tytul.setPosition(sf::Vector2f(width / 2 - tytul.getLocalBounds().size.x / 2, 20));

    sf::Text t(font);//w SFML 3 obiekt Text musi miec konstruktor z par font
	//rysowanie elementow menu
	t.setFont(font);	
	t.setFillColor(sf::Color(255, 90, 110));
	t.setString("Nowa gra");
	t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 2) * 2));
    menu.push_back(t);
	t.setFont(font);
	t.setFillColor(sf::Color::White);
	t.setString("Wczytaj gre");
	t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 2) * 3));
	menu.push_back(t);
    t.setFont(font);
	t.setFillColor(sf::Color::White);
	t.setString("Ostatnie wyniki");
	t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 2) * 4));
	menu.push_back(t);
	t.setFont(font);
	t.setFillColor(sf::Color::White);
	t.setString("Wyjscie");
	t.setPosition(sf::Vector2f(width / 3, height / (MAX_LICZBA_POZIOMOW + 2) * 5));
    menu.push_back(t);
}

//rysowanie menu w biezacym oknie
inline void Menu::draw(sf::RenderWindow &window)
{
	window.draw(tytul);
	for (int i = 0; i < MAX_LICZBA_POZIOMOW; i++)
	{
		window.draw(menu[i]);
	}
}


inline void Menu::przesunG()
{
	if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW)
	{
		menu[selectedItem].setFillColor(sf::Color::White);
		menu[selectedItem].setStyle(sf::Text::Regular);
		selectedItem--;
		if (selectedItem < 0)
			selectedItem = MAX_LICZBA_POZIOMOW - 1;
		menu[selectedItem].setFillColor(sf::Color(255, 90, 110));
		menu[selectedItem].setStyle(sf::Text::Bold);
	}
	
	
}

inline void Menu::przesunD()
{
	if (selectedItem >= 0 && selectedItem < MAX_LICZBA_POZIOMOW)
	{
		menu[selectedItem].setFillColor(sf::Color::White);
		menu[selectedItem].setStyle(sf::Text::Regular);
		selectedItem++;
		if (selectedItem >= MAX_LICZBA_POZIOMOW)
			selectedItem = 0;
		menu[selectedItem].setFillColor(sf::Color(255, 90, 110));
		menu[selectedItem].setStyle(sf::Text::Bold);
	}
	
}

//funklcja opozniajaca
inline void myDelay(int opoznienie)
{
	sf::Clock zegar;
	sf::Time czas;
	while (1)
	{
		czas = zegar.getElapsedTime();
		if (czas.asMilliseconds() > opoznienie)
		{
			zegar.restart();
			break;
		}
			
	}	
}
