#pragma once
#include <SFML/Graphics.hpp>

class Paletka
{
    private:
    float x;
    float y;
    float szerokosc;
    float wysokosc;
    float predkosc;

    sf::RectangleShape shape;

    public:
    Paletka(float sx, float sy, float sszer, float swys, float spred);

    void moveLeft();
    void moveRight();
    void clampToBounds(float width);
    void draw(sf::RenderTarget& target); 
    void setPosition(sf::Vector2f pos);

    float getX() const {return x;};
    float getY() const {return y;};
    float getSzerokosc() const {return szerokosc;};
    float getWysokosc() const {return wysokosc;};
};
inline Paletka::Paletka(float sx, float sy, float sszer, float swys, float spred){
    x=sx;
    y=sy;
    szerokosc=sszer;
    wysokosc=swys;
    predkosc=spred;

    shape.setSize({szerokosc, wysokosc});
    shape.setOrigin({szerokosc / 2, wysokosc / 2});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color(220, 20, 60));
}
inline void Paletka::moveLeft(){
    x=x-predkosc;
    shape.setPosition({x,y});
}
inline void Paletka::moveRight(){
    x=x+predkosc;
    shape.setPosition({x,y});
}
inline void Paletka::clampToBounds(float width){
    if (x - szerokosc / 2 < 0) {          // lewy brzeg 
		x = szerokosc / 2;
	}
	if (x + szerokosc / 2 > width) {      // prawy brzeg
		x = width - szerokosc / 2;
	}
    shape.setPosition({x,y});
}
inline void Paletka::draw(sf::RenderTarget& target){
    target.draw(shape);
}
inline void Paletka::setPosition(sf::Vector2f pos){
    x=pos.x;
    y=pos.y;
    shape.setPosition({x,y});
}
