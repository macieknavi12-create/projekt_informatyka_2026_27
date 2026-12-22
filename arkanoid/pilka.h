#pragma once
#include <SFML/Graphics.hpp>
#include "paletka.h"
#include <cmath>

class Pilka{

private:
    float x, y; //pozycja srodka pilki
    float vx, vy; //predkosci
    float radius; //promien

    sf::CircleShape shape; //graficzna reprezentacja pilki
public: 
    Pilka(float sx, float sy, float svx, float svy, float sr);


    void move();
    void bounceX();
    void bounceY();
    void collideWalls(float width, float height);
    bool collidePaddle(const Paletka & p);
    void draw(sf::RenderTarget& target);
    void reset(sf::Vector2f pos, sf::Vector2f vel);


    float getX() const { return x; }
    float getY() const { return y; }
    float getVx() const { return vx; }
    float getVy() const { return vy; }
    float getRadius() const { return radius; }
};   
inline Pilka::Pilka(float sx, float sy, float svx, float svy, float sr){
    x=sx;
    y=sy;
    vx=svx;
    vy=svy;
    radius=sr;

     shape.setRadius(radius);
    shape.setOrigin({radius, radius}); //zeby x,y bylo srodkiem pilki
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::Yellow);
}
inline void Pilka::move(){
    x += vx;
    y += vy;
    shape.setPosition({x,y});
}
// bounce: //po uderzeniu sciany zmieniamy kierunek ruchu
inline void Pilka::bounceX(){ 
    vx=-vx;
}
inline void Pilka::bounceY(){
    vy=-vy;
}
inline void Pilka::collideWalls(float width, float height){
    if (x - radius <= 0)            // lewa sciana
        {
            x = radius;
            bounceX();
        }
    if (x + radius >= width)        // prawa sciana
        {
            x = width - radius;
            bounceX();
        }

    if (y-radius <= 0) //sufit
        {
            y=radius;
            bounceY();
        }
       shape.setPosition({x, y});

}
inline bool Pilka::collidePaddle(const Paletka & p) { //sprawdza czy pilka dotknela paletki od gory
    if(x >= p.getX() - p.getSzerokosc()/2 && x <= p.getX() + p.getSzerokosc()/2 && (y+radius) >= (p.getY()-p.getWysokosc()/2) && (y-radius) < (p.getY()-p.getWysokosc()/2))
    {   
       vy = -std::abs(vy);
       y = p.getY() - p.getWysokosc()/2 - radius; //ustawiamy pilke na gore paletki
       shape.setPosition({x, y});
       return true;
    }
    return false;
}
inline void Pilka::draw(sf::RenderTarget& target){
    target.draw(shape);
}
inline void Pilka::reset(sf::Vector2f pos, sf::Vector2f vel){
    x=pos.x;
    y=pos.y;
    vx=vel.x;
    vy=vel.y;
    shape.setPosition({x,y});
}
