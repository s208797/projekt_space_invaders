#pragma once
#include <SFML/Graphics.hpp>
#include "dzialko.h"

class pocisk {
private:
    float x;
    float y;
    float vx;
    float vy;
    float r;
    sf::CircleShape shape;

public:
    pocisk(float sx, float sy, float svy, float sr);
    void przesun();
    void draw(sf::RenderTarget& target);
    void reset(const sf::Vector2f& pos, const sf::Vector2f& vel);

    float getX() const { return x; }
    float getY() const { return y; }
    float getVy() const { return vy; }
    float getR() const { return r; }
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
};