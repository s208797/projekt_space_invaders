#pragma once
#include <SFML/Graphics.hpp>

class pocisk {
private:
    float x;
    float y;
    float vy;
    float r;
    bool aktywny;
    sf::CircleShape shape;

public:
    pocisk(float sx, float sy, float svy, float sr, sf::Color skolor);
    void przesun();
    void draw(sf::RenderTarget& target);
    void reset(const sf::Vector2f& pos, const sf::Vector2f& vel);
    void dezaktywuj() { aktywny = false; }

    bool czyAktywny() const { return aktywny; }
    float getX() const { return x; }
    float getY() const { return y; }
    float getVy() const { return vy; }
    float getR() const { return r; }
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
};
