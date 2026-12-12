#pragma once
#include <SFML/Graphics.hpp>

class dzialko {
private:
    float x;
    float y;
    float szerokosc;
    float vx;
    float wysokosc;
    sf::RectangleShape shape;
public:
    dzialko(float sx, float sy, float sszerokosc, float svx, float swysokosc, sf::Color skolor);
    void przesunLewo();
    void przesunPrawo();
    void ograniczRuch(float width);
    void draw(sf::RenderTarget& target);
    float getX() const { return x; }
    float getY() const { return y; }
    float getSzerokosc() const { return szerokosc; }
    float getWysokosc() const { return wysokosc; }
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
    void setPosition(const sf::Vector2f& pos);
};
